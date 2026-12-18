#define _WIN32_WINNT 0x0601
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <thread>
#include "audio.h"
extern SDL_Renderer *renderer;
void texture(SDL_Texture* tex,const SDL_Rect* src,const SDL_Rect* dst){
 SDL_FRect a,b;
 if(src)SDL_RectToFRect(src,&a);
 if(dst)SDL_RectToFRect(dst,&b);
 SDL_RenderTexture(renderer,tex,src?&a:nullptr,dst?&b:nullptr);
}
#include "game.h"
SDL_Window *window;
SDL_Renderer *renderer;
SDL_Texture *sheet;
int viewWidth=978,center=489,offset=214;
void resizeView(){
 int w,h;
 if(!SDL_GetRenderOutputSize(renderer,&w,&h)||w<=0||h<=0)return;
 // Use one scale for both axes. Extend the camera, keeping the HUD at 550 units.
 float scale=min(w,h)/550.f;
 viewWidth=int(ceil(w/scale-0.0001f));
 center=viewWidth/2;offset=center-275;
 SDL_SetRenderScale(renderer,scale,scale);
}

void box(float x,float y,float w,float h,int color,int alpha=255){
 SDL_SetRenderDrawColor(renderer,color>>16,color>>8,color,alpha);
 SDL_FRect r{x,y,w,h};SDL_RenderFillRect(renderer,&r);
}
void sprite(int id,float x,float y,float z,bool flip=false,int alpha=255){
 auto &s=src[id];if(!s.w)return;
 SDL_FRect r{x-s.w*z/2,y-s.h*z/2,s.w*z,s.h*z};
 if(r.x+r.w<0||r.x>=viewWidth||r.y+r.h<0||r.y>=550)return;
 SDL_SetTextureAlphaMod(sheet,alpha);
 SDL_FRect a;SDL_RectToFRect(&s,&a);
 if(!flip){SDL_RenderTexture(renderer,sheet,&a,&r);return;}
 SDL_RenderTextureRotated(renderer,sheet,&a,&r,0,nullptr,flip?SDL_FLIP_HORIZONTAL:SDL_FLIP_NONE);
}
void picture(int,float,float,float);
bool originalGlyph(int);
int glyphWidth(int);
void label(string s,float x,float y,float z=1,int color=0xffffff){
 float w=0;
 auto width=[](int c){return c==32?10:originalGlyph(1000+c)?glyphWidth(1000+c)*2:src[font[c]].w;};
 for(char c:s)w+=width(c);
 x-=w*z/2;SDL_SetTextureColorMod(sheet,color>>16,color>>8,color);
 for(char c:s){
  int id=font[(int)c];float a=width(c)*z;
  if(color==0xffffff&&c!=32&&originalGlyph(1000+int(c)))picture(1000+int(c),x+a/2,y,z*2);
  else sprite(id,x+a/2,y,z);
  x+=a;
 }
 SDL_SetTextureColorMod(sheet,255,255,255);
}
string digits(int v){return (v<10?"0":"")+to_string(v);}
#include "motion.h"
#include "ui.h"
int glyphWidth(int id){return ui[id].w;}
bool originalGlyph(int id){return ui[id].tex!=nullptr;}
struct Pose{int symbol,frame,tick;bool loop;};
Pose actorPose(const Unit &a){
 using namespace motion;
 int id=a.type<3?skins[a.type-1]:a.type-10;
 int act=actWalk,d=a.dir;
 int tick=-1;
 if(a.type<3){
  if(a.dead){act=actDie;tick=min(119,max(0,b.ticks-a.deathTick));}
  else if(b.state>0){act=actWin;tick=b.finishTicks;}
  else if(a.shotPose){act=a.breaking?actBreak:actShoot;d=a.shotDir;tick=a.shotPose-1;}
  else if(!a.walking)act=actStand;
 }else if(a.type<=16&&!a.walking)act=actStand;
 else if(a.attack){act=actBreak;tick=a.attack-1;}
 else if(a.type==20){
  if(a.flight)act=a.flight<=10?actClimb:a.flight<=47?actFly:actFall;
  else if(a.wait>0)act=actLand;
 }else if(a.type==21){
  if(a.rollTimer){act=a.rolling?actStartRoll:actEndRoll;tick=18-a.rollTimer;}
  else if(a.rolling)act=actRoll;
 }else if(a.type==22){
  if(a.warp){act=a.warp>88?actTeleportOut:actTeleportIn;tick=(a.warp>88?177:88)-a.warp;}
  else tick=a.cycle;
 }else if(a.type==23){
  int colour=a.target<0?0:array<int,3>{1,3,2}[skins[a.target]];
  act=a.form>0?actPopup1+colour-1:a.form<0?actRetract1+colour-1:actWalk0+colour;
 }
 const int frame=poses[id][act][d];
 return {actorIDs[id],frame,tick,act!=actDie&&act!=actShoot&&act!=actBreak};
}
void advanceGame(){
 b.tick(input);
 // A pose begins on the simulation tick where its label changes, even
 // when several steps run between two presentations or during replays.
 for(auto list:{&b.players,&b.foes})for(auto &a:*list){
  int frame=actorPose(a).frame;
  if(a.poseKey!=frame){a.poseKey=frame;a.poseStart=b.ticks;}
 }
}
void actor(const Unit &a,float x,float y){
 auto pose=actorPose(a);
 if(pose.tick<0)pose.tick=b.ticks-a.poseStart;
 if(a.stomp)motion::draw(3389,0,15-a.stomp,x,y+18);
 motion::draw(pose.symbol,pose.frame,pose.tick,x,y-a.prevLift-alpha*(a.lift-a.prevLift),1,pose.loop);
}
// Renderable.renderShadow uses a separate plane under every solid object.
void sceneryShadow(int t,float x,float y){
 static constexpr int shadow[]={
  26,25,24,24,24,23,22,22,22,11,11,11,11,11,11,5,4,3,2,2,1,1,1,2,20,19,18,0,0,17,16,15,14,13,12
 };
 int id=t>=34&&t<=68?shadow[t-34]:t>=92&&t<=95?101-t:0;
 if(!id)return;
 float w=t==58||t==59?90:t==60?72:t==34||t==35||(t>=40&&t<=42)||t==52||t==53||t==57||t==95?36:18;
 float h=t==58||t==59?108:t==60?144:t==34||t==35||(t>=40&&t<=42)||(t>=54&&t<=56)?72:36;
 picture(820+id,x+w,y+h+(t==34||t==64?0:ui[820+id].h),2);
}
void scene(){
 static constexpr int scenery[]={3160,5052,4863,4866,4869,4872,4968,4971,4974,4977,4980,4983,4986,4989,4992,5046,5037,5049,4995,4998,5001,5004,4962,4965,4899,4902,4905,4875,5019,4908,4911,4914,4917,4920,4923,4878,4926,4929,4932,4935,4938,4941,4944,4947,4950,4953,4956,4959,4857,4860,4881,5022,5025,5040,5043,5028,5031,5034,5007,5010,5013,5016};

 constexpr float z=2,s=36;
 float ox=offset+b.lastCamX+(b.camX-b.lastCamX)*alpha,oy=b.lastCamY+(b.camY-b.lastCamY)*alpha;
 auto &tiles=levels[b.n].tiles;

 // The same camera projects both the playable map and the snow beyond its walls.
 // Snow banks stay fixed in world coordinates, even while the camera turns.
 for(int side:{-1,1}){
  float edge=ox+(side>0?b.w*s:0);
  float extent=side<0?edge:viewWidth-edge;
  for(int col=0;col*288<extent;col++){
   for(int row=int(floor(-oy/144))-1;oy+row*144<550;row++){
    bool large=(row+col+(side>0))%2==0;
    float distance=col*288+(large?48:24+36*((row+col+4)%4));
    float X=edge+side*distance-(side<0?(large?144:36):0);
    motion::draw(large?5019:5022,0,0,X,oy+row*144+(side>0?54:0));
   }
  }
 }
 for(int y=0;y<b.h;y++)for(int x=0;x<b.w;x++){
  float X=ox+x*s,Y=oy+y*s;
  sceneryShadow(tiles[y*b.w+x],X,Y);
  if(b.cell(x,y).ice)picture(844,X+18,Y+32+ui[844].h,2);
 }
 for(auto list:{&b.foes,&b.players})for(auto &a:*list)
  picture(830,ox+(a.visualX(alpha)+.5)*s,oy+(a.visualY(alpha)+.5)*s,z);
 for(auto &a:b.fruit)if(!a.dead&&b.wave<10&&a.type==order[b.wave]&&!b.cell(a.tx,a.ty).ice)
  picture(841,ox+(a.visualX(alpha)+.5)*s,oy+(a.visualY(alpha)+.5)*s,2);
 // Level.render paints "below" objects over every shadow, including the
 // part of a block shadow that extends into the next row.
 for(int y=0;y<b.h;y++)for(int x=0;x<b.w;x++){
  int t=tiles[y*b.w+x];auto &c=b.cell(x,y);
  float X=ox+x*s,Y=oy+y*s;
  if(t==61||t==62||(t>=69&&t<=91))motion::draw(scenery[t-34],0,b.ticks,X,Y);
  if(c.special>=24&&c.special<=29){
   int id=array<int,6>{1820,1822,1844,1866,1912,1798}[c.special-24];
   motion::draw(id,0,b.ticks,X,Y);
  }
 }
 // Death frame 83 moves the flattened player under all solid objects.
 auto below=[&](Unit &a){return a.dead&&b.ticks-a.deathTick>=82;};
 auto above=[](Unit &a){
  if(a.type!=20||!a.flight)return false;
  if(a.flight<=10)return a.dir==3||a.lift>=18;
  return a.flight<=48||a.dir==1;
 };
 auto drawUnit=[&](Unit &a){actor(a,ox+(a.visualX(alpha)+.5)*s,oy+a.visualY(alpha)*s);};
 for(auto &p:b.players)if(below(p))drawUnit(p);
 for(int y=0;y<b.h;y++){
  for(auto &a:b.fruit)if(int(a.Y())==y&&!(a.flight&&a.lift>=36&&!a.dead)){
   if(a.dead?b.ticks-a.collectedAt>=16:b.wave>=10||a.type!=order[b.wave])continue;
   int id=array<int,10>{1085,1060,1035,1010,803,952,927,838,902,985}[a.type-3];
   float X=ox+a.visualX(alpha)*s,Y=oy+a.visualY(alpha)*s;
   int shadow=a.type==12?195:a.type==11?2:1;
   int age=b.ticks-b.waveStart;
   int frame=0,tick=age-20;
   if(a.dead){frame=shadow+1;tick=b.ticks-a.collectedAt;}
   else if(b.cell(a.tx,a.ty).ice)frame=shadow;
   else if(age<20){frame=shadow+2;tick=age;}
   else if(a.flight){frame=1;tick=a.flight-1;}
   else if(a.type==12){
    if(a.steps>200){frame=20;tick=a.steps-201;}
    else if(a.warped&&a.steps<75){frame=112;tick=a.steps+8;}
   }
   motion::draw(id,frame,tick,X,Y-a.prevLift-alpha*(a.lift-a.prevLift));
  }
  for(int x=0;x<b.w;x++){
   auto &c=b.cell(x,y);int t=tiles[y*b.w+x];
   float X=ox+x*s,Y=oy+y*s;
   if(t>=34&&t<=95&&t!=61&&t!=62&&(t<69||t>91))motion::draw(scenery[t-34],0,b.ticks,X,Y);
   if(c.special==30)motion::draw(1789,0,b.ticks,X,Y);
   if(c.special==28){
    int remaining=round(c.cool*30);
    if(c.relit)motion::draw(1909,2,88-c.relit,X,Y,1,false);
    else motion::draw(1909,remaining>77?1:remaining?2:0,remaining?77-remaining:b.ticks,X,Y);
   }
   if(c.ice){
    bool inside=b.wave<10&&any_of(b.fruit.begin(),b.fruit.end(),[&](auto &f){
     return !f.dead&&f.type==order[b.wave]&&f.tx==x&&f.ty==y;});
    int f=c.flash?7:c.animation==1200?0:c.animation==1220?3:c.animation==1250?4:
          c.animation==1320?5:c.animation==1270?6:inside?2:1;
    motion::draw(3493,f,c.flash?7-c.flash:c.animation?c.age:b.ticks,X,Y);
   }
   if(c.zap)motion::draw(5065,0,12-c.zap,X+18,Y+18);
  }
  for(auto &a:b.foes)if(a.ty==y&&!above(a))drawUnit(a);
  for(auto &a:b.players)if(int(a.Y())==y&&!below(a))drawUnit(a);
  for(auto &a:b.foes)if(above(a)&&min(b.h-1,a.ty+1)==y)drawUnit(a);
  for(auto &a:b.fruit)if(a.flight&&a.lift>=36&&!a.dead&&min(b.h-1,int(a.Y())+1)==y)
   motion::draw(902,1,a.flight-1,ox+a.visualX(alpha)*s,oy+a.visualY(alpha)*s-a.prevLift-alpha*(a.lift-a.prevLift));
 }
 for(auto &f:b.feathers)motion::draw(f.type,0,f.age,ox+f.x,oy+f.y,2,true,min(255,(50-f.age)*25));
 hud();

}
#include "gallery.h"
int main(int argc,char **argv){
 SDL_SetMainReady();
 SDL_SetHint(SDL_HINT_TIMER_RESOLUTION,"1");
 bool survey=argc>1&&string(argv[1])=="--gallery";
 bool introTest=argc>1&&string(argv[1])=="--test-intro";
 bool test=argc>1&&string(argv[1])=="--test";
 if(!SDL_Init(SDL_INIT_VIDEO)){SDL_Log("%s",SDL_GetError());return 1;}
 if(!SDL_InitSubSystem(SDL_INIT_AUDIO))SDL_Log("%s",SDL_GetError());
 if(auto base=SDL_GetBasePath())filesystem::current_path(filesystem::path(reinterpret_cast<const char8_t*>(base)));
 char *pref=SDL_GetPrefPath("BIC","Native");if(pref){savePath=string(pref)+"scores.txt";SDL_free(pref);}
 ifstream save(filesystem::path(reinterpret_cast<const char8_t*>(savePath.c_str())));for(auto &v:best)save>>v;save.close();
 full=!test&&!survey&&!introTest;
 window=SDL_CreateWindow("Bad Ice Cream",survey?978:1920,survey?550:1080,SDL_WINDOW_RESIZABLE|SDL_WINDOW_HIGH_PIXEL_DENSITY|(full?SDL_WINDOW_FULLSCREEN:0));
 if(!window){SDL_Log("%s",SDL_GetError());return 2;}
 renderer=SDL_CreateRenderer(window,nullptr);
 if(!renderer){SDL_Log("%s",SDL_GetError());return 2;}
 SDL_SetRenderVSync(renderer,0);
 resizeView();
 SDL_SetRenderDrawBlendMode(renderer,SDL_BLENDMODE_BLEND);
 if(!loadUI()){SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,"Bad Ice Cream","Falta ui.bin",window);return 5;}
 if(!motion::load()){SDL_Log("motion.bin: %s",SDL_GetError());return 7;}
 initRects();
 ifstream file("atlas.rgba",ios::binary|ios::ate);
 int h=0;for(auto &r:src)h=max(h,r.y+r.h);
 vector<char> pixels(4096*h);file.seekg(0);
 if(!file.read(pixels.data(),pixels.size())){SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,"Bad Ice Cream","Falta atlas.rgba",window);return 3;}
 sheet=SDL_CreateTexture(renderer,SDL_PIXELFORMAT_RGBA32,SDL_TEXTUREACCESS_STATIC,1024,h);
 if(!sheet||!SDL_UpdateTexture(sheet,nullptr,pixels.data(),4096))return 4;
 SDL_SetTextureScaleMode(sheet,SDL_SCALEMODE_NEAREST);
 SDL_SetTextureBlendMode(sheet,SDL_BLENDMODE_BLEND);
 if(survey){gallery();quit=true;}else if(test)music(1);else {page=0;bic_audio::prepareIntro();}
 using Clock=chrono::steady_clock;
 auto last=Clock::now(),start=last,deadline=last,measure=last,benchStart=last;
 const char *name=SDL_GetRendererName(renderer);
 ofstream stats;if(SDL_getenv("BIC_STATS")){stats.open("rendimiento.csv");stats<<"segundos,logica_hz,render_fps,partida,objetivo\n";}
 int updates=0,changed=0,initialTick=0;
 double previous=-1,previousEnemy=-1;
 bool introPlaying=page==0;
 PhysicsClock physics;int frames=0,total=0,hz=rate();
 while(!quit){
  SDL_Event ev;
  while(SDL_PollEvent(&ev)){
   if(ev.type==SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED)resizeView();
   SDL_ConvertEventToRenderCoordinates(renderer,&ev);
   if(ev.type==SDL_EVENT_QUIT)quit=true;
   if(ev.type==SDL_EVENT_KEY_DOWN&&!ev.key.repeat)key(ev.key.key);
   if(ev.type==SDL_EVENT_WINDOW_FOCUS_LOST)pauseGame();
   if(ev.type==SDL_EVENT_WINDOW_DISPLAY_CHANGED)hz=rate();
   if(ev.type==SDL_EVENT_MOUSE_BUTTON_DOWN&&ev.button.button==SDL_BUTTON_LEFT)pointer(ev.button.x,ev.button.y,true);
   if(ev.type==SDL_EVENT_MOUSE_MOTION)pointer(ev.motion.x,ev.motion.y,false);
  }
  auto cur=Clock::now();now=chrono::duration<double>(cur-start).count();
  if(introTest&&now>=8.5){
   ofstream("intro-test.txt")<<name<<" "<<total/now<<" FPS ("<<total<<" presentations in "<<now<<" s), target "<<hz<<" FPS\n";
   break;
  }
  if(page==0){
   static int prev=0;
   int t=int(now*30)+1;
   if(prev<90&&t>=90)effect(2);
   if(prev<188&&t>=188)effect(13);
   if(t>=256&&pending<0)transition(24);
   prev=t;
  }
  updateTransition();
  if(page!=0&&introPlaying){hz=rate();introPlaying=false;}
  double elapsed=min(.25,chrono::duration<double>(cur-last).count());last=cur;
  auto keys=SDL_GetKeyboardState(nullptr);
  input[1].d=keys[SDL_SCANCODE_A]?2:keys[SDL_SCANCODE_D]?0:keys[SDL_SCANCODE_W]?3:keys[SDL_SCANCODE_S]?1:-1;
  input[0].d=keys[SDL_SCANCODE_LEFT]?2:keys[SDL_SCANCODE_RIGHT]?0:keys[SDL_SCANCODE_UP]?3:keys[SDL_SCANCODE_DOWN]?1:countP==1?input[1].d:-1;
  if(!menu&&!paused&&!hint&&!b.finished()&&pending<0)
   alpha=physics.advance(elapsed,[&](){
    if(hint||b.finished())return;
    int lastState=b.state;
    if(test&&total>=100)input[0].d=((b.ticks+12)/24)%2?0:2;
    advanceGame();updates++;
    for(auto &p:b.players)if(p.dead&&p.deathTick==b.ticks)effect(7);
    if(!test&&b.ticks==21&&!b.state){
     popupAt=helpAt=now;
     switch(selected+1){
      case 1:hint=11;break;case 8:hint=15;break;case 15:hint=19;break;
      case 13:hint=23;break;case 17:hint=27;break;
     }
    }
    if(!lastState&&b.state){
     resultAt=now;alpha=1;
     resultMusic=false;
     if(b.state>0){
      int win=winner();if(win>=0)wins[win]++;
      totalScore+=levelScore();
      best[selected]=max(best[selected],levelScore());
      if(!test){ofstream out(filesystem::path(reinterpret_cast<const char8_t*>(savePath.c_str())));for(int v:best)out<<v<<" ";}
     }
    }
   });
  if(!menu&&(hint||b.finished()||paused))alpha=1;
  if(!menu&&resultReady()&&!resultMusic){resultAt=now-b.finishTicks*step;resultMusic=true;if(!muted)music(b.state>0?3:4);}
  SDL_SetRenderDrawColor(renderer,245,253,253,255);SDL_RenderClear(renderer);
  background();if(menu)title();else scene();
  curtain();
  if(showFPS)label(to_string(fps)+" FPS",65,20,.75);
  if(test&&(total==0||total==5||total==10||total==15||total==20||total==30||total==70||total==90)){
   auto surf=SDL_RenderReadPixels(renderer,nullptr);
   if(surf){
   SDL_SaveBMP(surf,("test"+to_string(total)+".bmp").c_str());SDL_DestroySurface(surf);}
  }
  if(test&&total>=100&&!b.foes.empty()){
   auto& actor=b.players.front();
   double x=actor.visualX(alpha)*36+b.lastCamX+(b.camX-b.lastCamX)*alpha;
   const auto& enemy=b.foes.front();
   double y=enemy.visualY(alpha)*36+b.lastCamY+(b.camY-b.lastCamY)*alpha;
   if(abs(x-previous)>.001||abs(y-previousEnemy)>.001)changed++;
   previous=x;previousEnemy=y;
  }
  if(!SDL_RenderPresent(renderer)){SDL_Log("%s",SDL_GetError());return 6;}
  frames++;total++;
  if(test){if(total==1)openMenu(34);if(total==6)openMenu(44);if(total==11)openMenu(55);if(total==16)openMenu(65);if(total==21)openMenu(75);if(total==40)play();if(total==80){selected=35;countP=2;play();}if(total==95){selected=0;countP=1;play();}if(total==820){quit=true;break;}}
  if(test&&total==100){benchStart=Clock::now();initialTick=b.ticks;deadline=benchStart;}
  if(cur-measure>=chrono::seconds(1)){
   double dt=chrono::duration<double>(cur-measure).count();
   if(stats.is_open())stats<<dt<<","<<updates/dt<<","<<frames/dt<<","<<(!menu&&!hint&&!paused&&!b.state)<<","<<hz<<endl;
   updates=0;fps=round(frames/chrono::duration<double>(cur-measure).count());measure=cur;frames=0;audioTick();hz=rate();
  }
  deadline+=chrono::nanoseconds(1000000000/hz);
  if(Clock::now()>deadline+chrono::nanoseconds(1000000000/hz))deadline=Clock::now();
  auto wait=chrono::duration_cast<chrono::nanoseconds>(deadline-Clock::now()).count();
  if(wait>0)SDL_DelayPrecise(wait);
 }
 if(test)ofstream("test.txt")<<name<<" "<<(total-100)/chrono::duration<double>(Clock::now()-benchStart).count()<<" FPS (720 frames), target "<<hz<<" FPS, "<<changed<<" position changes, "<<b.ticks-initialTick<<" simulation steps\n";
 motion::release();shutdownAudio();for(auto &u:ui)if(u.tex)SDL_DestroyTexture(u.tex);SDL_DestroyTexture(sheet);SDL_DestroyRenderer(renderer);SDL_DestroyWindow(window);SDL_Quit();
 return 0;
}
