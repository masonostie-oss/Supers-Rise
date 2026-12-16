# Protocol Zero: Project Guide

Status as of **December 15, 2026**. This documents everything built so far, the decisions made along the way, what is broken or thin, and what comes next. The original design doc is `design/Protocol_Zero_-_Master_Blueprint.md`.

> **Most important caveat:** all testing so far was automated and headless (logic fuzzing with AddressSanitizer, mission walkthroughs with a bot, and still-frame renders). **No human has played these builds yet.** Game feel, balance, controller handling, the real Windows window and the GPU renderer on a real graphics card are all unverified.

---

## 1. What this is

*Protocol Zero* (working title, see section 12) is a third-person superhero action game: four heroes strike at once against ARCHON, a defense AI that has already won, and its leashed commander RUIN. It is built from scratch in C++20 with SDL3, with **no external art assets**: every character, building, sound and effect is generated in code. The inspiration is the feel of classic licensed superhero action games, using original characters and a painted cel-shaded look.

## 2. Quick start

1. Run `builds/ProtocolZero_Stage15.exe`. It is unsigned, so Windows SmartScreen may need "More info → Run anyway".
2. Title screen: **Enter / Start** opens the Bunker Hub. **2–5** (or Y, X, RB, D-pad down) start the wave arena as Bastion, Vector, Solari or Crag.
3. In the hub, walk to a station and press **E** (LB on controller). Stand on the launch pad for one second to start the selected mission.

Files the game creates next to the .exe: `tuning.ini` (feel values, hot-reloaded each second), `mission1.txt` to `mission4.txt` (editable levels, press R in game to reload), `save.txt` (progress). Create an empty `software.txt` to force the old CPU renderer. If you change a mission's built-in text in the source, **delete the old mission file** or the game keeps loading it.

### Controls

| | Keyboard and mouse | Controller |
| :--- | :--- | :--- |
| Move / look | WASD / mouse | Sticks |
| Jump | Space | A |
| Dodge | Shift | B |
| Counter / deflect (time it on the white "!") | F | Y |
| Pause | Esc | Start |
| Restart at checkpoint | R | Back |
| Pause menu | Enter resume, **B** bunker, **M** title, **Q** quit | |

| Hero | Actions |
| :--- | :--- |
| **Bastion** | Left click strike combo; right click throw / recall the ricocheting disc |
| **Vector** | Hold Space to hover (fuel); Shift in the air for jet flight; left click fire plasma with soft lock-on; 1/2/3 power (Weapons / Shields / Thrusters; D-pad left/up/right) |
| **Solari** | Left click greatsword (3rd hit breaks shields); right click throw the blade (it sticks in walls), again to recall it; E slam (costs 50 heat) |
| **Crag** | Hold Space then release for a charged super jump; push into walls in the air to wall-run; left click punch; right click grab / throw a car or rock; E ground pound (in the air) |

## 3. What has been built (by build number)

The exe names ("Stage N") count builds. The blueprint's roadmap numbers differ (e.g. build 8 = roadmap 7b/7c), so use this table to map them.

| Build | Contents |
| :--- | :--- |
| `ProtocolZero.exe` | Stage 0 "feel toy": Bastion, one grey room, disc throw, dodge, vault |
| 1 | Combat: striker, shield frame, drone; strike, counter, waves, hit-stop |
| 2 | Look and feel: skyline, shadows, disc trail, rumble, pause/title screen |
| 3 | Mission 1 as hard-coded steps, radio text, checkpoints |
| 4 | Vector: hover, jet, soft-lock plasma, power diversion |
| 5 | Solari: greatsword, heat, thrown blade, slam, colossus enemy |
| 6 | Crag: charged jump, wall-run, throwing, ground pound, destructible blocks |
| 7 | Bug pass, **code split into modules**, automated test harness |
| 8 | **Missions as text files**; any hero in Mission 1; closed gates stop fliers |
| 9 | **GPU renderer** (SDL_GPU / Vulkan) with automatic CPU fallback |
| 10 | Cel shading, outlines, warm palette, costumes, Mission 2 |
| 11 | **Procedural rounded characters** on a skeleton with real poses |
| 12 | Animation blending, Mission 3 (blackout front chase) |
| 13 | Configurable playfield size; Mission 3 becomes a long street |
| 14 | **Bunker Hub**, saves, outfits, other heroes as NPCs |
| 15 | **Ruin** (habit-reading enemy), Mission 4 |

