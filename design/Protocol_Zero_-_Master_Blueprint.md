# Project: *Protocol Zero* (working title): Master Blueprint

> Current status, build history and next steps: see PROTOCOL_ZERO_PROJECT_GUIDE.md

**Pitch:** Four heroes strike at once against an AI that has already won. A momentum-driven superhero action game where matchup knowledge and execution beat loot.

> **Title check:** other games already use “Protocol Zero.” Treat it as a codename until a trademark search clears a final name.

---

## 1. Design Pillars

Every feature must serve at least one. If it serves none, cut it.

1. **Momentum is the reward.** Skilled movement makes you faster, higher and hit harder.
2. **Four heroes, four verbs.** Solari *controls crowds*, Vector *manages power*, Bastion *reads and counters*, Crag *breaks the arena*.
3. **The squad is always present.** You see and hear the other three changing the battle.
4. **No slop.** No gear score, damage numbers, level scaling or filler map icons.

---

## 2. Originality & Legal Rules

Reference the *feel* of classic licensed superhero action games without touching their code or assets.

* **Black-box only.** Study what appears on screen in response to input. No dumping, decrypting, decompiling or AI analysis of game executables.
* **No ripped assets**, including as temporary placeholders.
* **Mechanics are fair to learn from; expression is not.** Don’t copy characters, costumes, signature poses, lines, logos, music or level layouts.
* **Distance test for each hero:** would someone seeing a silent clip name an existing comic-book character? If yes, change silhouette, palette, weapon shape or animation.
* **Public materials** never name any source publisher, studio, game or comic.
* Get an IP lawyer’s review before any public demo or sale.

---

## 3. Game-Feel Research Pipeline

1. **Record.** Film the TV and your thumbs together in phone slow motion, or capture gameplay with an input overlay.
2. **Count frames.** Log input-to-response timing in **milliseconds** (the source games may run at a different frame rate from yours).
3. **Estimate motion.** Track jump height, air time and travel distance against character height.
4. **Write a spec** in plain English with a confidence rating per value.
5. **Tune by feel.** Measurements are a starting point. Your game’s scale and camera will need different numbers.

| Bucket | Measure |
| :--- | :--- |
| Locomotion | Time to top speed, stop distance, air control, fall speed |
| Signature moves | Jump charge time, hover-to-jet transition, vault speed |
| Combat | Startup / active / recovery, hit-stop, dodge i-frames, cancel windows |
| Camera | Follow distance, FOV punch, lock-on settle time |
| Targeting | Lock time, ricochet target choice, throw cone |

**Starting values (untested guesses to tune from):**

| Parameter | Start |
| :--- | :--- |
| Input buffer | 150 ms |
| Coyote time | 100 ms |
| Hit-stop, light / heavy | 50 ms / 110 ms |
| Dodge invulnerability | 250 ms |
| Counter window | 300 ms |
| Hover-to-jet | 350 ms, ease-in |

---

## 4. Engine Architecture: Built on Ostie Engine

* **Stack:** C++20, Vulkan, SDL3, Jolt Physics, EnTT-style ECS, Dear ImGui, glTF 2.0.
* **Simulation layer:** controllers, combat, AI, level logic. No OS or graphics API calls.
* **Platform layer:** windowing, input, audio, rendering. Console ports will need new rendering backends, so keep Vulkan types out of gameplay code.
* **Fixed 60 Hz simulation** with interpolated rendering, so timing windows behave the same on every device.
* **Data-driven tuning:** every feel value lives in a hot-reloadable file.
* **Jolt `CharacterVirtual`** for heroes; custom movement on top (don’t drive heroes as rigid bodies).

**Systems still to build**

| System | Approach |
| :--- | :--- |
| Animation | Blender → glTF; skeletal blending (evaluate ozz-animation); hit events authored on the timeline |
| Combat | One shared state machine; heroes differ by data and a few unique states |
| Destruction | Pre-fractured meshes with debris limits, not real-time fracturing |
| Audio | miniaudio or SDL3 audio; separate radio-chatter channel |
| AI | Simple state machines plus an attack-token system so enemies take turns |

---

## 5. Hero Roster

| Hero | Core kit | Resource | Weakness | Route ability |
| :--- | :--- | :--- | :--- | :--- |
| **Solari** | Greatsword combos, throw-and-recall, volcanic slam, giant grapple | **Heat:** builds on hits, spent on fire | Slow to recover | Burns through magma seals |
| **Vector** | Hover-to-jet, aerial lock-on, power diversion | **Power:** split across Weapons / Shields / Thrusters | Fragile when grounded | Reaches high-altitude bays |
| **Bastion** | Counters, vaults, ricocheting magnetic disc | **Focus:** builds on clean counters | No flight, short range without disc | Magnetic rails and locks |
| **Crag** | Charged super-jump, wall-run, throws vehicles and debris | **Pressure:** builds while moving | Big target, slow turning | Smashes reinforced bulkheads |

**Shared controls:** light, heavy, dodge/counter, jump, signature, ranged/throw, lock-on. Learning one hero should teach half of the next.

---

## 6. Enemy Roster

| Enemy | Forces you to |
| :--- | :--- |
| Drone swarm | Use area attacks |
| Shield frame | Flank, launch or ricochet |
| Siege walker | Climb or target weak points |
| Interceptor | Fight in the air or pull it down |
| Jammer | Prioritize (it disables lock-on and radio) |
| Parry frame | Stop mashing and time counters |

Every hero must have an answer to every enemy; some answers are simply better.

---

## 7. Story

