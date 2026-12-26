# Bad Ice Cream Native

[English](README.md) · **Español**

Port no oficial de Bad Ice Cream para **Linux y Windows x86-64**, escrito en C++20 con SDL3. Incluye los 40 mapas, los modos de uno y dos jugadores locales y los menús del original. Los gráficos y el audio están convertidos a formatos nativos. El juego funciona sin Flash, Ruffle ni un archivo SWF.

![Partida panorámica en el nivel 36](docs/Panoramica.png)

## Jugar

Descarga el paquete de tu sistema en **Releases**. Extrae la carpeta completa antes de abrir el juego. El ZIP que GitHub genera desde el botón Code contiene el proyecto para compilar.

| Sistema | Paquete | Inicio |
| --- | --- | --- |
| Linux x86-64 | `Bad-Ice-Cream-Nativo-Linux-x86_64.tar.gz` | Ejecuta `./BadIceCream` desde la carpeta extraída. |
| Windows x64 | `Bad-Ice-Cream-Nativo-Windows-x64.zip` | Abre `BadIceCream.exe`. |

En Linux también puedes usar la terminal desde la carpeta de descarga.

```sh
tar -xzf Bad-Ice-Cream-Nativo-Linux-x86_64.tar.gz
cd Bad-Ice-Cream-Nativo-Linux
./BadIceCream
```

El binario Linux requiere glibc 2.38 o posterior y una versión compatible de libstdc++. Si la distribución es anterior, consulta la [guía de compilación](native/README.es.md).

## Controles

| Acción | Jugador 1 | Jugador 2 |
| --- | --- | --- |
| Moverse | Flechas | W, A, S, D |
| Crear o romper hielo | Espacio o Intro | F |

| Tecla | Función |
| --- | --- |
| Intro | Saltar la presentación o confirmar |
| Esc | Volver o pausar |
| P | Pausar y reanudar |
| R | Reiniciar el nivel |
| M | Activar o silenciar la música |
| F3 | Mostrar los FPS |
| F11 | Alternar ventana y pantalla completa |

Los menús también admiten ratón. En solitario se puede usar WASD y F. El progreso se guarda en `scores.txt` dentro de la carpeta de preferencias de SDL. En Linux suele estar en `~/.local/share/BIC/Native/` y en Windows en `%APPDATA%\BIC\Native\`.

## Pantalla y rendimiento

El juego usa la resolución del escritorio. La cámara aprovecha el ancho disponible y mantiene la proporción del dibujo. En los mapas pequeños se ven los muros originales y la nieve exterior. Las colisiones se mantienen dentro del mapa.

La simulación avanza 30 pasos por segundo. El motor calcula posiciones intermedias de la cámara y los personajes para cada presentación. La intro apunta a 165 FPS y la partida a 144 FPS. Si la pantalla tiene una frecuencia superior, el objetivo sube hasta esa frecuencia. El rendimiento efectivo depende del equipo. Las poses originales tienen tiempos de espera y pueden aparecer en varias presentaciones consecutivas.

Para registrar el rendimiento, abre `Medir-FPS.sh` o `Medir-FPS.cmd`. Se crea `rendimiento.csv` junto al programa. La opción `--test-intro` mide la intro por separado. La opción `--test` mide 720 presentaciones de partida.

![Introducción de Nitrome](docs/Intro.png)

## Desarrollo y comprobaciones

- [Compilación en Linux, compilación cruzada para Windows y pruebas](native/README.es.md)
- [Informe de comprobaciones y diferencias conocidas](native/tests/INFORME.md)
- [Historial de cambios](CHANGELOG.es.md)
- [Créditos y licencia de SDL3](CREDITOS.md)

El estado actual es experimental. Quedan diferencias de sincronización, transparencias y recorridos de enemigos y frutas respecto al original. El marcador en línea está desactivado. Falta completar los 40 niveles de principio a fin en ambos modos.

## Solución de problemas

**El juego no abre o faltan recursos.** Vuelve a extraer el paquete completo en una carpeta nueva. El ejecutable necesita la biblioteca de SDL3, `ui.bin`, `motion.bin`, `atlas.rgba` y la carpeta `audio` de la misma versión.

**No se crea el registro de rendimiento.** Comprueba que tienes permiso de escritura en la carpeta del juego.

**Quiero informar de un fallo.** Indica la versión, el sistema operativo, la resolución y frecuencia de la pantalla, el nivel, el número de jugadores y los pasos para reproducirlo. Para problemas de animación, adjunta una captura o grabación y los datos de F3.
