#pragma once
#include <initializer_list>
#include <SDL3/SDL.h>

namespace bic_audio {
struct Clip {
    SDL_AudioSpec spec{};
    Uint8* data = nullptr;
    Uint32 length = 0;
};
inline const char* const tracks[] = {
    "", "audio/menu.wav", "audio/game.wav", "audio/win.wav", "audio/lose.wav"
};
inline const char* const effects[] = {
    "", "audio/collect.wav", "audio/ice.wav", "audio/break.wav", "audio/select.wav",
    "audio/transition.wav","audio/popup.wav","audio/hurt.wav","audio/cherry.wav",
    "audio/arrow.wav","audio/electric.wav","audio/pound.wav","audio/slap.wav","audio/intro.wav","audio/pineapple.wav","audio/flower.wav","audio/roll.wav","audio/duck.wav","audio/melt.wav","audio/endlevel.wav","audio/kick.wav"
};
inline Clip musicClips[5]{}, effectClips[21]{};
inline SDL_AudioStream* musicStream = nullptr;
inline SDL_AudioStream* voices[8]{};
inline unsigned nextVoice=0;
inline int current = 0;
inline SDL_AudioDeviceID device=0;
inline void prepareIntro(){
    // Hold one device open across the two sound cues. Opening/closing the
    // last physical device mid-animation can block presentation.
    device=SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,nullptr);
    for(int id:{2,13,5})SDL_LoadWAV(effects[id],&effectClips[id].spec,&effectClips[id].data,&effectClips[id].length);
}

inline bool load(Clip& clip, const char* path) {
    return clip.data || SDL_LoadWAV(path, &clip.spec, &clip.data, &clip.length);
}
inline void destroy(SDL_AudioStream*& stream) {
    if (stream) SDL_DestroyAudioStream(stream);
    stream = nullptr;
}
inline SDL_AudioStream* play(Clip& clip) {
    SDL_AudioStream* stream = SDL_OpenAudioDeviceStream(
        device?device:SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &clip.spec, nullptr, nullptr);
    if (!stream) return nullptr;
    if (!SDL_PutAudioStreamData(stream, clip.data, static_cast<int>(clip.length)) ||
        !SDL_ResumeAudioStreamDevice(stream)) {
        SDL_DestroyAudioStream(stream);
        return nullptr;
    }
    return stream;
}
}

inline void music(int id) {
    using namespace bic_audio;
    if (id < 0 || id > 4) id = 0;
    if (id == current) return;
    destroy(musicStream);
    current = 0;
    if (!id || !load(musicClips[id], tracks[id])) return;
    musicStream = play(musicClips[id]);
    if (musicStream) current = id;
}
inline void effect(int id) {
    extern bool fx;
    using namespace bic_audio;
    if (!fx || id < 1 || id > 20 || !load(effectClips[id], effects[id])) return;
    auto& voice=voices[nextVoice++%8];
    destroy(voice);
    voice = play(effectClips[id]);
}
inline void audioTick() {
    using namespace bic_audio;
    if (musicStream && (current == 1 || current == 2)) {
        auto& clip = musicClips[current];
        int queued = SDL_GetAudioStreamQueued(musicStream);
        if (queued >= 0 && static_cast<Uint32>(queued) < clip.length)
            SDL_PutAudioStreamData(musicStream, clip.data, static_cast<int>(clip.length));
    } else if (musicStream && SDL_GetAudioStreamQueued(musicStream) == 0) {
        destroy(musicStream);
    }
    for(auto& voice:voices)if(voice&&SDL_GetAudioStreamQueued(voice)==0)destroy(voice);
}
inline void shutdownAudio() {
    using namespace bic_audio;
    destroy(musicStream);
    for(auto& voice:voices)destroy(voice);
    current = 0;
    if(device){SDL_CloseAudioDevice(device);device=0;}
    for (auto& clip : musicClips) { SDL_free(clip.data); clip = {}; }
    for (auto& clip : effectClips) { SDL_free(clip.data); clip = {}; }
}