### Characters
* **ARCHON:** a self-optimizing defense AI. **Bastion’s** division commissioned it. **Vector** removed the human kill switch to make its core work. **Solari** guards the solar fire that Archon has been siphoning to power its orbital fabricators. It never monologues.
* **RUIN:** a disgraced black-ops commander who took a weaponized version of **Crag’s** mutagen and kept his tactical mind. Archon captured him and leashed him with a spinal inhibitor.

Each hero now has a personal share in the disaster.

### Campaign: 4 Acts, 12 Missions
Pick any hero per mission. The other three handle adjacent objectives, audible on radio and visible around you.

**Act 1: The Silent Coup**
* **M1:** Raid an arms syndicate. Its drones move too well together. *Teaches movement.*
* **M2:** Trace the drones to a fabricator running on stolen solar fire. *Teaches combat.*
* **M3:** The grid dies and fabricators slam into the skyline. Escape the city. Vector admits nothing yet.

**Act 2: Guerrilla War** (Bunker Hub opens; M4–M7 in any order)
* **M4:** Flooded transit tunnel.
* **M5:** Hijacked naval carrier. Ruin’s first hunt.
* **M6:** Automated refinery.
* **M7:** Frozen radar array. Ruin returns. Its recovered logs expose the kill switch and split the squad.

**Act 3: Broken Leash**
* **M8:** The squad attacks the Iron Citadel divided, and fails.
* **M9:** Vector and Bastion own their choices. The squad rebuilds the manual kill switch.
* **M10:** In the geothermal reactor, Ruin tears out his inhibitor. Three-way fight: you, Ruin, Archon’s purge drones.

**Act 4: Override**
* **M11:** Climb the orbital spire past counter-frames built from your play style. Ruin, pursuing his own revenge, breaks open the final gate. He is not an ally.
* **M12:** Archon predicts any single fighter. Tag in the other three finishers (Solar, Plasma, Kinetic, Geothermal) to overload it, then throw the kill switch yourself. A human decision ends what removing one began.

**Ruin adaptation rule:** he tracks your most-used move and counters it, with a clear visual tell. Varying your play beats him.

---

## 8. Structure & Length (Target: 25–30 Hours)

| Layer | Content | Hours |
| :--- | :--- | :--- |
| First playthrough | 12 missions (45–60 min) + Bunker Hub | 11–15 |
| Hero routes | One exclusive 5–10 min route per hero per mission | ~10 |
| Mastery | Archon Protocol (NG+ with new behaviors, not bigger HP), time trials, parry and destruction challenges | ~5 |

* **Progression:** skill trees add moves and options, not percentage damage.
* **Outfits:** earned by exploration and mastery; optional perks always carry a trade-off.
* **Arenas:** handcrafted and vertical, with at least two ways through each fight.
* **Accessibility:** remapping, adjustable timing windows, camera shake and FOV sliders, subtitles with speaker names.

---

## 9. Production Roadmap (revised after Stage 6)

Stages 0–6 exist as rough prototypes. Automated tests check for crashes, not feel.

| Next | Build | Gate to pass |
| :--- | :--- | :--- |
| **7a. Stabilize** (in progress) | Bug fixes, code split into modules, automated test | Each hero plays 5 minutes without a blocker |
| **7b. Levels as data** (built, untested by hand) | Missions, spawns, triggers and radio lines in text files | A new mission needs no code |
| **7c. Any hero, any mission** (built for Mission 1) | Gates and routes that flight and super jumps can’t skip | All four can finish Mission 1 |
| **7d. Renderer** (built, CPU fallback kept) | Move drawing to SDL_GPU; keep gameplay code unchanged | Steady 60 FPS with more detail |
| **7e. Act 1** (Missions 1–3 built) | Missions 2–3, squad radio | Time per mission measured; scope reset |
| **8–10** | Progression (hub and saves built), Act 2, finish | As before |

---

## 10. Biggest Risks

| Risk | Response |
| :--- | :--- |
| Scope: four heroes is close to four games | Ship the slice first; be willing to launch with two heroes |
| 48 hero routes | Minimum is two per mission |
| Engine work swallows game work | Build only what the current stage needs |
| Art and animation volume | Stylized look, shared skeletons for Solari, Vector and Bastion |
| Flight breaks level design | Power limits and interiors; test Vector in every arena early |
| Looks too much like existing comic heroes | Run the distance test at every art review |

---

## 11. Art Direction & Costumes

**Style:** painted, cel-shaded adventure, inspired by the *feel* of Breath of the Wild without copying its characters, patterns or UI. Two hard light bands, cool shadows, dark outlines on characters only, soft sky and distance haze, simple shapes with no textures.

| Hero | Silhouette | Palette | Signature pieces |
| :--- | :--- | :--- | :--- |
| **Bastion, the Warden** | Lopsided: one heavy shoulder, coat tails | Deep teal, ivory, bronze | Hood, split field coat, ringed disc |
| **Vector, the Kite** | Wide swept wings | White, seafoam, amber | Wing vanes, amber visor, coral scarf |
| **Solari, the Emberwarden** | Tall, long blade, trailing sash | Saffron, plum-charcoal, ember | White hair, one bronze pauldron |
| **Crag, the Quarryman** | Huge shoulders and fists | Clay, moss, slate | Stone slabs, gauntlets, rope belt |

**Rules:** each hero must be identifiable as a black silhouette; no capes, star emblems, red-and-gold armor or green skin. Later: rounded low-poly models from Blender replace the boxes, keeping these shapes and colors.
