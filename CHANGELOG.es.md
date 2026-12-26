# Historial de cambios

## 0.1.0 — Versión de prueba

Primera entrega del port nativo en C++20 y SDL3 para Linux y Windows x86-64.

- Cámara panorámica adaptada a la resolución de escritorio. Los laterales muestran el escenario con el mismo desplazamiento que el centro.
- Introducción de Nitrome recompuesta desde las capas del escenario original, con crédito inferior y brillo enmascarado. Medición independiente con `--test-intro`.
- Ajuste del botón Continue en la ayuda. Los indicadores laterales ya no se superponen con la flecha.
- El impacto de la animación de muerte se reproduce una vez, también en las hogueras.
- Transición de chocolate al reiniciar y avanzar. El cambio de mapa ocurre con la pantalla cubierta.
- Corrección de las sombras sobre baldosas de fuego, hogueras y flechas.
- Revisión de las rutas de persecución y los saltos de enemigos voladores.
- Pruebas de simulación, menús y composición de fotogramas.

Consulta el [informe](native/tests/INFORME.md) para conocer el alcance de las pruebas.
