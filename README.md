# SNOWFALL — Damz

Realistic camera-relative 3D snowfall plugin for GTA San Andreas Android AML.

**Author:** Damz

## Targets
- GTA SA Android 2.00 — ARMv7 (32-bit)
- GTA SA Android 2.10 — ARM64 (64-bit)

## Status
Early development. The portable particle simulation is separate from game-specific hooks. Camera, interior, texture-loading and rendering adapters must be verified for each game build before use.

## Simulation
World-space particle pool in a camera-centered 3D volume. Each update integrates snowfall and wind in world space; the apparent velocity is naturally world velocity minus camera velocity. Particles wrap around the volume. A large camera displacement resets the pool. Delta time is clamped for stability.

## Assets
Transparent RGBA snowflake PNG: `DamzMods/Snowfall/Textures/snowflake.png`.
The game adapter must load it through a verified AML/game texture API. The exact loader is build-specific and is not guessed.

## Config
See `DamzMods/Snowfall/snowfall.ini`.

## Build status
Portable core and host regression test are being established first. AML entrypoint and per-version game adapters remain pending verified SDK/symbol integration.
