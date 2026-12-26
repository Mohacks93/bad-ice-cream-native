#!/usr/bin/env bash
# Build on x86_64 Linux. SDL3 prefixes must contain include, lib and license.
set -euo pipefail
cd "$(dirname "$0")"
target=${1:-linux}
case $target in
 linux) out=Linux; bin=BadIceCream; compiler=${CXX:-g++}; flags=('-Wl,-rpath,$ORIGIN' -s); lib=lib/libSDL3.so.0; link=-lSDL3;;
 win) out=Windows; bin=BadIceCream.exe; compiler=${MINGW_CXX:-x86_64-w64-mingw32-g++}; flags=(-static -mwindows -s); lib=bin/SDL3.dll; link=-l:libSDL3.dll.a;;
 *) exit 2;;
esac
: "${SDL_PREFIX:?Set SDL_PREFIX to your SDL3 installation for this target}"
mkdir -p "$out" ../.build
args=(-std=c++20 -O3 -Wall -Wextra -I"$SDL_PREFIX/include")
"$compiler" "${args[@]}" main.cpp -L"$SDL_PREFIX/lib" "${flags[@]}" "$link" -o "$out/$bin"
cp "$SDL_PREFIX/$lib" "$out/"
cp "$SDL_PREFIX/share/licenses/SDL3/LICENSE.txt" "$out/SDL3-LICENSE.txt"
cp -r assets/. "$out/"
cp README.txt LEEME.txt "$out/"
if [[ $target == linux ]]; then
 "$compiler" "${args[@]}" test.cpp -o ../.build/test-native
 ../.build/test-native
fi
