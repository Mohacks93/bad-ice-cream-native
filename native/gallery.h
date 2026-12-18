#pragma once
// Reproducible, logical-resolution snapshots for comparison with the source.
void gallery(){
 muted=true;fx=false;now=10;
 auto capture=[](string name){
  SDL_SetRenderDrawColor(renderer,245,253,253,255);SDL_RenderClear(renderer);
  muted=false;fx=true;
  background();if(menu)title();else scene();
  muted=true;fx=false;
  auto pixels=SDL_RenderReadPixels(renderer,nullptr);
  if(!pixels||!SDL_SaveBMP(pixels,("gallery-"+name+".bmp").c_str()))throw runtime_error(SDL_GetError());
  SDL_DestroySurface(pixels);
  SDL_RenderPresent(renderer);
 };
 best.fill(0);
 for(int n:{24,34,44,55,65,75,85,95,105,106,107,108,109,115,135}){
  openMenu(n);now+=1.4;capture(to_string(n));
  if(n==55||n==65||n==44||n==34){
   hover=true;
   for(focus=0;focus<(n==34?4:n==44?2:3);focus++){
    hoverAt=now;now+=.17;capture(to_string(n)+"-"+to_string(focus));
   }
  }
 }
 selected=0;countP=1;play();now+=2;
 for(int n:{1,11,12,13,14,15,19,23,27,31,41,51,61,71}){
  paused=n==1;hint=n>1&&n<30?n:0;
  b.state=n==41?-1:n>=31?1:0;resultAt=now-6;helpAt=now-.9;
  b.finishTicks=b.state>0?51:119;
  countP=n>=51?2:1;b.players.resize(countP,Unit{2,4,4});
  b.score[0]=n==51?50:0;b.score[1]=n==61?50:0;
  capture(to_string(n));
 }
 for(int n=0;n<40;n++){
  countP=1;selected=n;play();
  for(int i=1;i<=89;i++){
   advanceGame();now+=step;
   if(b.state)resultAt=now;
   if(i==89)capture("map-"+to_string(n+1));
  }
 }
}
