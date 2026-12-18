// Offline replay using the very same draw functions, without the real-time limiter.
#define main gameEntry
#include "../main.cpp"
#undef main
#include <cassert>
int main(int argc,char **argv){
 if(argc!=2)return 1;
 SDL_SetMainReady();
 if(!SDL_Init(SDL_INIT_VIDEO))return 2;
 window=SDL_CreateWindow("Replay",978,550,SDL_WINDOW_HIDDEN);
 renderer=SDL_CreateRenderer(window,"software");
 if(!renderer||!loadUI()||!motion::load())return 3;
 initRects();
 int h=0;for(auto &r:src)h=max(h,r.y+r.h);
 vector<char> pixels(4096*h);ifstream file("atlas.rgba",ios::binary);
 if(!file.read(pixels.data(),pixels.size()))return 4;
 sheet=SDL_CreateTexture(renderer,SDL_PIXELFORMAT_RGBA32,SDL_TEXTUREACCESS_STATIC,1024,h);
 SDL_UpdateTexture(sheet,nullptr,pixels.data(),4096);
 SDL_SetTextureBlendMode(sheet,SDL_BLENDMODE_BLEND);
 SDL_SetTextureScaleMode(sheet,SDL_SCALEMODE_NEAREST);
 SDL_SetRenderDrawBlendMode(renderer,SDL_BLENDMODE_BLEND);
 muted=true;fx=false;now=0;countP=1;
 filesystem::path folder=argv[1];filesystem::create_directories(folder);
 auto take=[&](string name){
  SDL_SetRenderDrawColor(renderer,245,253,253,255);SDL_RenderClear(renderer);
  muted=false;fx=true;
  background();if(menu)title();else scene();curtain();
  muted=true;fx=false;
  auto pixels=SDL_RenderReadPixels(renderer,nullptr);
  if(!pixels||!SDL_SaveBMP(pixels,(folder/(name+".bmp")).string().c_str()))throw runtime_error(SDL_GetError());
  SDL_DestroySurface(pixels);SDL_RenderPresent(renderer);
 };
 openMenu(34);now=.9;focus=0;hoverAt=now;hover=true;
 for(int i=0;i<60;i++){take("title-"+to_string(i));now+=step;}
 openMenu(55);focus=1;hover=true;hoverAt=now;
 for(int i=0;i<75;i++){
  if(i==20){selectedAt[0]=now;skins[0]=0;}
  take("choice-"+to_string(i));now+=step;
 }
 selected=0;play();alpha=1;
 for(int i=0;i<185;i++){
  input[0]={i<26?2:i>=117&&i<144?0:-1,i==29||i==70};
  advanceGame();now+=step;
  take("play-"+to_string(i));
 }
 for(int level:{4,5,6,7,9,10,11,21,24,31}){
  selected=level-1;play();
  for(int i=1;i<=200;i++){
   input[0]={};advanceGame();now+=step;
   if(i%5==0)take("enemy-"+to_string(level)+"-"+to_string(i));
  }
 }
 // Capture the same camera and light conditions with and without a shadow.
 selected=7;play();
 b.players.clear();b.foes.clear();b.fruit.clear();b.camY=b.lastCamY=0;
 for(int special:{24,25,26,27,28,29}){
  b.cell(5,4).special=special;
  for(int ice:{0,1}){
   b.cell(5,3).ice=ice;
   take("tile-"+to_string(special)+"-"+to_string(ice));
  }
 }
 play();b.foes.clear();b.players[0]={1,7,9,2};b.ticks=120;
 for(int i=0;i<60;i++){
  input[0]={-1,i==0};advanceGame();now+=step;
  if(i==45)take("fire");
 }
 selected=14;play();b.players[0]={1,8,6,0};b.ticks=120;
 for(int i=0;i<150;i++){
  input[0]={0,false};advanceGame();now+=step;
  if(i==7){assert(b.players[0].deathTick==b.ticks);resultAt=now;}
  take("death-"+to_string(i));
 }
 assert(resultReady());pointer(center,300,true);assert(pending==125);
 for(int i=0;i<49;i++){
  now=changeAt+(i+.01)*step;updateTransition();
  assert((i<25)==bool(b.state));
  take("restart-"+to_string(i));
 }
 selected=0;play();hint=11;helpAt=popupAt=now;now+=.9;
 pointer(center,414,false);take("continue");
 for(auto [width,height]:{pair{1920,1080},pair{3072,1920},pair{3440,1440}}){
  if(!SDL_SetWindowSize(window,width,height))return 5;
  SDL_SyncWindow(window);SDL_PumpEvents();resizeView();
  assert(abs(viewWidth-550.*width/height)<1.01);
  float x,y;
  SDL_RenderCoordinatesFromWindow(renderer,width/2.f,height*414.f/550,&x,&y);
  assert(abs(x-center)<1&&abs(y-414)<1);
  take("screen-"+to_string(width));
  double stamp=now;changeAt=now-25*step;take("covered-"+to_string(width));changeAt=stamp-10;
 }
 motion::release();
 for(auto &u:ui)if(u.tex)SDL_DestroyTexture(u.tex);
 SDL_DestroyTexture(sheet);SDL_DestroyRenderer(renderer);SDL_DestroyWindow(window);SDL_Quit();
}
