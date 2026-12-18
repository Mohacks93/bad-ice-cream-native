#include <SDL3/SDL.h>
#include <cassert>
#include <iostream>
void effect(int){}
#include "game.h"

Board arena(int players=1){
 Board b(0,players);
 b.foes.clear();b.grid.assign(b.w*b.h,Cell{});
 b.fruit={{3,1,1}};b.wave=0;b.left=1;
 b.players[0]={1,5,5};
 if(players==2)b.players[1]={2,7,5};
 return b;
}
void collisions(){
 Input input[2]={{0,false},{2,false}};
 auto b=arena(2);
 for(int i=0;i<2;i++)b.tick(input);
 auto &p=b.players[0];
 assert(p.X()==5);
 b.tick(input);
 assert(p.tx==6&&b.players[1].tx==7);
 assert(abs(p.visualX(.5)-(5+1./12))<1e-10);
 for(int i=0;i<5;i++)b.tick(input);
 assert(p.X()==6&&b.players[1].X()==7);
 for(int kind:{0,1,2}){
  auto g=arena();auto &c=g.cell(6,5);
  if(!kind)c.wall=true;else if(kind==1)c.ice=true;else c.special=30;
  for(int j=0;j<20;j++)g.tick(input);
  assert(g.players[0].X()==5);
 }
 auto e=arena();
 e.foes.push_back({13,6,5,2});e.tick(input);
 assert(e.state==-1);
 auto g=arena();g.cell(9,5).wall=true;
 input[0]={0,true};g.tick(input);input[0].d=-1;
 for(int i=1;i<9;i++)g.tick(input);
 assert(!g.cell(6,5).ice);g.tick(input);assert(g.cell(6,5).ice);
 for(int i=0;i<10;i++)g.tick(input);
 assert(g.cell(8,5).ice&&!g.cell(9,5).ice&&!g.cell(10,5).ice);
 input[0].shoot=true;
 for(int i=0;i<10;i++)g.tick(input);
 assert(g.cell(6,5).animation==1220);
 for(int i=0;i<28;i++)g.tick(input);
 assert(g.cell(6,5).ice);
 g.tick(input);assert(!g.cell(6,5).ice);
 for(int i=0;i<6;i++)g.tick(input);
 for(int j=6;j<9;j++)assert(!g.cell(j,5).ice);

 auto moving=arena();
 auto &player=moving.players[0];
 player.go(0);
 player.move(step,5);
 moving.rays.push_back({4,5,0,true,0});
 moving.ice(step);
 // Walker.walk immediately transfers ownership to the destination.
 assert(moving.cell(5,5).ice);
 assert(!moving.occupied(5,5)&&moving.occupied(6,5));
 assert(moving.paths(true)[5*moving.w+5]==0);
 for(int i=0;i<5;i++)player.move(step,5);
 assert(moving.paths(true)[5*moving.w+6]==0);
 for(auto [sequence,life]:{pair{1220,29},pair{1250,12},pair{1270,46}}){
  Cell block;block.ice=true;block.animate(sequence);
  for(int i=1;i<life;i++){block.advance();assert(block.ice);}
  block.advance();assert(!block.ice);
 }
}
vector<double> replay(int hz){
 auto b=arena();PhysicsClock clock;Input input[2];vector<double> log;
 for(int frame=0;frame<12*hz;frame++){
  auto alpha=clock.advance(1./hz,[&](){
   input[0]={int(b.ticks/30)%4,b.ticks%37==0};
   b.tick(input);auto &p=b.players[0];
   log.insert(log.end(),{p.X(),p.Y(),b.camX,b.camY,double(b.left),double(b.rays.size())});
   for(auto &c:b.grid)log.push_back(c.ice);
  });
  assert(alpha>=0&&alpha<=1);
 }
 assert(b.ticks==360);return log;
}
void enemyTimelines(){
 Input keys[2];
 for(int type:{17,18,19}){
  auto g=arena();g.players[0]={1,8,5};g.foes={{type,5,5,0}};
  // Seal the passage so the only path is through two adjacent blocks.
  for(int x=0;x<g.w;x++)g.cell(x,4).wall=g.cell(x,6).wall=true;
  g.cell(6,5).ice=g.cell(7,5).ice=true;
  int impact=type==17?45:type==18?13:91;
  for(int t=1;t<impact;t++){
   g.tick(keys);assert(g.foes[0].attack==t&&g.cell(6,5).animation==0);
   if(type==19&&(t==35||t==65))assert(g.cell(6,5).flash==7);
  }
  g.tick(keys);assert(g.cell(6,5).animation==1250);
  assert((g.cell(7,5).animation==1250)==(type==17));
  if(type==17)assert(g.cell(7,5).zap==12);
  for(int t=0;t<12;t++)g.tick(keys);
  assert(!g.cell(6,5).ice);
 }
 auto log=arena();log.players[0]={1,10,5};log.foes={{21,5,5,0}};
 auto &roller=log.foes[0];roller.steps=1;
 for(int i=0;i<18;i++){log.tick(keys);assert(roller.X()==5&&roller.rolling);}
 log.tick(keys);assert(abs(roller.X()-5-10./36)<1e-8);
 auto fly=arena();fly.players[0]={1,9,5};fly.foes={{20,5,5,0}};
 for(int y=0;y<fly.h;y++)fly.cell(6,y).wall=true;
 for(int i=0;i<9;i++)fly.tick(keys);
 assert(fly.foes[0].lift==36&&fly.foes[0].X()==5);
 for(int i=0;i<47;i++)fly.tick(keys);
 assert(fly.foes[0].lift==0&&fly.foes[0].X()==7&&fly.foes[0].wait>0);
 auto tower=arena();tower.foes={{22,1,5,0}};
 tower.foes[0].warp=177;
 for(int i=0;i<88;i++)tower.tick(keys);
 assert(tower.foes[0].x==1&&tower.foes[0].warp==89);
 tower.tick(keys);assert(tower.foes[0].warp==88);
 auto flower=arena(2);flower.foes={{23,2,2,0}};
 for(int d=0;d<4;d++)flower.cell(2+dx[d],2+dy[d]).wall=true;
 for(int i=0;i<181;i++)flower.tick(keys);
 assert(flower.foes[0].form==35&&flower.foes[0].target==0);
 for(int i=0;i<181;i++)flower.tick(keys);
 assert(flower.foes[0].form==-20);
 for(int i=0;i<181;i++)flower.tick(keys);
 assert(flower.foes[0].form==35&&flower.foes[0].target==1);
 for(int type:{13,14,15,16}){
  auto g=arena();g.foes={{type,1,5,0}};
  for(int x=0;x<g.w;x++)g.cell(x,4).wall=g.cell(x,6).wall=true;
  g.tick(keys);
  assert(abs(g.foes[0].X()-1-array<double,4>{1.5,3,1,4}[type-13]/36)<1e-8);
 }
}
void fruitAndFire(){
 Input keys[2];
 auto g=arena();g.fruit={{8,6,5}};g.wave=3;
 g.tick(keys);assert(!g.fruit[0].dead);
 g.players[0].go(0);g.players[0].move(step,5);
 g.tick(keys);assert(g.fruit[0].dead&&g.score[0]==50);
 auto fire=arena();auto &tile=fire.cell(5,5);tile.special=28;tile.ice=true;
 fire.tick(keys);tile.ice=false;
 for(int i=0;i<177;i++)fire.tick(keys);
 assert(!fire.players[0].dead);fire.tick(keys);assert(fire.players[0].dead);
 auto g2=arena();g2.fruit={{3,6,5}};keys[0].d=0;
 for(int i=0;i<3;i++)g2.tick(keys);
 assert(!g2.fruit[0].dead);
 g2.tick(keys);assert(g2.fruit[0].dead&&g2.wave==1);
 for(int i=0;i<9;i++)g2.tick(keys);
 assert(g2.state==1);
}
void deathTimelines(){
 for(int cause:{0,1,2})for(int count:{1,2}){
  auto g=arena(count);
  Input keys[2];
  if(cause==0)g.foes.push_back({13,6,5,2});
  else if(cause==1){g.cell(6,5).special=28;keys[0].d=0;}
  else{auto &c=g.cell(5,5);c.special=28;c.cool=step;}
  for(int t=0;t<10&&!g.players[0].dead;t++)g.tick(keys);
  int death=g.ticks;assert(g.players[0].deathTick==death);
  g.foes.clear();
  for(int t=1;t<=240;t++){
   g.tick(keys);assert(g.players[0].deathTick==death);
   assert(g.finished()==(count==1&&t>=119));
  }
  assert(g.ticks==death+(count==1?119:240));
 }
}
int main(){
 deathTimelines();
 enemyTimelines();fruitAndFire();
 collisions();
 auto ref=replay(30);
 for(int hz:{60,120,144,165,180,240,360,500})assert(ref==replay(hz));
 for(int n=0;n<40;n++)for(int count:{1,2}){
  Board b(n,count);auto d=b.paths(true);
  for(auto &f:b.fruit)assert(d[f.y*b.w+f.x]!=9999||f.type==12);
  for(auto &p:b.players)assert(p.x||p.y);
  Input in[2];
  for(int j=0;j<450;j++){
   if(j%11==0)for(auto &k:in)k={rand()%4,rand()%2==0};
   b.tick(in);
   for(auto list:{&b.players,&b.foes,&b.fruit})
    for(auto &u:*list)assert(b.valid(u.tx,u.ty)&&isfinite(u.X())&&isfinite(u.Y()));
  }
 }
 Board c(23,1);c.foes.clear();c.wave=1;c.nextWave();
 assert(c.wave==1);Input in[2];
 for(int i=0;i<297;i++)c.tick(in);
 // The original checks occupancy, not path distance. Level 24 deliberately
 // has cherries on both sides of the wall surrounding the play area.
 auto checkCherries=[&](){
  vector<bool> seen(c.w*c.h);
  for(auto &f:c.fruit)if(f.type==12&&!f.dead){
   assert(f.warped&&c.freeAt(f.tx,f.ty)&&!c.occupied(f.tx,f.ty));
   int pos=f.ty*c.w+f.tx;assert(!seen[pos]);seen[pos]=true;
  }
 };
 checkCherries();
 auto distance=c.paths(true);
 vector<bool> visited(c.fruit.size());
 for(auto &tile:c.grid)tile.ice=false;
 for(int turn=0;turn<20;turn++){
  for(int i=0;i<301;i++)c.tick(in);
  checkCherries();
  for(size_t i=0;i<c.fruit.size();i++){
   auto &f=c.fruit[i];if(f.type==12&&distance[f.ty*c.w+f.tx]<9999)visited[i]=true;
  }
 }
 for(size_t i=0;i<c.fruit.size();i++)if(c.fruit[i].type==12)assert(visited[i]);
 cout<<"OK: 11 enemy types, fruit, fire, collisions, ice, 30-500 Hz, 40 maps x 2 modes, level 24 teleportation\n";
}
