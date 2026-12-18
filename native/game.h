#pragma once
#include <vector>
#include <array>
#include <algorithm>
#include <cmath>
#include <queue>
#include <random>
#include <string>
using namespace std;
struct Level {int w,h; vector<int> tiles;vector<array<int,3>> items;};
SDL_Rect src[5300];
#include "data.h"
constexpr int dx[]={1,0,-1,0},dy[]={0,1,0,-1},order[]={3,12,6,8,4,5,10,11,9,7};
constexpr double step=1./30;
struct PhysicsClock{
 double remainder=0;
 template<class F> double advance(double elapsed,F update){
  remainder+=elapsed;
  while(remainder+1e-12>=step){update();remainder-=step;}
  return clamp(remainder/step,0.,1.);
 }
};
struct Unit{
 int type,x,y,dir=1,tx=x,ty=y;
 double progress=1,wait=0;
 bool dead=false;
 int held=0,shot=0,steps=0,flight=0,cycle=0,warp=0;
 double lift=0,prevLift=0;
 bool rolling=false;
 int deathTick=-1;
 bool breaking=false,walking=false,warped=false,leftHit=false,rightHit=false;
 int attack=0,rollTimer=0,form=0,target=-1,turnTimer=0,nextTarget=0;
 int poseKey=-1,poseStart=0,collectedAt=-1,stomp=0;
 int shotPose=0,shotDir=1;
 double prevX=double(x),prevY=double(y);
 void snapshot(){prevLift=lift;prevX=X();prevY=Y();}
 double visualX(double alpha)const{return prevX+alpha*(X()-prevX);}
 double visualY(double alpha)const{return prevY+alpha*(Y()-prevY);}
 double X()const{return x+(tx-x)*progress;}
 double Y()const{return y+(ty-y)*progress;}
 void go(int d,int len=1){dir=d;tx=x+dx[d]*len;ty=y+dy[d]*len;progress=0;}
 void move(double dt,double speed){
  wait=max(0.,wait-dt);if(wait<1e-10)wait=0;
  if(progress<1){
   progress=min(1.,progress+dt*speed/(abs(tx-x)+abs(ty-y)));
   if(progress>1-1e-9){progress=1;x=tx;y=ty;}
  }
 }
};
struct Ray{int x,y,d;bool add;int delay=2;int range=0;};
struct Cell{bool wall=false,ice=false,disabled=false;int special=0;double cool=0;
 int animation=0,age=0,flash=0,zap=0,relit=0;
 void animate(int sequence){animation=sequence;age=0;}
 void advance(){
  if(flash)--flash;
  if(zap)--zap;
  if(!animation)return;
  ++age;
  if((animation==1220&&age>=29)||(animation==1250&&age>=12)||(animation==1270&&age>=46)){
   ice=false;animate(0);
  }else if(animation==1200&&age>=16)animate(1320);
  else if(animation==1320&&age>=30)animate(0);
 }
};
struct Input{int d=-1;bool shoot=false;};
struct Board{
 int w,h,n,wave=0,left=0,score[2]={},state=0;
 double time=0,camX=0,camY=0,lastCamX=0,lastCamY=0;
 int ticks=0,waveStart=0,finishTicks=0;
 bool finished()const{return state&&finishTicks>=(state>0?51:119);}
 void camera(){
  double x=0,y=0;int alive=0;
  for(auto &p:players)if(!p.dead){x+=(p.X()+.5)*36;y+=p.Y()*36;alive++;}
  if(!alive)return;
  auto follow=[](double old,double target,int cells){
   double edge=550-cells*36;
   return edge>0?edge/2:clamp((old+275-target)*.5,edge,0.);
  };
  camX=follow(camX,x/alive,w);camY=follow(camY,y/alive,h);
 }
 vector<Cell> grid;
 vector<Unit> players,foes,fruit;
 struct Feather{int type;double x,y;int age=0;};
 vector<Feather> feathers;
 vector<Ray> rays;
 mt19937 rng{137};
 bool valid(int x,int y)const{return x>=0&&y>=0&&x<w&&y<h;}
 Cell& cell(int x,int y){return grid[y*w+x];}
 bool freeAt(int x,int y,bool ignoreIce=false){
  return valid(x,y)&&!cell(x,y).wall&&(ignoreIce||!cell(x,y).ice);
 }
 void nextWave(){
  if(wave<10){
   left=count_if(fruit.begin(),fruit.end(),[&](auto &a){return !a.dead&&a.type==order[wave];});
   waveStart=ticks;return;
  }
  state=1;
 }
 Board(int number,int count):n(number){
  auto &l=levels[n];w=l.w;h=l.h;grid.resize(w*h);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int t=l.tiles[y*w+x];
   if(t==32)cell(x,y).wall=true;
   if(t<34||t==61||t==62|| (t>=69&&t<=91))continue;
   int a=1,b=1;
   if(t==34||t==35||(t>=40&&t<=42)||t==95)a=b=2;
   if(t==52||t==53||t==57)a=2;
   if(t>=54&&t<=56)b=2;
   if(t==58||t==59)a=5,b=3;
   if(t==60)a=b=4;
   for(int i=x;i<x+a;i++)for(int j=y-(t==95);j<y+b-(t==95);j++)
    if(valid(i,j))cell(i,j).wall=true;
  }
  players.resize(count,Unit{1,0,0});
  for(auto [t,x,y]:l.items){
   if(t<=2){if(t<=count)players[t-1]=Unit{t,x,y};}
   else if(t<=12)fruit.push_back({t,x,y});
   else if(t<=23)foes.push_back({t,x,y});
   else if(t==31)cell(x,y).ice=true;
   else cell(x,y).special=t;
  }
  for(auto &p:players)cell(p.x,p.y).wall=cell(p.x,p.y).ice=false;
  for(auto &f:fruit)f.dir=f.type==9?3:2;
  for(auto &a:foes)if(a.type==23)a.nextTarget=rng()%count;
  nextWave();for(int i=0;i<5;i++)camera();lastCamX=camX;lastCamY=camY;
 }
 bool occupied(int x,int y){
  for(auto list:{&players,&foes})for(auto &a:*list)
   if(!a.dead&&(a.tx==x&&a.ty==y))return true;
  return false;
 }
 void ice(double dt){
  for(auto &r:rays){
   if(r.delay-->0)continue;
   r.x+=dx[r.d];r.y+=dy[r.d];
   if(++r.range>w*h||!freeAt(r.x,r.y,true)){r.range=-1;continue;}
   auto &c=cell(r.x,r.y);
   if(r.range==1)r.add=!c.ice;
   if(c.special==30||c.ice==r.add||(r.add&&occupied(r.x,r.y))){r.range=-1;continue;}
   if(r.range==1)effect(r.add?2:3);
   if(r.add){if(c.special==29)effect(18);c.ice=true;c.animate(c.special==29?1270:1200);}
   else if(c.animation!=1220&&c.animation!=1250)c.animate(1220);
   if(c.special>=24&&c.special<=27){int d=array<int,4>{2,0,3,1}[c.special-24];if(r.d!=d)effect(9);r.d=d;}
   if(c.special==28)c.cool=178*step;

   r.delay=2;
  }
  rays.erase(remove_if(rays.begin(),rays.end(),[](auto &r){return r.range<0;}),rays.end());
  for(auto &c:grid)if(c.special==28||c.special==29){
   if(c.special==28){
    if(c.relit)--c.relit;
    if(c.ice||c.disabled){c.cool=178*step;c.relit=0;}
    else if(c.cool>0){
     c.cool-=dt;
     if(c.cool<1e-8){
      // flame_on_148 becomes lethal at frame 77 and returns to Lit at 88.
      c.cool=0;c.relit=11;
      for(auto &p:players)if(&cell(p.tx,p.ty)==&c)p.dead=true;
     }
    }
   }

  }
 }
 // Player.stepped invalidates the path map on arrival. The destination
 // is reserved for collisions earlier, while the player is still moving.
 vector<int> paths(bool through,bool jumping=false,int target=-1){
  vector<int> dist(w*h,9999);queue<int> q;
  for(auto &p:players)if(!p.dead&&(target<0||target==p.type-1)){int i=p.y*w+p.x;dist[i]=0;q.push(i);}
  while(!q.empty()){
   int k=q.front();q.pop();
   for(int d=0;d<4;d++){
    int x=k%w+dx[d],y=k/w+dy[d],i=y*w+x;
    if(freeAt(x,y,through)){
     int value=dist[k]+1+int(cell(x,y).ice);
     if(dist[i]>value)dist[i]=value,q.push(i);
    }
    if(jumping&&!freeAt(x,y)){
     x+=dx[d];y+=dy[d];i=y*w+x;
     if(freeAt(x,y)&&dist[i]>dist[k]+10)dist[i]=dist[k]+10,q.push(i);
    }
   }
  }
  return dist;
 }
 void teleport(Unit &a){
  vector<int> candidates;
  for(int j=0;j<w*h;j++){
   int x=j%w,y=j/w;
   if(!freeAt(x,y)||occupied(x,y))continue;
   if(any_of(fruit.begin(),fruit.end(),[&](auto &f){return !f.dead&&f.tx==x&&f.ty==y;}))continue;
   candidates.push_back(j);
  }
  if(candidates.empty())return;
  int j=candidates[rng()%candidates.size()];
  a.x=a.tx=j%w;a.y=a.ty=j/w;a.snapshot();
 }
 bool canGo(Unit &a,int d,int len=1,bool avoidFruit=false){
  int x=a.x+dx[d]*len,y=a.y+dy[d]*len;
  if(!freeAt(x,y))return false;
  if(a.type<13&&occupied(x,y))return false;
  if(a.type>=13)for(auto &other:foes)if(other.tx==x&&other.ty==y)return false;
  if(wave<10&&(avoidFruit||a.type<=13))
   for(auto &f:fruit)if(&a!=&f&&!f.dead&&f.type==order[wave]&&f.tx==x&&f.ty==y&&
      (avoidFruit||a.type<13||f.type==9))return false;
  return true;
 }
 void wander(Unit &a){
  int forward=a.dir,l=(forward+3)%4,r=(forward+1)%4,d=forward;
  bool straight=canGo(a,d,1,true),left=canGo(a,l,1,true),right=canGo(a,r,1,true);
  if(!left)a.leftHit=true;else if(!right)a.rightHit=true;
  if(a.leftHit&&left){if(rng()%2)d=l;a.leftHit=a.rightHit=false;}
  else if(a.rightHit&&right){if(rng()%2)d=r;a.rightHit=a.leftHit=false;}
  if(!straight)d=left&&right?(rng()%2?l:r):left?l:right?r:(forward+2)%4;
  if(a.turnTimer--<=0){
   int side=rng()%2?l:r;
   if(side==l?left:right)d=side;
   a.turnTimer=5+rng()%10;
  }
  a.dir=d;
  if(canGo(a,d))a.go(d);
 }
 // Timings refer to the script callbacks on the three Break timelines.
 void strike(Unit &a){
  const int t=a.type,k=a.attack;
  const int x=a.x+dx[a.dir],y=a.y+dy[a.dir];
  if((t==17&&k==43)||(t==18&&k==11)||(t==19&&(k==32||k==62||k==88)))effect(t-7);
  if(t==19&&(k==35||k==65)&&valid(x,y))cell(x,y).flash=7;
  if((t==18&&k==13)||(t==17&&k==45)||(t==19&&k==91))effect(3);
  if(t==18&&k==13){
   for(int i=a.x-1;i<=a.x+1;i++)for(int j=a.y-1;j<=a.y+1;j++)
    if(valid(i,j)&&cell(i,j).ice)cell(i,j).animate(1250);
  }else if(t==17&&k==45){
   int i=x,j=y;
   while(valid(i,j)&&cell(i,j).ice){
    cell(i,j).animate(1250);cell(i,j).zap=12;i+=dx[a.dir];j+=dy[a.dir];
   }
  }else if(t==19&&k==91&&valid(x,y)&&cell(x,y).ice)cell(x,y).animate(1250);
 }
 void think(Unit &a){
  int t=a.type;
  bool breaks=t>=17&&t<=19,fly=t==20;
  if(t==22&&++a.steps>8&&rng()%5<2){a.warp=177;a.steps=0;return;}
  if(t==21){
   if(a.rolling){
    if(canGo(a,a.dir))a.go(a.dir);
    else {a.rolling=false;a.rollTimer=18;effect(16);}
    return;
   }
   if(a.steps++>0)for(int d:{3,1,2,0}){
    if(d==(a.dir+2)%4)continue;
    int x=a.x+dx[d],y=a.y+dy[d];
    for(int length=1;freeAt(x,y);length++,x+=dx[d],y+=dy[d]){
     bool found=any_of(players.begin(),players.end(),[&](auto &p){return !p.dead&&p.tx==x&&p.ty==y;});
     if(!found)continue;
     if(length>1&&canGo(a,d)){a.go(d);a.rolling=true;a.rollTimer=18;return;}
     break;
    }
   }
  }
  if(t==13||t==9){
   for(int i=0;i<4;i++){if(canGo(a,a.dir)){a.go(a.dir);return;}a.dir=(a.dir+1)%4;}
   return;
  }
  if(t==11){
   int x=a.x+dx[a.dir],y=a.y+dy[a.dir];
   if(!freeAt(x,y)&&!occupied(x,y)&&canGo(a,a.dir,2)&&
      none_of(fruit.begin(),fruit.end(),[&](auto &f){return !f.dead&&f.tx==x&&f.ty==y;})){
    a.flight=1;effect(14);a.go(a.dir,2);
   }else wander(a);
   return;
  }
  if(t==15||t==21||(t==23&&a.target<0)){wander(a);return;}
  auto dist=paths(breaks,fly,a.target);
  int here=dist[a.y*w+a.x];
  if(t>=13&&here==9999){wander(a);return;}
  // FlyingEnemy.jumpUpdate tests jumps before walking. Last matching
  // landing wins, in the SWF order LEFT, RIGHT, UP, DOWN.
  if(fly){
   int jump=-1;
   for(int d:{2,0,3,1}){
    int x=a.x+dx[d],y=a.y+dy[d];
    if(freeAt(x,y)||!canGo(a,d,2))continue;
    x+=dx[d];y+=dy[d];
    if(!occupied(x,y)&&dist[y*w+x]==here-10)jump=d;
   }
   if(jump>=0){a.flight=1;a.go(jump,2);return;}
  }
  int best=-1,value=t==23?9999:here,wall=-1;
  for(int d:{2,0,3,1}){
   int x=a.x+dx[d],y=a.y+dy[d];
   if(breaks&&valid(x,y)&&cell(x,y).ice)wall=d;
   if(!canGo(a,d))continue;
   int v=dist[y*w+x];
   if(t<13?v>value:v<value)value=v,best=d;
  }
  if(fly&&best<0){
   for(int d:{2,0,3,1})if(canGo(a,d)&&dist[(a.y+dy[d])*w+a.x+dx[d]]==here+1){best=d;break;}
  }
  if(best<0){
   if(breaks&&wall>=0){a.dir=wall;a.attack=1;return;}
   if(t<13||t==23||here==9999)wander(a);
   return;
  }
  a.go(best);
 }
 void tick(Input in[]){
  if(finished())return;
  if(state)++finishTicks;
  constexpr double dt=step;
  time=++ticks*dt;
  for(auto &c:grid)c.advance();
  for(auto &f:feathers){f.y+=2;f.age++;}
  erase_if(feathers,[](auto &f){return f.age>=50;});
  if(ticks%1001==0){
   vector<Cell*> candidates;
   for(auto &c:grid)if(c.ice&&!c.animation)candidates.push_back(&c);
   if(!candidates.empty())candidates[rng()%candidates.size()]->animate(1320);
  }
  lastCamX=camX;lastCamY=camY;
  for(auto list:{&players,&foes,&fruit})for(auto &u:*list)u.snapshot();
  for(auto &a:foes){
   constexpr double speed[]={1.5,3,1,4,3,3,2,3,3,3,3};
   if(a.stomp)--a.stomp;
   if(a.attack){
    if(++a.attack<=array<int,3>{58,55,103}[a.type-17]){strike(a);continue;}
    a.attack=0;
   }
   if(a.rollTimer){
    if(--a.rollTimer)continue;
    if(!a.rolling)a.stomp=15;
   }
   if(a.type==23){
    if(a.form>0)--a.form;
    else if(a.form<0&&++a.form==0)a.target=-1;
    if(ticks%181==0){
     if(a.target>=0)a.form=-20;
     else{
      a.target=a.nextTarget;
      if(players[a.target].dead&&players.size()==2)a.target=1-a.target;
      if(players.size()==2)a.nextTarget=1-a.nextTarget;
      a.form=35;
     }
     effect(15);
    }
    if(a.form)continue;
   }
   if(a.type==22){
    if(a.warp){
     if(a.warp==89)teleport(a);
     if(--a.warp)continue;
     a.cycle=34;
    }
    a.cycle=(a.cycle+1)%35;
    if(a.cycle==0&&a.progress==1){
     think(a);
     for(auto &p:players)if(p.tx==a.tx&&p.ty==a.ty)p.dead=true;
    }
    if(a.cycle==27)a.stomp=15;
    if(a.cycle<15||a.cycle>=27)continue;
   }else if(a.progress==1&&a.wait==0&&!a.flight)think(a);
   if(a.attack||a.rollTimer||a.warp)continue;
   a.walking=a.progress<1;
   double velocity=a.rolling?10:a.type==23&&a.target>=0?5.5:speed[a.type-13];
   if(a.type==20&&a.flight){
    if(a.flight==16)effect(17);
    if(a.flight<=9)a.lift+=4;
    if((ticks-1)%10==0)feathers.push_back({5069+int(rng()%2),(a.X()+.5)*36,a.Y()*36-a.lift+int(rng()%50)-25});
    if(a.flight>=11&&a.flight<=46)a.move(dt,2*30./36.);
    if(a.flight>=48)a.lift-=4;
    if(++a.flight>56){a.flight=0;a.lift=0;a.wait=15*step;}
   }else a.move(dt,velocity*30/36);
   // stepped() reserves the next destination now, before either player updates.
   if(a.walking&&a.progress==1&&(a.type<=16||a.type==21||a.type==23)){
    think(a);
    a.walking=a.progress<1;
   }
   for(auto &p:players)if(p.tx==a.tx&&p.ty==a.ty)p.dead=true;
  }
  // Active collectibles run before player input. Walking fruit tests the
  // rendered centres while stationary fruit uses the occupied destination.
  for(auto &f:fruit)if(wave<10&&!f.dead&&f.type==order[wave]){
   bool mobile=f.type>=8&&f.type<=11;
   for(auto &p:players){
    if(p.dead||(f.flight>=21&&f.flight<75))continue;
    bool caught=mobile?abs(p.X()-f.X())<1&&abs(p.Y()-f.Y())<1:f.tx==p.tx&&f.ty==p.ty;
    if(!caught)continue;
    f.dead=true;f.collectedAt=ticks;score[p.type-1]+=50;left--;effect(1);break;
   }
   if(f.dead)continue;
   if(f.type==12){if(++f.steps==279)effect(8);if(f.steps>=293){teleport(f);f.steps=-8;f.warped=true;}}
   if(mobile&&ticks-waveStart>=20&&!cell(f.tx,f.ty).ice){
    if(f.progress==1&&f.wait==0&&!f.flight)think(f);
    double velocity=f.type==8?2:f.type==9?1.5:f.type==10?6:f.flight?2:3;
    if(f.flight)f.lift=min(36.,f.lift+4);
    else if(f.lift)f.lift=max(0.,f.lift-4);
    if(!f.flight||(f.flight>=26&&f.flight<62))f.move(dt,velocity*30/36);
    if(f.flight&&++f.flight>77)f.flight=0;
   }
  }
  if(!left&&!state){
   wave++;nextWave();
   if(state)effect(19);
  }
  ice(dt);
  int i=0;
  for(auto &p:players){
   auto &k=in[i++];if(p.dead)continue;
   if(state){p.move(dt,5);continue;}
   if(p.progress==1&&!p.shot){
    if(k.d<0)p.held=0;
    else{
     p.dir=k.d;
     int x=p.x+dx[p.dir],y=p.y+dy[p.dir];
     double sx=(p.x+.5)*36+camX,sy=p.y*36+camY;
     bool inside=(p.dir==0?sx<=532:p.dir==2?sx>=18:p.dir==1?sy<=532:sy>=18);
     if(p.held++>=2&&inside&&freeAt(x,y)&&cell(x,y).special!=30&&
        none_of(players.begin(),players.end(),[&](auto &q){return !q.dead&&q.tx==x&&q.ty==y;})){
      for(auto &a:foes)if(a.tx==x&&a.ty==y)p.dead=true;
      p.go(p.dir);
     }
    }
   }
   if(k.shoot&&!p.shot){
    int x=p.tx+dx[p.dir],y=p.ty+dy[p.dir];
    if(freeAt(x,y,true)){p.shot=1;p.breaking=cell(x,y).ice;}
   }
   k.shoot=false;
   p.shotPose=p.shot;p.shotDir=p.dir;
   if(p.shot){
    if(p.shot==9&&p.breaking)effect(20);
    if(p.shot==7)rays.push_back({p.tx,p.ty,p.dir,!p.breaking});
    if(++p.shot>(p.breaking?16:13)){p.shot=0;if(p.breaking)p.dir=1;}
   }
   p.walking=p.progress<1;
   p.move(dt,5);
   auto &c=cell(p.x,p.y);
   if(p.walking&&p.progress==1&&c.special==28&&c.cool<=0){p.dead=true;c.disabled=true;}
  }
  camera();
  for(auto &p:players)if(p.dead&&p.deathTick<0)p.deathTick=ticks;
  if(!state&&none_of(players.begin(),players.end(),[](auto &p){return !p.dead;}))state=-1;
 }
};
