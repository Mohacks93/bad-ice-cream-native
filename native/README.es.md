# Bad Ice Cream en C++20

Los ejecutables usan SDL3 3.2.28. El código de simulación se encuentra en
`game.h`, la interfaz en `ui.h`, el sonido en `audio.h` y la presentación,
el bucle principal y las entradas en `main.cpp`. Los niveles están en `data.h`. La introducción usa `intro.h`. Las secuencias
se consultan en `motion_ids.h` y se dibujan mediante `motion.h`.

## Compilación en Linux x86-64

Instala GCC, CMake, las dependencias de desarrollo de SDL para Linux y,
para Windows, el compilador MinGW-w64 x86-64 con
soporte POSIX. Descomprime SDL3 3.2.28 en una carpeta llamada SDL3-3.2.28
junto al directorio native. Desde la carpeta que contiene este documento
ejecuta los comandos siguientes. Puedes omitir el segundo bloque si solo
vas a compilar para Linux.

```sh
cmake -S ../SDL3-3.2.28 -B ../build-sdl-linux -DCMAKE_BUILD_TYPE=Release -DSDL_TEST_LIBRARY=OFF -DCMAKE_INSTALL_PREFIX="$PWD/../sdl-linux"
cmake --build ../build-sdl-linux -j4
cmake --install ../build-sdl-linux
SDL_PREFIX="$PWD/../sdl-linux" ./build.sh linux
```

```sh
cmake -S ../SDL3-3.2.28 -B ../build-sdl-win -DCMAKE_BUILD_TYPE=Release -DSDL_TEST_LIBRARY=OFF -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_C_COMPILER=x86_64-w64-mingw32-gcc -DCMAKE_RC_COMPILER=x86_64-w64-mingw32-windres -DCMAKE_INSTALL_PREFIX="$PWD/../sdl-win"
cmake --build ../build-sdl-win -j4
cmake --install ../build-sdl-win
SDL_PREFIX="$PWD/../sdl-win" ./build.sh win
```

La compilación utiliza los recursos ya convertidos en `assets`. El atlas es
RGBA de 1024 píxeles de ancho. Cada entrada de `ui.bin` tiene identificador,
ancho y alto de 32 bits little-endian seguidos de píxeles RGBA. Incluye
capas de menú obtenidas de capturas del original, ilustraciones y sprites.
El sonido se almacena en PCM WAV. La compilación y el juego son independientes
del archivo original, del reproductor y de las herramientas de extracción.

## Pruebas

La compilación Linux ejecuta `test.cpp`. Comprueba colisiones y tiempos de
hielo, compara repeticiones entre 30 y 500 Hz y prueba los mapas con uno
y dos jugadores. No demuestra equivalencia exacta con las físicas originales.

Con `./Linux/BadIceCream --test` o `Windows/BadIceCream.exe --test`, el programa
genera capturas BMP y test.txt en su directorio. Tras el calentamiento mide
720 presentaciones de SDL. El contador de movimiento compara la coordenada
horizontal del jugador y la vertical del primer enemigo en el espacio de
pantalla. La primera lectura inicializa la referencia. Las pruebas se hicieron
en Xvfb a 1920×1080 con audio simulado y Wine para Windows. No miden el barrido
real del monitor. Los resultados se encuentran en `tests`.

## Secuencias y pruebas de imagen

El banco `motion.bin` tiene 11 páginas de texturas de 2048 píxeles de ancho.
Cada una empieza con dos enteros sin signo de 32 bits con la altura y el
número de tramos. Cada tramo contiene una longitud y un píxel RGBA. Los
índices, el tamaño y el punto de registro de cada región están en
`motion_ids.h`. Las 380 secuencias suman 8318 fotogramas y 3356 imágenes
distintas. El índice de secuencias se incluye en `tests/timelines.txt`.

`tools/Bake.java` y `tools/Probe.java` son herramientas auxiliares de FFDec
para inspeccionar el original suministrado y convertir las capas. Para
regenerar el banco se necesita FFDec en el classpath, una copia del original
y una carpeta de salida. Ejecuta desde native con el directorio de clases
en el classpath y las dependencias de Pillow y NumPy instaladas.

