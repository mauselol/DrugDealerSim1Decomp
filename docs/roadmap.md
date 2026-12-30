# Roadmap for optional projects: graphics, multiplayer and controller support

This is an optional side project. Matching the game's functions stays the main goal. Nothing here is finished, and every stage is useful by itself.

## What we know

| Fact | Status |
|---|---|
| The game runs on Direct3D 11 by default. | proven |
| The Direct3D 12 renderer is in the game's exe. It starts with `-dx12` and the main menu works, but loading a save crashed while the engine created a graphics pipeline. | tested once, needs a fix |
| Unreal Engine 4.21 has temporal anti-aliasing upsampling (a compute pass with a smaller input than output), depth, velocity and pixel jitter. | proven |
| Unreal Engine 4.21 has no ray tracing code. | proven |
| Solved functions can be compiled, changed and run inside the running game. | tested |
| Multiplayer | not tested |

## Stages

### Stage 0: groundwork

Goal: know the pass we want to change, and know which renderer we can use.

- [x] Find the engine's temporal anti-aliasing pass in the game's exe.
- [ ] Run the game on Direct3D 12. Started: the main menu works; loading a save crashes and has to be fixed first.
- [ ] Test the engine's own temporal anti-aliasing upsampling at 67% screen percentage.

Needs: the game, a save in the game world, a frame capture tool.

How we know it works: the picture is sharp and stable in motion, the UI stays at full resolution, and a capture shows one upsampling pass going from the smaller render size to the full output size.

Main risks: Direct3D 12 may have more bugs after the first one is fixed; the scene colour format or the saved settings may differ from what the source suggests.

### Stage 1: real DLSS Super Resolution in place of the temporal anti-aliasing pass (Direct3D 12 first)

Goal: the engine's temporal anti-aliasing pass does the same work, but DLSS rebuilds the full-resolution picture from the smaller render.

- [ ] Get colour, depth, velocity, exposure and jitter into the pass.
- [ ] Fill in motion vectors for pixels without velocity, using depth and the camera motion.
- [ ] Create and run the DLSS feature.
- [ ] Reset history on camera cuts and level changes.
- [ ] Set the texture LOD bias.
- [ ] Add quality modes.
- [ ] Compare with the engine's temporal anti-aliasing in still pictures and in motion.

