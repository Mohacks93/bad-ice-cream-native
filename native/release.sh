#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
for platform in Linux Windows; do cp README.txt LEEME.txt "$platform/"; done
tar czf ../Bad-Ice-Cream-Nativo-Linux-x86_64.tar.gz --transform='s,^Linux,Bad-Ice-Cream-Nativo-Linux,' Linux/{BadIceCream,libSDL3.so.0,SDL3-LICENSE.txt,README.txt,LEEME.txt,Medir-FPS.sh,atlas.rgba,ui.bin,motion.bin,audio}
(cd Windows && zip -q -6 -FS -r ../../Bad-Ice-Cream-Nativo-Windows-x64.zip BadIceCream.exe SDL3.dll SDL3-LICENSE.txt README.txt LEEME.txt Medir-FPS.cmd atlas.rgba ui.bin motion.bin audio)
(cd .. && tar czf Bad-Ice-Cream-Nativo-CPP.tar.gz native/{*.h,*.cpp,*.py,tools,build.sh,release.sh,README.md,README.es.md,README.txt,LEEME.txt,assets,tests,Linux/Medir-FPS.sh,Windows/Medir-FPS.cmd})
