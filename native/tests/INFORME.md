# Comprobación del port nativo

El juego usa C++20 y SDL3. Tanto el ELF de Linux como el PE de Windows leen
imágenes, muestras PCM y tablas de datos. El SWF suministrado se utilizó
para extraer los recursos, consultar el código de ActionScript y obtener
referencias visuales. La ejecución del port es independiente del reproductor.
El SHA-256 del archivo de partida es
`0d2feac7aebfc5631e6c7f6e1ee1f91a3b9a31f4d8f5cc60cbd274b62aa3fa18`.

## Alcance de las comparaciones

Se ejecutó el SWF con el reproductor de referencia del proyecto y se repitió
el recorrido con el port en una pantalla virtual de 1920 × 1080. El guion
hizo clic en la portada, Play, un jugador, vainilla, nivel 1 y Continuar.
Después mantuvo izquierda 0,84 s, pulsó espacio dos veces, avanzó a la
derecha 1,3 s y hacia arriba 0,86 s. Las posiciones y el tiempo del reloj
en la creación del hielo y el cruce con el primer enemigo se contrastaron
visualmente. Los eventos se programaron por tiempo real, sin sincronizar
el paso exacto de las dos máquinas.

Para comparar los mapas se intercambió el XML del nivel 1 con el del mapa
a comprobar en copias temporales del SWF. No se modificó el archivo aportado.
El SWF de referencia en esas capturas identifica el escenario como nivel 1,
incluido el tutorial de inicio. Esto puede alterar la fase de una animación.
El port carga el nivel directamente en la prueba de galería. El renderizado
de los 40 mapas se comparó a 978 × 550. No se completaron los 40 niveles
jugando de principio a fin.

En `comparacion.txt`, cada fila de mapa corresponde al área jugable de
550 × 550. Las filas con prefijo `ui` corresponden a los rectángulos
indicados en `diff.py`. Las columnas numéricas tras el identificador dan
el porcentaje de píxeles con alguna diferencia RGB y el porcentaje con
alguna diferencia mayor de 20 sobre 255. No se ha eliminado el texto
del número de nivel ni se han excluido los elementos móviles del tablero.

Las zonas medidas del menú principal, selección de jugadores, sabores
individual y cooperativo, niveles, puntuaciones, créditos y pausa coinciden
píxel a píxel en las muestras estáticas. Parte de las capas de fondo y los
rótulos proceden de capturas del mismo original. La comprobación sirve
para detectar problemas de montaje. No acredita la igualdad de las
transiciones ni de todas las interacciones. Los paneles de ayuda usan
las secuencias animadas 4833 y las selecciones de sabor usan la 682.

El reproductor de referencia produjo errores de ActionScript al crear
algunos textos de victoria y derrota y al consultar el sitio de origen.
Para esas pantallas se usaron las capas y los textos de los símbolos
extraídos. El port reproduce el aviso del modo sin conexión. No envía
puntuaciones. El comparador distingue las vistas del port sin pareja
fiable de las capturas enfrentadas.

## Simulación y animación

- La simulación se actualiza a 30 pasos por segundo. Una casilla mide 36
  unidades y el jugador avanza 6 por paso tras los dos pasos de giro.
  El renderizador calcula la posición intermedia de actores y cámara
  en cada presentación. Las poses originales se mantienen durante el
  número de pasos del dibujo correspondiente.
- El disparo crea el rayo en el paso 7 y el primer bloque en el 10.
  Las roturas normal y rápida duran 29 y 12 pasos. La fusión dura 46.
  Los golpes de los tres enemigos que rompen hielo llegan en los pasos
  45, 13 y 91 de sus secuencias respectivas.
- Las pruebas cubren los 11 tipos de enemigo, ocupación de casillas,
  frutas, hogueras, rayos de hielo, teletransporte y los 40 mapas con
  uno y dos jugadores. En el mapa 24 las cerezas pueden reaparecer fuera
  del muro, como permite el método de selección del original.
- La repetición de control produce la misma traza de simulación a 30,
  60, 120, 144, 165, 180, 240, 360 y 500 Hz. Se comprobaron también
  los casos de lógica con AddressSanitizer y UndefinedBehaviorSanitizer.
  Estas pruebas detectan regresiones internas. No comparan todas las
  decisiones del original paso a paso.
