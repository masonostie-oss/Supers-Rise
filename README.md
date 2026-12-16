# Supers Rise

A level-based third-person superhero action game from Ostie Works. Four original heroes, each with their own way to move and fight, team up against Archon, a defense AI that has turned on the world, and Ruin, the soldier it keeps on a leash. The campaign is planned as 12 missions over four acts, and any hero can play any mission.

The code still uses its working codename, **Protocol Zero**.

- **Heroes:** Solari (fire and greatsword), Vector (flight and plasma), Bastion (counters and a thrown disc) and Crag (super jumps and smashing).
- **Platform:** PC (Windows).
- **Built with:** C++20 and SDL3, with no outside art: characters, buildings and sound are all made in code. It is separate from the X line's C engine.
- **Status:** prototype build 15. Four heroes, four missions, the Bunker Hub and saves, and Ruin as a boss. Tested only by automated bots so far; no person has played it yet.
- **Where it sits:** outside the main Studio-X order until the prototype has been played.

## Read more

- [Project guide](PROTOCOL_ZERO_PROJECT_GUIDE.md): quick start, controls, what each build added, systems, code map, known bugs and roadmap.
- [Design blueprint](design/Protocol_Zero_-_Master_Blueprint.md): story, heroes, missions and rules.
- Screenshots from automated test renders are in `docs/`.

## Build

Run `build.sh`. It needs mingw-w64 and SDL3 3.2.x built for it (set `PKG_CONFIG_PATH`). Tests in `tests/` build on Linux; see section 5 of the guide.

## Repository notes

- Source, tests, shaders, the design doc and sample mission files live here. Built `.exe` files are not committed; attach them to a GitHub Release instead.
- No license has been chosen yet.
- This repo is public. Keep outside publisher, studio and game names out of it until the naming and IP review in the guide's section 12 is done.