## 4. Systems in detail

**Enemies** (numeric kind in code)
| Kind | Notes |
| :--- | :--- |
| 0 Drone | Hovers, strafes, fires aimed shots; ignores ground obstacles but is blocked by walls |
| 1 Shield frame | Front blocks hits unless stunned, hit from behind, or hit by a bounced/chained disc or 3rd sword/punch combo |
| 2 Striker | Melee, telegraphs with "!" (yellow, then white = counter now) |
| 3 Relay | Static target (mission objective) |
| 4 Colossus | 14 HP, ground slam (jump / dodge / counter), staggered by counter or slam; striking it while stunned is a grapple finisher |
| 5 Ruin | 20 HP human boss. Tracks your recent habits (melee, ranged, aerial, evasion) and counters the dominant one: **melee** → riposte, **ranged** → reflects shots, **aerial** → 3-shot anti-air volley, **evasion** → blink strike. Colour of his suit and a HUD line show what he has learned. Habits decay, so varying play beats him |

At most 1 enemy (2 from wave 3) is in a wind-up at once (attack tokens).

**Missions** are text files with the format below (`src/game/mission.h` holds the built-in copies and the parser; lines the parser doesn't understand are counted and shown on the HUD).

```
arena hx hz              half-size of the playfield (default 20 20)
box x0 y0 z0 x1 y1 z1 [hexcolor]
gate N x0 y0 z0 x1 y1 z1   solid until step N; also stops fliers/jumpers
step                      starts a step; then any of:
  goal <text>   radio <text>   start x z   (checkpoint position)
  spawn <drone|shield|striker|relay|colossus|ruin> x z [y]
  reach x y z | clear | relays | hold x y z (stay 15 s) | chase <speed>
end                       final step (mission complete)
```
`chase S` sends a blackout front that hurts anyone behind it (S>0 moves toward -z; S<0 reverses).

| # | Name | Summary |
| :--- | :--- | :--- |
| 1 | The Silent Coup | Vault into the yard, beat guards, destroy 3 relays, survive an ambush, extract |
| 2 | Stolen Fire | Break a foundry guard, destroy cooling cores, fight a colossus, hold the core 15 s |
| 3 | Blackout | 48×180 m street; outrun the front in three legs |
| 4 | Flooded Line | Narrow tunnel, maintenance crew, then **Ruin** |

**Hub and saves:** mission console, hero locker, outfit rack (two alternate palettes per hero, unlocked by clearing missions, capped at 2), launch pad, and the three other heroes as talkable NPCs. `save.txt` stores cleared missions, best times, outfits, last hero and mission.

**Rendering:** two paths share one scene-building pass. The CPU path is a z-buffered software rasterizer into a 960×540 texture. The GPU path emits clip-space triangles into SDL_GPU (Vulkan/SPIR-V, 4× MSAA, depth, distance fog). HUD is drawn by SDL's software renderer onto a surface and converted into coloured quads for the GPU path. Look: two-band cel lighting with cool shadows, ink outlines on characters, painted sky, warm palette.

**Characters:** `character.h` builds lofted capsules and ellipsoids on a posed skeleton (hips, spine, shoulders, elbows, knees, head), with faces, hair, cloth strips and per-hero costume pieces. Poses are computed from game state (run cycle, air, landing squash, 3-hit combos, parry, dodge roll, flight, charge, carry, enemy wind-ups). Only action offsets are smoothed, so run cycles keep their swing.

**Audio:** sound effects are synthesized in code (one sound plays at a time). No music or voice.

## 5. Code map (`src/`, about 1,200 dense lines)

| File | Role |
| :--- | :--- |
| `main.cpp` | Window, input, main loop, HUD, GPU/CPU setup |
| `engine/math.h`, `tuning.h` | Vector math; `tuning.ini` loader |
| `engine/render.h`, `gpu.h`, `shaders.h` | Software rasterizer, cel shading, outlines, SDL_GPU backend, compiled shaders (source in `shaders/`) |
| `game/state.h` | World, enemy/shot/spark types, audio synth, player/disc/camera state |
| `game/combat.h` | `hurt()`, `damage()`, Ruin's habit tracking |
| `game/enemies.h` | Combat update, enemy AI, waves |
| `game/movement.h` | Player step, flight, jump/dodge/disc |
| `game/vector.h`, `crag.h` | Hero-specific logic |
| `game/mission.h` | Mission parser, built-in missions, steps, checkpoints |
| `game/hub.h` | Hub stations, save/load |
| `game/character.h`, `art.h`, `camera.h` | Character meshes and poses, scenery, camera and frame render |
| `tests/` | Headless test programs (see below) |

The files are **headers included into one translation unit**, so this is organized but not yet a modular engine. Build with `build.sh` (needs mingw-w64 and SDL3 3.2.x built for it; `-Isrc`). To regenerate shaders: `glslangValidator -V --vn kVert shaders/s.vert` (same for frag) into `src/engine/shaders.h`.

**Tests:** `tests/*.cpp` include a copy of `main.cpp` with `main` renamed (`sed 's/^int main(int,char\*\*)/int game_main()/'`), build on Linux with `-fsanitize=address,undefined` and SDL3, and: fuzz all heroes in the arena, walk each mission with a bot, check closed gates stop fliers, check relays can be destroyed by each hero, test hub stations and saves, test Ruin's adaptation, and render still frames (CPU, and the GPU path off-screen with software Vulkan). They find crashes and logic bugs, **not** feel.

## 6. Decisions and plan changes so far

- **Black-box only.** The original plan to decompile the Sega games was dropped; mechanics are learned from timing recorded gameplay. No ripped assets.
- **Standalone prototype** on SDL3 instead of merging into Ostie Engine, because that engine's code wasn't available here. Merge is still open (section 11).
- **Software renderer first, GPU later,** with automatic fallback, so the game always starts.
- **Procedural art** instead of waiting for models. Design stays easy to replace later.
- **Ruin debuts in Mission 4** (the blueprint had him in M5).
- **Siege walker replaced** by the colossus and striker (a melee enemy was needed for counters).
- Missions moved to data files, hero choice for any mission, and closed gates enforced by clamping position so flight and super jumps can't skip them.

## 7. Known bugs and unverified areas

- Nothing played by a human; controller input, window behaviour and the GPU path on real hardware are untested. HUD labels in the hub were never seen on screen.
- Camera gets steep when something is behind you; no lock-on camera.
- Enemies slide along blocks but have **no pathfinding**; large obstacles can trap melee units. The colossus's collision is smaller than its body.
- Only one synthesized sound can play at a time (a new one cuts the old one).
- Habit tracking in Ruin uses global state and a `hitType` flag set before `hurt()`; fragile if new damage sources are added.
- Old `save.txt` (version pz1) is migrated; any file edit outside the game may break loading.
- The exe is unsigned; SmartScreen warns.
- Balance is entirely untuned: wave strength, HP, damage, counter window (default 0.3 s), chase speeds, Ruin's habit weights and thresholds, colossus HP, fuel drain, heat gain.
- Several `hero == N` special cases are scattered through the code.

## 8. What needs fleshing out (prioritized)

1. **Playtest and balance pass** on real hardware (most valuable next step).
2. **Menus and settings:** pause menu with resume/restart/quit, volume, fullscreen, key/button remapping, adjustable timing windows, camera shake and FOV sliders, subtitles (the blueprint promised these).
3. **Audio:** music, layered sound effects, voice or at least distinct radio sound.
4. **Missing enemy types** from the blueprint: interceptor (air), jammer (disables lock-on), parry frame.
5. **Content:** 8 of 12 missions remain (M5 carrier, M6 refinery, M7 radar array, M8–M12); ARCHON itself, the finale, and the exclusive hero routes (48 planned; minimum 2 per mission).
6. **Progression:** skill trees, outfit perks, New Game+ ("Archon Protocol"), achievements, a real hub (currently bare).
7. **Story delivery:** cutscenes or comic panels beyond one-line radio text; squad "tag-in" for the finale.
8. **Level design:** every mission is a flat rectangle with boxes; need interiors, verticality, variation, real landmarks, and a minimap.
9. **Art:** real models and animation (see roadmap), textures, real shadows, particles, UI font and layout, props beyond boxes (drones, cars, relays are still boxes).
10. **Tech debt:** replace global state with proper structures, make heroes and enemies data-driven, move to separate compilation units, add a regression test run in CI.

## 9. Roadmap

| Next | Work |
| :--- | :--- |
| A. Stabilize | Playtest, fix bugs from section 7, tune balance, settings and pause menu, sound upgrades |
| B. Act 2 | Missions 5–7 (carrier, refinery, radar array), Ruin's rematch with a new adaptation, remaining enemy types, minimap |
| C. Tech decision | Choose: stay on this base, merge into Ostie Engine, or adopt a glTF asset pipeline (Blender models and animations replacing the procedural ones) |
| D. Acts 3–4 | Missions 8–12, ARCHON boss and squad finale, hero routes |
| E. Finish | Skill trees and NG+, accessibility, performance, naming and legal review, release builds |

The blueprint's cut line: if scope bites, ship with two heroes and two routes per mission.

## 10. Story and design summary (from the blueprint)

**Heroes:** Solari (fire greatsword, heat), Vector (flight, power diversion), Bastion (counters, ricochet disc), Crag (momentum, throwing, destruction). **Villains:** ARCHON (self-optimizing defense AI that predicts a lone fighter) and RUIN (black-ops commander, leashed by an inhibitor). **Structure:** four acts, twelve missions, target 25–30 hours with the replay layer. Pillars: momentum is the reward, four heroes with four verbs, the squad is always present, no gear-score slop. See the blueprint for the full story outline, costumes (section 11) and risks.

## 11. Open decisions

- Merge into **Ostie Engine** (if shared, compare its renderer and ECS with this base) or keep this standalone.
- Procedural art vs real models. Procedural is fast to iterate; real models give the true painted-adventure look.
- Whether to launch with fewer heroes.

## 12. Legal and naming

- "**Protocol Zero**" is already used by other games, so treat it as a codename and do a trademark search before announcing.
- Heroes are original, but the structure is inspired by Marvel-style teams. Keep running the "silent clip" test (could someone name a Marvel character from the silhouette?), keep public materials free of Marvel/Sega names, and get an IP lawyer's review before any public demo or sale.
- Do not use any code or assets from the source games. Learning mechanics by observation is fine; copying expression is not.

## 13. Resuming this work

- Keep the full source (`src/`) with the tests; ask for **full-file replacements** when changing code.
- Each test is a Linux build of the game logic; to add a feature, add a bot walk-through for it.
- Mission files and `tuning.ini` let you tweak levels and feel without rebuilding.
- Images in `docs/`: character pose sheet, a Ruin test render, hub render and the long-street render.

---
## Repository notes
- Source, tests, shaders, design doc and sample mission files live here. **Built `.exe` files are not committed**; attach them to a GitHub Release instead (the original builds are in the project zip, `builds/`).
- Build: see `build.sh` and section 5 of this guide.
- No license has been chosen yet. Until the naming and IP review in section 12 is done, keep the repository **private**.
