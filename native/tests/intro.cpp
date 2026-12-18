// Render with the same SDL code as the real-time intro. No sound or frame limiter.
#define main gameEntry
#include "../main.cpp"
#undef main
#include <cassert>
int main(int argc,char **argv){
 if(argc!=2)return 1;
 SDL_SetMainReady();
 if(!SDL_Init(SDL_INIT_VIDEO))return 2;
 window=SDL_CreateWindow("Nitrome",978,550,SDL_WINDOW_HIDDEN);
 renderer=SDL_CreateRenderer(window,"software");
 if(!renderer||!loadUI())return 3;
 filesystem::path folder=argv[1];filesystem::create_directories(folder);
 auto take=[&](double frame,string name){
  SDL_SetRenderDrawColor(renderer,255,0,255,255);SDL_RenderClear(renderer);
  nitromeIntro(frame/30);
  auto p=SDL_RenderReadPixels(renderer,nullptr);
  if(!p||!SDL_SaveBMP(p,(folder/(name+".bmp")).string().c_str()))throw runtime_error(SDL_GetError());
  SDL_DestroySurface(p);SDL_RenderPresent(renderer);
 };
 for(int t=0;t<256;t++)take(t+1e-8,to_string(t));
 for(int i=0;i<8;i++)take(133.0+i/8.0+1e-8,"motion-"+to_string(i));
 for(auto [width,height]:{pair{1920,1080},pair{3072,1920},pair{3440,1440}}){
  if(!SDL_SetWindowSize(window,width,height))return 4;
  SDL_SyncWindow(window);SDL_PumpEvents();resizeView();
  take(205,"screen-"+to_string(width));
 }
 for(auto &im:ui)if(im.tex)SDL_DestroyTexture(im.tex);
 SDL_DestroyRenderer(renderer);SDL_DestroyWindow(window);SDL_Quit();
}
