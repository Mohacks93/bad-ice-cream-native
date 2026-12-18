#pragma once
#include "motion_ids.h"

namespace motion {
SDL_Texture *pages[pageCount]{};
bool load(){
 ifstream in("motion.bin",ios::binary);
 for(auto &tex:pages){
  Uint32 height,runs;
  if(!in.read((char*)&height,4)||!in.read((char*)&runs,4)||!height||height>2048||runs>2048*height)return false;
  vector<Uint32> buf(2048*height),data(runs*2);
  if(!in.read((char*)data.data(),runs*8))return false;
  size_t position=0;
  for(unsigned i=0;i<runs;++i){
   const auto length=data[i*2];
   if(length>buf.size()-position)return false;
   fill_n(buf.begin()+position,length,data[i*2+1]);position+=length;
  }
  if(position!=buf.size())return false;
  tex=SDL_CreateTexture(renderer,SDL_PIXELFORMAT_RGBA32,SDL_TEXTUREACCESS_STATIC,2048,height);
  if(!tex||!SDL_UpdateTexture(tex,nullptr,buf.data(),8192))return false;
  SDL_SetTextureScaleMode(tex,SDL_SCALEMODE_NEAREST);
  SDL_SetTextureBlendMode(tex,SDL_BLENDMODE_BLEND);
 }
 return true;
}
void release(){for(auto tex:pages)SDL_DestroyTexture(tex);}
void draw(int symbol,int frame,int tick,float x,float y,float zoom=1,bool loop=true,int opacity=255){
 int key=symbol*256+frame;
 auto c=lower_bound(begin(clips),end(clips),key,[](const Clip &c,int k){return c.key<k;});
 if(c==end(clips)||c->key!=key)return;
 tick=max(0,tick);
 const auto &r=regions[c->first+(loop?tick%c->count:min(tick,c->count-1))];
 SDL_FRect src{float(r.x),float(r.y),float(r.w),float(r.h)};
 SDL_FRect dst{x+r.left*zoom,y+r.top*zoom,r.w*r.scale*zoom,r.h*r.scale*zoom};
 if(dst.x>=viewWidth||dst.y>=550||dst.x+dst.w<=0||dst.y+dst.h<=0)return;
 if(opacity!=255)SDL_SetTextureAlphaMod(pages[r.sheet],opacity);
 SDL_RenderTexture(renderer,pages[r.sheet],&src,&dst);
 if(opacity!=255)SDL_SetTextureAlphaMod(pages[r.sheet],255);
}
}
