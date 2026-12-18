#define main gameEntry
#include "../main.cpp"
#undef main
#include <cassert>
int main(){
 muted=true;fx=false;now=1;
 auto click=[](int x,int y){pointer(offset+x,y,true);};
 auto settle=[](){now+=2;updateTransition();};
 for(int players:{1,2}){
  openMenu(24);click(275,488);assert(page==34);
  click(275,298);settle();assert(page==44);
  click(players==1?150:390,205);settle();
  assert(countP==players&&page==(players==1?55:65));
  click(players==1?275:155,200);
  assert(skins[0]==0&&turn==1);
  if(players==2){
   click(396,200);assert(turn==1);
   click(446,200);assert(turn==2&&skins[1]==1);
  }
  settle();assert(page!=75);settle();assert(page==75);
  click(199,98);assert(pending==-1);
  click(123,98);settle();assert(!menu&&int(b.players.size())==players);
  hint=11;helpAt=popupAt=now;
  assert(popupOffset()==550);
  now+=.51;assert(popupOffset()==0);
  for(int n=12;n<=14;n++){click(433,423);assert(hint==n);}
  click(275,416);assert(closingPopup());
  now+=.47;updateTransition();assert(!hint);
  key(SDLK_P);assert(paused);now+=.51;
  key(SDLK_P);settle();assert(!paused);
  b.state=1;resultAt=now;now+=2;b.finishTicks=51;
  assert(resultReady());now+=.6;click(275,322);
  assert(pending==125&&nextLevel==1&&selected==0&&b.state==1);
  now+=24*step;updateTransition();key(SDLK_R);assert(selected==0&&b.n==0);
  now+=1.1*step;updateTransition();assert(selected==1&&b.n==1&&!b.state&&inTransition());
  settle();
  b.state=-1;resultAt=now;now+=4;b.finishTicks=119;
  assert(resultReady());now+=.6;click(275,300);
  assert(pending==125&&selected==1&&b.state==-1);
  settle();assert(selected==1&&!b.state);
  b.ticks=120;key(SDLK_R);assert(pending==125&&b.ticks==120);
  settle();assert(!b.ticks&&b.n==1);
 }
 openMenu(34);click(275,368);settle();
 for(int n=105;n<=109;n++){assert(page==n);if(n<109)click(435,420);}
 click(275,420);settle();assert(page==24);
 click(275,487);click(275,333);settle();assert(page==85);
 click(275,427);settle();assert(page==24);
 click(275,487);click(275,403);settle();assert(page==115);
 click(275,476);settle();assert(page==24);
 cout<<"OK: menu navigation, one/two players, hints, pause, help, results, credits, scores\n";
}