- La prueba de `menus.cpp` simula clics, navegación de ayuda, elección
  de dos sabores, bloqueo de niveles, pausa, avance y reinicio.

## Comprobaciones de los seis fallos comunicados

- El SWF aplica un stop en el fotograma 11 de big_smackcopy_280. El exportador
  elimina la capa del impacto desde ese fotograma vacío. El cuerpo termina
  en el fotograma 120. Se compararon los 8318 fotogramas RGBA y sus puntos
  de registro, incluidos 360 de muerte, con la exportación de Bake del SWF.
  Esta prueba valida la conversión y el empaquetado. Las capas se exportan
  sin ejecutar todos los scripts de Flash. No es una comparación completa de
  partidas sincronizadas.
- Se probaron la colisión con un enemigo, pisar una hoguera y que se vuelva
  a encender bajo el jugador, en solitario y cooperativo. La muerte queda
  registrada una sola vez. La repetición de la hoguera comienza junto al
  fuego del nivel 15.
- En la ayuda se verificaron los desplazamientos de los iconos de Continue
  del símbolo 430, a −104 y +76 unidades de su centro.
- Se compararon los píxeles de los cuatro tipos de flecha, el fuego y la
  base de la hoguera con hielo en la casilla anterior y sin él. Los píxeles
  de la casilla especial coinciden en los seis casos.
- Se comprobó el desplazamiento del mapa a ambos lados de la antigua
  ventana cuadrada. A 1920 × 1080, 3072 × 1920 y 3440 × 1440 se verificó
  que la primera fila contiene el mapa y que la transición cubre el 100 %
  de los píxeles en el momento del relevo. Reiniciar y avanzar conservan el
  tablero anterior hasta el paso 25 de la transición de 48 pasos.
- La búsqueda de rutas utiliza la posición alcanzada por el jugador durante
  un paso. Los enemigos voladores comprueban primero los saltos. El inicio
  de cada pose se registra durante la simulación.

## Introducción de Nitrome

La prueba `--test-intro` a 1920 × 1080 en Xvfb midió 1385 presentaciones
en 8,505 s en Linux (162,847 FPS) y 1379 en 8,503 s en Windows bajo Wine
(162,169 FPS). El objetivo era 165 FPS. El recuento incluye las pausas de
la animación. No representa 165 dibujos diferentes cada segundo. Los
sonidos se activaron con un dispositivo de audio simulado.

Se comparó el área central de los 256 fotogramas de la intro reproducida
por SDL con la composición del escenario exportado por FFDec. Coincidieron
219 exactamente. El mayor error fue de 3 sobre 255 por canal RGB. Se
comprobaron ocho presentaciones distintas en un intervalo del brillo y el
centrado del crédito a 1920 × 1080, 3072 × 1920 y 3440 × 1440.

## Rendimiento observado en partida antes de la revisión de la intro

| Ejecutable | Entorno gráfico | FPS medios | Presentaciones | Pasos |
| --- | --- | ---: | ---: | ---: |
| Linux x86-64 | OpenGL en Xvfb | 142,456 | 720 | 152 |
| Windows x64 | Direct3D en Wine y Xvfb | 137,906 | 720 | 156 |

En los dos registros el contador de posiciones marcó 720. La primera
lectura establece la referencia. Las 719 siguientes detectaron cambios
de posición del jugador o del enemigo. No es una comparación de todos
los píxeles de los 720 fotogramas. El audio de la prueba estaba simulado.
No se midió el barrido de un monitor físico ni se probó Windows directamente.

## Diferencias pendientes

Se observan diferencias en el tiempo de algunos ciclos, especialmente las
flechas de los mapas 21 y 31, en la transparencia del hielo y en las rutas
de enemigos y frutas móviles. El generador aleatorio de C++ difiere del
de Flash. La cámara dibuja el mapa a todo el ancho, incluidos los objetos
y enemigos que antes se recortaban. Se mantienen los muros y los límites
originales de movimiento. Fuera de los muros se prolonga la nieve en
coordenadas del mundo. No se ha demostrado una
equivalencia 1:1 de toda la partida.
