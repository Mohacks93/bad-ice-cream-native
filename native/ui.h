#pragma once
#include "intro.h"
struct Picture{SDL_Texture *tex=nullptr;int w=0,h=0;};
Picture ui[4400];
bool loadUI(){
 ifstream file("ui.bin",ios::binary);
 unsigned id,w,h;
 while(file.read((char*)&id,4)){
  if(!file.read((char*)&w,4)||!file.read((char*)&h,4)||!w||!h||w>1024||h>1024||id>=size(ui))return false;
  vector<char> data(w*h*4);
  if(!file.read(data.data(),data.size()))return false;
  auto t=SDL_CreateTexture(renderer,SDL_PIXELFORMAT_RGBA32,SDL_TEXTUREACCESS_STATIC,w,h);
  if(!t||!SDL_UpdateTexture(t,nullptr,data.data(),w*4))return false;
  SDL_SetTextureScaleMode(t,SDL_SCALEMODE_NEAREST);SDL_SetTextureBlendMode(t,SDL_BLENDMODE_BLEND);ui[id]={t,int(w),int(h)};
 }
 if(!ui[2000].tex||ui[2000].w!=550||!ui[intro::credit.id].tex)return false;
 SDL_SetTextureBlendMode(ui[2000].tex,SDL_BLENDMODE_NONE);
 return ui[24].tex&&ui[125].tex&&ui[683].tex;
}
void picture(int id,float x,float y,float zoom=1){
 auto &p=ui[id];if(!p.tex)return;
 SDL_FRect r{x-p.w*zoom/2,y-p.h*zoom/2,p.w*zoom,p.h*zoom};
 if(r.x>=viewWidth||r.y>=550||r.x+r.w<=0||r.y+r.h<=0)return;
 SDL_RenderTexture(renderer,p.tex,nullptr,&r);
}
int selected=0,countP=1,skins[]={0,1},focus=0,fps=0,page=24,hint=0,turn=0;
bool menu=true,paused=false,muted=false,showFPS=false,quit=false,full=true,fx=true;
Board b(0,1);Input input[2];
string savePath;
array<int,40> best{};
int mouseX=-100,mouseY=-100,totalScore=0,wins[2]{};
int winner(){
 if(countP==1)return -1;
 if(b.players[0].dead)return 1;
 if(b.players[1].dead)return 0;
 return b.score[0]==b.score[1]?-1:int(b.score[1]>b.score[0]);
}
int submitScore(){return totalScore+(b.state<0&&countP==1?b.score[0]:0);}
int levelScore(){return b.score[0]+b.score[1]+max(0,3025-b.ticks-51)/50*10;}

double now=0,alpha=1,changeAt=-5,resultAt=-5;
int pending=-1,nextLevel=-1;
double pageAt=0,helpAt=0,hoverAt=0,logoAt=0;
bool resultMusic=false,delayedSound=false;
double popupAt=-10,closingAt=-10;
bool closingPopup(){return closingAt>=0;}
void pauseGame(){
 if(!paused&&!hint&&!b.state&&!menu&&pending<0){paused=true;popupAt=now;}
}
void closePopup(){
 if(!closingPopup()&&now-popupAt>=15*step)closingAt=now;
}
double resultStart(){return resultAt+(b.state>0?51:119)*step;}
float popupOffset(){
 // The two quadratic tracks of symbol 4854 cover exactly 550 logical pixels.
 double progress=closingPopup()?(now-closingAt)/(14*step):1-(now-(b.state?resultStart():popupAt))/(15*step);
 progress=clamp(progress,0.,1.);
 return float(550*progress*progress);
}
bool resultReady(){return b.finished();}
int since(double start){return max(0,int((now-start)*30));}

bool hover=false;
double selectedAt[2]={-5,-5};
int choosing=0;
bool inTransition(){return now-changeAt<48./30;}
void transition(int next,int delay=0){
 delayedSound=delay!=0;
 if(!delay)effect(5);
 pending=next;changeAt=now+delay/30.;
}

