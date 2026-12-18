#include <cassert>
#include <cstdio>
#include "../audio.h"
bool fx=true;
int main(){
 assert(SDL_Init(SDL_INIT_AUDIO));
 bic_audio::prepareIntro();
 for(int id: {2,13,5}){
  effect(id);
  auto stream=bic_audio::voices[bic_audio::nextVoice-1];
  if(!stream){std::fprintf(stderr,"%s\n",SDL_GetError());return 2;}
  int first=SDL_GetAudioStreamQueued(stream);
  SDL_Delay(100);
  int second=SDL_GetAudioStreamQueued(stream);
  std::printf("Effect %d: %d -> %d queued bytes\n",id,first,second);
  assert(first>second);
 }
 shutdownAudio();SDL_Quit();
}
