# Building Bad Ice Cream Native

[Project overview](../README.md) · [Español](README.es.md) · [Test report](tests/REPORT.md)

## Build on Linux x86-64

Run all commands from the `native` directory. Install GCC with C++20 support, CMake and the Linux development dependencies for SDL. Extract the SDL 3.2.28 source tree into `SDL3-3.2.28` at the repository root. The included assets are ready to use. The game and build do not require Flash, FFDec or an SWF.

### Linux

```sh
cmake -S ../SDL3-3.2.28 -B ../build-sdl-linux -DCMAKE_BUILD_TYPE=Release -DSDL_TEST_LIBRARY=OFF -DCMAKE_INSTALL_PREFIX="$PWD/../sdl-linux"
cmake --build ../build-sdl-linux -j4
cmake --install ../build-sdl-linux
SDL_PREFIX="$PWD/../sdl-linux" ./build.sh linux
```

Run `./Linux/BadIceCream`. The build also runs `test.cpp`, covering collisions, ice timing, both player modes and replays at 30–500 Hz.

### Windows cross-compilation

Install the POSIX variant of MinGW-w64 for x86-64. The output is `Windows/BadIceCream.exe`.

```sh
cmake -S ../SDL3-3.2.28 -B ../build-sdl-win -DCMAKE_BUILD_TYPE=Release -DSDL_TEST_LIBRARY=OFF -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_C_COMPILER=x86_64-w64-mingw32-gcc -DCMAKE_RC_COMPILER=x86_64-w64-mingw32-windres -DCMAKE_INSTALL_PREFIX="$PWD/../sdl-win"
cmake --build ../build-sdl-win -j4
cmake --install ../build-sdl-win
SDL_PREFIX="$PWD/../sdl-win" ./build.sh win
```

### Packaging

After building both targets, run `./release.sh` with Bash, tar, gzip and zip installed. The Linux, Windows and source archives appear in the repository root.

## Source layout

| Files | Purpose |
| --- | --- |
| `main.cpp`, `ui.h` | Event loop, input, rendering and menus |
| `game.h`, `data.h` | Simulation and maps |
| `audio.h` | PCM WAV playback |
| `motion.h`, `motion_ids.h`, `intro.h` | Animation playback, registration points and intro layers |

The RGBA atlas is 1,024 pixels wide. Each `ui.bin` entry starts with three little-endian 32-bit integers for the ID, width and height, followed by RGBA pixels. It includes menu layers from reference captures and exported artwork.

## Performance and visual tests

Run the executable with `--test` for screenshots and a 720-presentation gameplay benchmark after warm-up. The motion counter compares the player’s horizontal and first enemy’s vertical screen coordinates. The initial reading establishes a baseline. Results go to `test.txt`. Use `--test-intro` for the first 8.5 seconds of the intro and check `intro-test.txt`. Both tests measure SDL presentations.

Generate the gallery without a visible window using `SDL_VIDEO_DRIVER=dummy SDL_AUDIO_DRIVER=dummy ./Linux/BadIceCream --gallery`. BMPs go next to the executable. For additional replays, install Python 3, Pillow and NumPy.

```sh
g++ -std=c++20 -O2 -I../sdl-linux/include tests/frames.cpp -L../sdl-linux/lib -lSDL3 -o ../frames-test
(cd Linux && SDL_VIDEO_DRIVER=dummy LD_LIBRARY_PATH="$PWD" ../../frames-test ../../replay)
python3 tests/verify_scene.py ../replay
python3 tests/preview.py ../replay ../preview
```

Scene checks cover three output sizes, the chocolate wipe, camera movement and shadows on special tiles. The fire and campfire scenarios use prepared starting positions in levels 8 and 15. Reference comparisons require separate captures. Adjust the example paths in `tests/diff.py` for your machine.

## Optional asset conversion

The 11 texture pages in `motion.bin` are 2,048 pixels wide. Each page starts with its height and run count as unsigned 32-bit integers. Each run stores a length and an RGBA pixel. The [clip index](tests/timelines.txt) lists 380 clips with 8,318 frames and 3,356 unique images. Regenerate the bank and `motion_ids.h` together.

The FFDec helpers in `tools` inspect and export the original layers. These commands require a local copy of the original SWF, a JDK, FFDec libraries on CLASSPATH, Pillow and NumPy.

```sh
mkdir -p ../frames
javac -d ../frames tools/Bake.java
java -cp "../frames:$CLASSPATH" -Djava.awt.headless=true Bake ../Bad-Ice-Cream.swf ../frames > ../frames/clips
python3 tools/pack_motion.py ../frames
python3 tests/verify_motion.py ../frames
```

The death sequence combines a 120-frame body animation with an 11-frame impact. The exporter stops symbol 3762 on its blank frame.

### Nitrome intro

Symbol 5283 uses the original 550 × 550 stage transform. The renderer draws the credit at depth 778 separately, extends the gradient, interpolates shadows and glow, and samples the masked shine eight times per interval. Held poses retain their duration.

Use an empty export directory. The existing `ui.bin` supplies the other interface layers.

```sh
mkdir -p ../intro-frames
javac -d ../intro-frames tools/Intro.java
java -Djava.awt.headless=true -cp "../intro-frames:$CLASSPATH" Intro ../Bad-Ice-Cream.swf ../intro-frames > ../intro-frames/track
python3 tools/pack_intro.py ../intro-frames
SDL_PREFIX="$PWD/../sdl-linux" ./build.sh linux
g++ -std=c++20 -O2 -I../sdl-linux/include tests/intro.cpp -L../sdl-linux/lib -lSDL3 -o ../intro-test
(cd Linux && SDL_VIDEO_DRIVER=dummy LD_LIBRARY_PATH="$PWD" ../../intro-test ../../intro-replay)
python3 tests/verify_intro.py ../intro-frames ../intro-replay
```

The following test checks whether SDL consumes samples for both intro cues and the transition using a dummy device. It cannot assess volume or physical audio output.

```sh
g++ -std=c++20 -O2 -I../sdl-linux/include tests/intro_audio.cpp -L../sdl-linux/lib -lSDL3 -o ../intro-audio-test
(cd Linux && SDL_AUDIO_DRIVER=dummy LD_LIBRARY_PATH="$PWD" ../../intro-audio-test)
```