int rate(){
 auto mode=SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(window));
 int minimum=page==0?165:144;
 if(mode&&mode->refresh_rate>0)return max(minimum,int(round(mode->refresh_rate)));
 return minimum;
}
void changeLevel(int number){
 nextLevel=number;
 transition(125);
}
void play(){
 resultMusic=false;
 closingAt=-10;popupAt=-10;
 b=Board(selected,countP);menu=paused=false;hint=0;alpha=1;input[0]=input[1]={};
 if(!muted)music(2);
}
void openMenu(int next){
 closingAt=-10;pageAt=helpAt=now;if(next==24)logoAt=now;
 page=next;menu=true;hover=false;choosing=0;selectedAt[0]=selectedAt[1]=-5;paused=false;hint=turn=focus=0;
 if(next==75)focus=selected;
 if(!muted)music(1);
}
void updateTransition(){
 if(closingPopup()&&now-closingAt>=14*step){
  closingAt=-10;hint=0;paused=false;
 }
 if(delayedSound&&now>=changeAt){effect(5);delayedSound=false;}
 if(pending>=0&&now-changeAt>=25./30){
  if(pending==125){
   if(!menu&&b.state<0)totalScore=0;
   selected=nextLevel;nextLevel=-1;
   play();
  }else openMenu(pending);
  pending=-1;
 }
}
void curtain(){
 if(!inTransition()||now<changeAt)return;
 float y=275-859+float(((now-changeAt)*30-1)*37.24);
 // Join equal edges of the original drip silhouette. Overlap one source
 // pixel so fractional monitor scales cannot expose a column of the board.
 const auto &image=ui[579];
 int stride=2*(image.w-1),count=(center+stride/2)/stride;
 for(int i=-count;i<=count;i++){
  SDL_FRect dst{float(center+i*stride-image.w),y-image.h,2.f*image.w,2.f*image.h};
  SDL_RenderTextureRotated(renderer,image.tex,nullptr,&dst,0,nullptr,
                           i%2?SDL_FLIP_HORIZONTAL:SDL_FLIP_NONE);
 }
}
void back(){
 if(!menu){transition(75);return;}
 if(page==24){quit=true;return;}
 transition(page==75?(countP==1?55:65):page==55||page==65?44:24);
}
void accept(){
 if(page==0){openMenu(24);return;}
 if(!menu){
  if(hint||paused)closePopup();
  else if(resultReady()){
   if(b.state>0&&selected==39){transition(135);return;}
   changeLevel(selected+int(b.state>0));
  }
  return;
 }
 effect(4);
 switch(page){
  case 24:effect(6);openMenu(34);break;
  case 34:transition(array<int,4>{44,85,105,115}[focus]);break;
  case 44:countP=focus+1;transition(countP==1?55:65);break;
  case 55:case 65:{
   int choice=array<int,3>{2,0,1}[focus];
   if(selectedAt[choosing]>=0||(turn&&skins[1-choosing]==choice))return;
   skins[choosing]=choice;selectedAt[choosing]=now;
   if(++turn==countP){transition(75,51);}
   else {choosing=1-choosing;focus=(focus+1)%3;}
   break;
  }
  case 75:if(!focus||best[focus-1]){totalScore=wins[0]=wins[1]=0;changeLevel(focus);}break;
  case 135:transition(24);break;
  default:back();
 }
}
void cycle(int delta){
 hover=true;hoverAt=helpAt=now;
 if(hint>=11&&hint<=14){hint=clamp(hint+delta,11,14);return;}
 if(page>=105&&page<=109){page=clamp(page+delta,105,109);return;}
 int n=page==34?4:page==44?2:page==75?40:page==55||page==65?3:1;
 focus=(focus+delta+n)%n;
}
void key(int k){
 if(k==SDLK_F11){
  full=!full;SDL_SetWindowFullscreen(window,full);
  if(!full){SDL_SetWindowSize(window,1280,720);SDL_SetWindowPosition(window,SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED);}
  return;
 }
 if(k==SDLK_F3){showFPS=!showFPS;return;}
 if(k==SDLK_M){muted=!muted;music(muted?0:menu?1:resultReady()?(b.state>0?3:4):2);return;}
 if(inTransition()||closingPopup()||(!menu&&b.state&&now<resultStart()+15*step))return;
 if(k==SDLK_ESCAPE){
  if(page==0){openMenu(24);return;}
  if(hint)closePopup();
  else if(menu||paused||b.state)back();else pauseGame();
  return;
 }
 if(menu||hint||paused||b.state){
  if(k==SDLK_RETURN||k==SDLK_KP_ENTER||k==SDLK_SPACE||(paused&&k==SDLK_P)){accept();return;}
  if(k==SDLK_LEFT||k==SDLK_RIGHT)cycle(k==SDLK_LEFT?-1:1);
  if(k==SDLK_UP||k==SDLK_DOWN)cycle((k==SDLK_UP?-1:1)*(page==75?5:1));
  if(!menu&&k==SDLK_R)changeLevel(selected);
  return;
 }
 if(k==SDLK_R)changeLevel(selected);
 if(k==SDLK_P)pauseGame();
 if(k==SDLK_SPACE||k==SDLK_RETURN||k==SDLK_KP_ENTER)input[0].shoot=true;
 if(k==SDLK_F)input[countP-1].shoot=true;
}
void pointer(int x,int y,bool click){
 mouseX=x-offset;mouseY=y;
 if(inTransition()||closingPopup()||(!menu&&b.state&&now<resultStart()+15*step))return;
 int oldFocus=focus,oldTarget=choosing;bool over=hover;
 hover=false;x-=offset;if(x<0||x>=550)return;
 if(click&&y>=16&&y<48){
  if(x>=510){fx=!fx;return;}
  if(x>=488){key(SDLK_M);return;}
  if(!menu&&x>=468){key(SDLK_P);return;}
  if(!menu&&x>=445){back();return;}
 }
 if(!menu){
  if(!click)return;
  if(hint>=11&&hint<=14&&y>380&&abs(x-275)>120){if((x<275&&hint>11)||(x>275&&hint<14))cycle(x<275?-1:1);}
  else if(paused&&y>=279&&y<=314)transition(24);
  else if(hint||paused)accept();
  else if(resultReady()&&abs(x-275)<155){
   if(y>=336&&y<=361)transition(24);
   else if(abs(y-(b.state>0?322:300))<12)accept();
   else if(b.state<0&&submitScore()&&abs(y-324)<12)transition(95);
  }
  return;
 }
 if(page==0){if(click)accept();return;}
 if(page==135){if(click&&abs(x-267)<150){if(abs(y-499)<13)transition(24);else if(totalScore&&abs(y-471)<13)transition(95);}return;}
 if(page==24){hover=abs(x-275)<149&&y>=455&&y<=519;if(click&&hover)accept();return;}
 if(page!=34&&y>=(page==75||page==115?448:page==85||(page>=105&&page<=109)?395:427)&&abs(x-275)<72){if(click)back();return;}
 if(page>=105&&page<=109&&y>385&&abs(x-275)>110){if(click&&((x<275&&page>105)||(x>275&&page<109)))cycle(x<275?-1:1);return;}
 if(page==34&&abs(x-275)<165&&y>=281&&y<421)focus=(y-281)/35;
 else if(page==44&&y>75&&y<350)focus=x>=275;
 else if(page==55||page==65){
  int target=page==55?0:int(x>275);
  if(selectedAt[target]>=0)return;
  int cx=page==55?275:target?396:155;
  if(abs(x-cx)>86||y<110||y>330)return;
  choosing=target;focus=x<cx-25?0:x>cx+25?2:1;
 }else if(page==75&&x>=86&&x<466&&y>=75&&y<443)focus=(y-75)/46*5+(x-86)/76;
 else return;
 if(!over||oldFocus!=focus||oldTarget!=choosing)hoverAt=now;
 hover=true;if(click)accept();
}
void background(){
 if(menu){
  if(page==0)return;
  int snow=since(0);
  for(int j=-2;j<=2;j++)for(int i=-center/128-1;i<=center/128+1;i++)
   motion::draw(570,0,snow,center+i*128,275+j*136,2);
 }
}
void soundIcons(){
 auto icon=[](int symbol,int x,int w,bool off=false){
  bool over=mouseX>=x&&mouseX<x+w&&mouseY>=22&&mouseY<40;
  motion::draw(symbol,(off?10:0)+(over?5:0),0,offset+x,22);
 };
 if(!menu){icon(4329,453,16);icon(4323,473,14);}
 icon(4337,488,22,muted);icon(4343,513,18,!fx);
}
void nitromeIntro(double seconds){
 // The root places symbol 5283 at (275,275) with scale 2. The exported
 // pieces already include that transform. Only extend the gradient.
 const double frame=clamp(seconds*30.,0.,255.);
 int t=int(frame);
 float phase=float(frame-t);
 for(int side=0;side<2;side++){
  SDL_FRect from{side?549.f:0.f,0,1,550};
  SDL_FRect to{side?float(offset+549):0.f,0,float(offset+1+side*(1+viewWidth%2)),550.01f};
  SDL_RenderTexture(renderer,ui[2000].tex,&from,&to);
 }
 SDL_FRect stage{float(offset),0,550,550.01f};
 SDL_RenderTexture(renderer,ui[2000].tex,nullptr,&stage);
 auto part=[&](const intro::Draw &d){
  if(!d.id)return;
  auto &im=ui[d.id];
  SDL_FRect dest{offset+d.x+phase*d.dx,d.y+phase*d.dy,float(im.w),float(im.h)};
  SDL_RenderTexture(renderer,im.tex,nullptr,&dest);
 };
 for(int i=intro::starts[t];i<intro::starts[t+1];i++)part(intro::layers[i]);
 part(intro::shine[t][min(7,int(phase*8))]);
 if(frame>135&&frame<158){
  auto tex=ui[intro::glow.id].tex;
  double opacity=frame<145?(frame-135)/10.:(158-frame)/13.;
  SDL_SetTextureAlphaMod(tex,Uint8(round(255*opacity)));
  part(intro::glow);SDL_SetTextureAlphaMod(tex,255);
 }
 part(intro::credit);
}
void title(){
 if(page==0){nitromeIntro(now);return;}
 int tick=since(pageAt);
 if(page==24||page==34)motion::draw(5297,0,since(logoAt),offset+104,47,2);
 picture(page==24&&!hover&&tick%20>=10?25:page,center,275);
 if(page==34){
  if(hover){
   for(int side:{-144,116})motion::draw(429,0,since(hoverAt),center+side,284+35*focus);
  }
  if(tick<25)motion::draw(5304,0,tick,offset+101,261);
 }
 if(page==44){
  motion::draw(5081,0,hover&&focus==0?since(hoverAt):0,offset+127,211,2);
  if(hover&&focus==1)motion::draw(5092,0,since(hoverAt),offset+324,206,2);
  else picture(440,offset+395,218);
 }
 if(page==65||page==55){
  for(int i=0;i<(page==55?1:2);i++){
   int x=page==55?275:i?396:155;
   int action=0,t=0;
   if(selectedAt[i]>=0){
    action=array<int,3>{2,3,1}[skins[i]];t=since(selectedAt[i]);
   }else if(hover&&choosing==i&&(!turn||skins[1-i]!=array<int,3>{2,0,1}[focus])){
    action=4+focus;t=since(hoverAt);
   }
   motion::draw(682,action,t,offset+x,page==55?232:218,1,action>=4);
  }
 }
 if(page>=105&&page<=109)motion::draw(4833,page-105,since(helpAt),offset+53,67);
 if(page==75){
  for(int i=0;i<40;i++){
   bool open=i==0||best[i-1];
   int x=offset+123+(i%5)*76+(i>=5&&i<15),y=98+i/5*46;
   motion::draw(4353,!open?20:hover&&focus==i?10:0,0,x,y);
   if(open)label(to_string(i+1),x,y);
  }
 }
 if(page==44||page==55||page==65||page==75||page==85||page==115||(page>=105&&page<=109)){
  int y=page==75||page==115?476:page==85?427:page>=105?420:456;
  if(abs(mouseX-275)<62&&abs(mouseY-y)<27){
   motion::draw(4357,10,0,center,y);label("BACK",center,y);
  }
 }
 if(page==95){
  if(abs(mouseX-275)<62&&abs(mouseY-458)<27)motion::draw(4357,10,0,center,458);
  label("BACK",center,458);
 }
 if(page==135){
  motion::draw(5340,0,tick,offset+22,16,2);
  label("CONGRATULATIONS!",center,36);
  int sum=totalScore;
  if(countP==2)label(wins[0]==wins[1]?"OVERALL DRAW!":wins[0]>wins[1]?"OVERALL PLAYER 1 WIN!":"OVERALL PLAYER 2 WIN!",center,434);
  label("TOTAL SCORE = "+to_string(100000000+sum).substr(1),center,406);
  if(totalScore)label("SUBMIT SCORE",center-8,475);
  label("BACK TO TITLE",center-8,503);
 }
 soundIcons();
}
void hud(){
 SDL_Rect bar{0,0,550,46},dest{offset,0,550,46};
 if(countP==1){
  bar.w=dest.w=166;texture(ui[125].tex,&bar,&dest);
  bar.x=212;dest.x=offset+212;bar.w=dest.w=338;
 }
 texture(ui[125].tex,&bar,&dest);

 for(int j=0;j<countP;j++){
  int x=offset+30+j*160;
  int base=800+10*j;
  picture(base+j+1,x-10,31,2);picture(900+j,x+8,31,2);
  string score=to_string(100000+b.score[j]%100000).substr(1);
  for(int i=0;i<5;i++)picture(base+score[i]-'0',x+35+i*20,31,2);
 }
 int elapsed=b.ticks;
 motion::draw(718,0,elapsed,offset+335,12,2);
 int seconds=max(0,(3025-elapsed)/25);
 picture(1000+'0'+seconds/60,offset+385,31,2);
 picture(1000+'0'+seconds%60/10,offset+414,31,2);
 picture(1000+'0'+seconds%10,offset+434,31,2);
 soundIcons();
 if(elapsed>=30&&elapsed<117){
  // Alpha multipliers from MessageOverlay (frames 1-87).
  int age=elapsed-30;
  double opacity=age<3?age*age/9.:age<68?1.:(86-age)*(86-age)/361.;
  string text="LEVEL "+to_string(selected+1);
  for(unsigned char c:text)if(c!=' ')SDL_SetTextureAlphaMod(ui[1000+c].tex,round(255*opacity));
  label(text,center+2,275);
  for(unsigned char c:text)if(c!=' ')SDL_SetTextureAlphaMod(ui[1000+c].tex,255);
 }
 picture(722,center,519,2);
 vector<int> waves;
 for(int i=0;i<10;i++)if(any_of(b.fruit.begin(),b.fruit.end(),[&](auto &f){return f.type==order[i];}))waves.push_back(i);
 for(int i=0;i<int(waves.size());i++){
  int index=waves[i],x=center+40*i-20*(int(waves.size())-1);
  motion::draw(778,2*index+int(index<b.wave),0,x,518);
  if(index==b.wave)motion::draw(739,0,elapsed,x-28,488,2);
 }
 if(hint||paused||resultReady()){

  int id=hint?hint:paused?1:b.state>0?31:41;
  if(id==31&&countP==2)id=winner()==0?51:winner()==1?61:71;
  float slide=popupOffset();
  if(id<15)picture(200+id,center,275+slide);
  else motion::draw(4853,id-1,0,center,275+slide);
  auto marker=[&](int y){
   // Symbol 430 has a narrower hit area and markers than symbol 4382.
   bool narrow=hint>=11&&hint<=14;
   if(abs(mouseX-275)<(narrow?104:155)&&abs(mouseY-y)<12&&slide<1)
    for(int side:{-1,1})motion::draw(429,0,since(popupAt),center-14+side*(narrow?90:130),y-14);
  };
  if(paused){marker(261);marker(288);}
  if(hint)marker(hint<15?414:355);
  if(hint>=11&&hint<=14){motion::draw(4833,hint-11,since(helpAt),offset+53,67+slide);return;}
  if(paused)return;
  if(hint){
   label(array<string,4>{"HOT TILES","CAMPFIRES","ARROW TILES","INVISIBLE BLOCKS"}[(hint-15)/4],center,174+slide);
   label("CONTINUE",center,359+slide);
  }else{
   label(id==51?"PLAYER 1 WINS!":id==61?"PLAYER 2 WINS!":id==71?"DRAW!":b.state>0?"LEVEL COMPLETE!":"TOTAL MELTDOWN!",center,170+slide);
   int score=submitScore();
   score=min(score,147*max(0,since(resultStart())-14));
   int scoreY=b.state>0?(id==31?287:285):263;
   label("SCORE =",center-80,scoreY+slide);
   label(to_string(100000000+score).substr(1),center+65,scoreY+slide);
   if(id>=51){
    for(int j=0;j<2;j++)
     motion::draw(4852,skins[j]+(id==51+10*j?3:0),0,center+(j?102:-111),224+slide);
    label(to_string(wins[0]),center-60,229+slide);
    label(to_string(wins[1]),center+60,229+slide);
   }
   if(b.state>0){label("CONTINUE",center,(id==31?326:324)+slide);marker(id==31?322:320);}
   else{
    label("RESTART",center,304+slide);marker(300);
    if(submitScore()){label("SUBMIT SCORE",center,328+slide);marker(324);}
   }
   label("BACK TO MENU",center,(id>=51?348:352)+slide);marker(id>=51?344:348);
  }
 }
}