Needs: stage 0, an NVIDIA RTX card, the NVIDIA DLSS SDK (under NVIDIA's licence, see Rules), depth and velocity conversion, a test with known camera and object motion.

How we know it works: a capture shows the DLSS feature running, still pictures are sharper than the engine's temporal anti-aliasing, and moving objects have no ghosting or shimmer that the engine's own pass does not have.

Main risks: wrong motion vector scale or sign causes ghosting; missing velocity on some objects (characters, particles, foliage) causes ghosting; wrong jitter sign causes flicker; the game's scene colour format may need conversion.

### Stage 2: multiplayer (co-op)

Goal: two or more people play in the same world. One player is the host, and the host's game decides what is true.

This stage is separate from the graphics work. The solved functions help most here, because they show how money, time, deals, police and saving work.

- [ ] Find out what the game keeps from Unreal's own networking, and whether it can be used.
- [ ] Connect two copies of the game and send small messages both ways.
- [ ] Show the other player: position, movement and animation.
- [ ] Share the clock and the weather.
- [ ] Share money, items, deals and customers, decided by the host.
- [ ] Share police, raids and story progress.
- [ ] Decide who owns the save, and what happens when someone joins late or loses the connection.

Needs: more solved functions, above all those for items, characters and saving; a way to run our code in the game; two copies of the game for testing.

How we know it works: first, two players see each other walk around. Later, they finish a deal and a full day together, and both see the same money, items and time.

Main risks: the game was made for one player, so much of its logic may expect exactly one; part of the logic may be in Blueprints, which this project does not decompile; differences between the two games can damage a save, so use test saves only.

### Stage 3: real DLSS Frame Generation

Goal: generate extra frames between rendered frames.

- [ ] Ship a stable stage 1 on Direct3D 12.
- [ ] Split the picture into scene colour without the HUD and the HUD itself.
- [ ] Add the camera data, depth and motion vectors the feature needs.
- [ ] Add Reflex.
- [ ] Run the frame generation feature and handle menus, pauses and resolution changes.

Needs: Direct3D 12, an RTX 40-series card or newer, Windows 10 version 2004 or newer with hardware-accelerated GPU scheduling on, Reflex, a picture without the HUD, a separate UI picture, and a stable stage 1.

How we know it works: frame rate and frame pacing improve in a scene with HUD, the HUD does not smear during camera turns, input still feels right, and the feature turns off cleanly in menus and pauses.

Main risks: high complexity in an engine build with no hooks for it; the HUD may not be separable without engine changes; visual artefacts around the UI and fast motion.

Simple alternative: driver-level frame generation needs no game changes. It is not the same as the game's own DLSS Frame Generation, but it is the easy option to try first.

### Stage 4: our own Unreal Engine 4.21 build with the game's code

Goal: a build of the engine that runs the game's own code, so engine-side features become possible. This is the bridge to ray tracing.

- [ ] Match all game functions (the main project's goal).
- [ ] Check that the game's content, data and code layout line up with a 4.21 build.
- [ ] Add engine-side renderer hooks.

Needs: every game function matched, Unreal Engine 4.21 source (each person needs their own access from Epic), and someone who can build the engine.

How we know it works: the game's own code runs inside our engine build and reaches the main menu and the game world.

Main risks: Unreal Engine is not part of the decompilation and its source is not in this repository; engine and game must match closely; a very large amount of work.

### Stage 5: ray tracing

Goal: real ray traced lighting in the game world.

- [ ] Ray traced shadows first.
- [ ] Ray traced ambient occlusion next.
- [ ] Reflections and bounced light only later.

Needs: stage 4, a Direct3D 12 engine with ray tracing support (Unreal Engine 4.21 has none; engine 4.22 added it), acceleration structures built from the game's static and skinned meshes, a ray tracing shader, and a denoiser.

How we know it works: shadows from sun and local lights are soft and accurate, the HUD and gameplay are unaffected, and the picture is stable in motion.

Main risks: Unreal Engine 4.21 has no ray tracing code at all, and the editable source of the game's materials is not in the game, so materials would have to be rebuilt or approximated. This is the hardest stage.

### Also planned: better controller support

Goal: the whole game can be played comfortably with a controller, on the normal public build of the game (21247724), which is the build this project decompiles.

This has no fixed place in the order yet, and it does not need the graphics stages. Steam also has a `controller_beta` branch. It is a different build, so our addresses do not fit it, and players report problems with it.

- [ ] Write down what works and what does not with a controller, on the public build and in the beta.
- [ ] Find where the game handles movement, looking around, menus, the phone and the inventory.
- [ ] Movement and looking around: dead zones, sensitivity and an option to invert the look axis.
- [ ] Move through every menu without a mouse, with a clear mark on the selected item.
- [ ] Show controller buttons instead of keys in hints, and switch when the player changes device.
- [ ] Let the player change the buttons.

Needs: a controller, a way to change the game's menus (much of this may be in Blueprints), and a test list for each screen.

How we know it works: a player can start a new game, finish a deal, use the phone and save without touching mouse or keyboard.

Main risks: menus made for a mouse may need new code for each screen; mixing mouse and controller input can cause double presses.
## Rules

- Everyone needs their own copy of the game.
- No game files, no Unreal Engine source and no NVIDIA SDK files go in the repository.
- Unreal Engine source needs the person's own access from Epic Games.
- The NVIDIA DLSS SDK is under NVIDIA's licence; do not redistribute it and read the licence first.
- This is for single-player and private co-op use only.

## How to help

- Run the game with `-dx12` and report whether a save loads, and the exact error if it crashes.
- Test the engine's own temporal anti-aliasing upsampling with `r.TemporalAA.Upsampling 1` and `r.ScreenPercentage 67`, and share a capture.
- Help match game functions, or try stage 1 on your own copy and report ghosting or flicker with a still picture and a short clip.
