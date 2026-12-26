# Test report

[Build and test instructions](../README.md) · [Español](INFORME.md)

The native C++20 and SDL3 builds use converted graphics, audio and level data. The reference SWF used for extraction and comparison had SHA-256 `0d2feac7aebfc5631e6c7f6e1ee1f91a3b9a31f4d8f5cc60cbd274b62aa3fa18`.

## What was compared

A 1920 × 1080 scripted run selected Play, one player, vanilla, level 1 and Continue. It held left for 0.84 seconds, pressed Space twice, moved right for 1.3 seconds and up for 0.86 seconds. The review compared ice creation, the first enemy encounter and timer readings. Inputs used wall time, so individual simulation steps could differ.

All 40 maps were compared at 978 × 550. Temporary copies of the reference game loaded each map through the level 1 XML slot. This retains the level 1 label and tutorial, which can affect animation phase. The native gallery loads each level directly. Full playthroughs are still pending.

In [comparison data](comparacion.txt), map rows cover the central 550 × 550 area. UI rows use the regions in [diff.py](diff.py). The two percentages count pixels with any RGB difference and pixels with a channel difference above 20/255. Labels and moving objects are included.

The measured static regions matched exactly for the main menu, player count, solo and co-op flavors, level selection, scores, credits and pause. Some layers come from reference captures, so these checks primarily verify composition. Reference ActionScript errors affected some results text and website checks. Those screens use extracted symbols. The offline notice is retained and scores stay local.

## Simulation and animation

- Physics advances 30 times per second. Tiles are 36 units wide. The player moves six units per step after two turning steps.
- The ice ray starts on step 7 and the first block appears on step 10. Normal and quick breaks last 29 and 12 steps. Melting lasts 46. Breaker attacks connect on steps 45, 13 and 91.
- Tests exercise 11 enemy types, fruit, ice, campfires, teleportation and all 40 maps in both modes. Level 24 permits cherries to respawn beyond the wall.
- The same replay produced identical simulation traces at 30, 60, 120, 144, 165, 180, 240, 360 and 500 Hz. Logic tests also ran under AddressSanitizer and UndefinedBehaviorSanitizer.
- Menu tests cover clicks, help navigation, two-player flavor selection, locked levels, pause, restart and advance.

## Regression checks

The packed animation bank matched all 8,318 exported RGBA frames and registration points, including 360 death frames. This validates asset conversion. FFDec does not execute every Flash script during export.

- Enemy contact, stepping onto a campfire and a campfire relighting under the player each triggered death once in solo and co-op. The impact stops on frame 11 and the body on frame 120.
- Tutorial markers use symbol 430 offsets of −104 and +76. Adjacent ice left the same pixels on four arrow directions, hot tiles and the campfire base.
- Both sides of the camera moved beyond the old square viewport. The top row and full chocolate coverage were checked at 1920 × 1080, 3072 × 1920 and 3440 × 1440. The board changes at step 25 of the 48-step wipe.
- Pursuit uses the last reached player cell. Flying enemies check jumps first. Pose timing follows simulation updates.

## Performance

Measurements used Xvfb at 1920 × 1080 and simulated audio. Windows ran under Wine. Gameplay measurements predate the intro revision.

| Test | Linux OpenGL | Windows Direct3D under Wine |
| --- | ---: | ---: |
| Gameplay, 720 presentations | 142.456 FPS | 137.906 FPS |
| Simulation steps during gameplay benchmark | 152 | 156 |
| Intro, about 8.5 seconds | 162.847 FPS | 162.169 FPS |

The movement counter detected changes on all 719 comparisons after the baseline. The intro produced 1,385 and 1,379 presentations respectively, including held poses. These measurements do not establish physical display refresh or native Windows performance.

Of 256 intro frames compared with the FFDec stage export, 219 matched exactly. The largest RGB channel difference was 3/255. Tests verified eight distinct samples during one shine interval and centered credits at all three output sizes.

## Known differences

Arrow timing on levels 21 and 31, ice transparency, enemy routes and moving fruit can differ. The C++ and Flash random generators differ. Widescreen rendering preserves the original walls and extends snow outside them. Exact equivalence throughout a playthrough remains unverified.
