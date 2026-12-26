# Changelog

## 0.1.0 — Experimental release

The first native C++20 and SDL3 builds for Windows x64 and Linux x86-64 include 40 maps, solo play and local two-player co-op.

- The widescreen camera follows the map at desktop resolution.
- The Nitrome intro uses the original stage layers, masked shine and footer credit. Run `--test-intro` to measure it separately.
- The tutorial’s Continue markers clear the navigation arrow.
- The death impact plays once, including on campfires.
- The chocolate wipe covers the screen before restarting or advancing.
- Shadows now appear under hot tiles, campfires and arrows.
- Pursuit paths and flying enemies’ jump decisions have been revised.

Timing, transparency and enemy routes can still differ from the original. See the [test report](native/tests/REPORT.md) for coverage and limitations.