```sh
mkdir -p ../frames
javac -d ../frames tools/Bake.java
java -cp "../frames:$CLASSPATH" -Djava.awt.headless=true Bake ../Bad-Ice-Cream.swf ../frames > ../frames/clips
python3 tools/pack_motion.py ../frames
python3 tests/verify_motion.py ../frames
```

Para reproducir el recorrido visual del port sin abrir una ventana, usa
`SDL_VIDEO_DRIVER=dummy SDL_AUDIO_DRIVER=dummy ./Linux/BadIceCream --gallery`.
Escribe los BMP junto al ejecutable. El programa de pruebas
`tests/frames.cpp` exporta secuencias adicionales. Para ejecutarlo después
de compilar SDL3 bajo Linux, desde native se puede usar lo siguiente.

```sh
g++ -std=c++20 -O2 -I../sdl-linux/include tests/frames.cpp -L../sdl-linux/lib -lSDL3 -o ../frames-test
(cd Linux && SDL_VIDEO_DRIVER=dummy LD_LIBRARY_PATH="$PWD" ../../frames-test ../../replay)
python3 tests/verify_scene.py ../replay
python3 tests/preview.py ../replay ../preview
```

Los scripts de comparación necesitan las capturas del banco de pruebas.
Las rutas de ejemplo de `tests/diff.py` corresponden al equipo de desarrollo.
El informe describe qué se ha verificado y las diferencias pendientes.

La prueba de escenas comprueba los bordes a tres resoluciones, la cobertura de
la transición de chocolate, el desplazamiento del mapa fuera del antiguo
cuadrado y las sombras de las casillas especiales. Las repeticiones de la
hoguera y del fuego parten de posiciones preparadas en los mapas 15 y 8.

La secuencia Die combina un cuerpo de 120 fotogramas y un impacto de 11.
El código de extracción aplica el stop del símbolo 3762 en su fotograma
vacío. El índice y el banco de texturas se deben actualizar juntos.

## Introducción de Nitrome

Los 256 fotogramas del símbolo 5283 están registrados con la matriz de la
escena original de 550 × 550. El crédito de la capa 778 se compone por
separado. La cámara extiende los extremos del degradado. Las sombras
interpolan su posición entre pasos, el resplandor cambia de opacidad y el
brillo se evalúa dentro de su máscara con ocho muestras por intervalo.
Los dibujos en reposo conservan su duración.

En Linux ejecuta `./Linux/BadIceCream --test-intro` y en Windows
`Windows\BadIceCream.exe --test-intro`. La prueba registra en
`intro-test.txt` las presentaciones de SDL de los primeros 8,5 segundos.
El objetivo de la introducción es el mayor entre 165 y la frecuencia
activa del monitor. El de la partida es el mayor entre 144 y esa frecuencia.

Para regenerar las capas se necesita el SWF original y FFDec, con sus
bibliotecas en CLASSPATH. El archivo ui.bin ya incluye las capas del resto
de la interfaz. Ejecuta desde native y usa un directorio de exportación vacío.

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

Para empaquetar el proyecto después de compilar ambos sistemas, ejecuta
`./release.sh`. Necesitas Bash, tar, gzip y zip. Los tres archivos de salida
se guardan en la raíz del proyecto.

Para comprobar que el dispositivo de audio procesa los dos efectos de la
intro y el sonido de la transición, usa esta prueba con el controlador
simulado de SDL. Comprueba el consumo de muestras, sin evaluar el volumen
o la salida física del equipo.

```sh
g++ -std=c++20 -O2 -I../sdl-linux/include tests/intro_audio.cpp -L../sdl-linux/lib -lSDL3 -o ../intro-audio-test
(cd Linux && SDL_AUDIO_DRIVER=dummy LD_LIBRARY_PATH="$PWD" ../../intro-audio-test)
```
