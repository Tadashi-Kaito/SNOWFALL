# AML integration notes — Damz

This document records verified SDK integration points for the next adapter stage. It deliberately does not claim that the game renderer is already integrated.

## Verified against AndroidModLoader/aml-psdk

- `Events::renderEffectsEvent` is declared in `aml-psdk/game_sa/Events.h` as the RenderWare world-effects event (`_Z13RenderEffectsv`).
- `CPlaceable` exposes `GetPosition()`, `GetRight()`, `GetForward()` and `GetUp()` in `aml-psdk/game_sa/entity/Placeable.h`.
- `CPlayerPed::GetInterior()` is used by the official PSDK example `examples/game_sa/screenplayercoors/main.cpp`.
- `RtPNGImageRead()` is declared in `aml-psdk/renderware/RwImage.h`.
- `RwRasterCreate()` and `RwTextureCreate()` are declared in `RwRaster.h` and `RwTexture.h`.

## Integration sequence

1. Build the plugin against the exact AML SDK/template dependency set (including AML's `mod/amlmod.h`, `mod/logger.h` and `mod/config.h` headers).
2. Subscribe the adapter to `Events::renderEffectsEvent`; keep simulation updates and drawing on the game/render thread.
3. Sample camera position and orthonormal basis through the verified `CPlaceable` accessors. Normalize/validate the basis before passing it to the portable simulation.
4. Query the player interior and suspend particle update/draw indoors.
5. Load the RGBA PNG once after RenderWare initialization; release the texture before RenderWare shutdown.
6. Draw a batched, camera-facing particle set with alpha blending and depth testing while preserving/restoring all modified RenderWare states.
7. Test separately on GTA SA Android 2.00 ARMv7 and 2.10 ARM64.

## Not yet verified / intentionally not implemented

- A complete Im3D billboard path with correct RenderWare state restoration.
- Asset path resolution from `DamzMods/Snowfall/Textures`.
- AML configuration API and menu/touch GUI wiring.
- In-game behavior, FPS and crash testing on both target game versions.

No raw game offsets or hand-written ABI declarations are used here. Do not mark the plugin release-ready until all items above are implemented and both architecture builds and in-game tests pass.