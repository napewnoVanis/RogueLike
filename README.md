# RogueLike

**C++20 · raylib · Procedural Generation · Gameplay Systems · CMake**

A top-down, school-themed action roguelike developed in C++20 using raylib. The engineering focus is on **procedural level generation, a modular entity/item system, collision and combat logic, and configurable, data-driven item effects**. Was an university project

## Technical highlights

- **Procedural dungeon generation:** connected room graphs, weighted expansion, special-room placement, and floor progression with increasing room counts.
- **Seed-based random systems:** `std::mt19937_64` generators derived from a run seed and tagged sub-seeds for different generation decisions.
- **Modular gameplay objects:** separate implementations for the player, enemies, weapons, projectiles, rooms, doors, keys, stairs, and inventory items.
- **Item and stat system:** JSON-defined items with passive modifiers, consumables, weapons, and cooldown-based gadgets.
- **Custom 2D collision and UI:** collider registration, hit detection, health/shield displays, and an exploration map.
- **Resolution-independent presentation:** a fixed 1920 × 1080 render texture scaled to the window with the original aspect ratio preserved.

## Architecture and implementation

### Procedural floor and room generation

[`Floor`](Assets/Scripts/levels_related/Floor.cpp) builds each level on a **20 × 20 grid**. Generation starts at a central room and adds connected rooms using a weighted selection that considers the existing room's number of connections and depth. The algorithm then:

1. Assigns **boss**, **treasure**, and **shop** rooms, prioritizing suitable leaf rooms.
2. Adds connections between adjacent ordinary rooms where possible.
3. Populates rooms with obstacles, enemies, items, or shop contents depending on room type and floor number.
4. Creates a progression route in which defeating a boss yields a key for the stairs.

The number of generated rooms grows with floor progression (`10 + floorIndex * 3` in [`main.cpp`](main.cpp)). The [`Run`](Assets/Scripts/Run.cpp) utility generates a run seed and derives tagged random streams for procedural decisions.

### Entity, collision, and combat systems

The source is divided into small gameplay components under [`Assets/Scripts/`](Assets/Scripts/):

| Module | Responsibility |
| --- | --- |
| [`Player`](Assets/Scripts/Player.cpp) | Movement, health, inventory, stats, interaction, and combat effects |
| [`Collider`](Assets/Scripts/Collider.cpp) | Collider registration and intersection queries |
| [`Room`](Assets/Scripts/levels_related/Room.cpp) | Room contents, enemy updates, doors, and boss progression |
| [`Weapon`](Assets/Scripts/Weapon.cpp) | Weapon behavior, projectiles, beams, damage, and special attack effects |
| [`Enemies/`](Assets/Scripts/Enemies/) | Individual enemy and boss behaviors |
| [`Items/`](Assets/Scripts/Items/) | Items, inventory ownership, stat modifiers, gadgets, and consumables |
| [`HUD`](Assets/Scripts/HUD.cpp) | Health, shields, points, inventory slots, and map integration |

Combat supports different attack implementations, including a **hand pistol**, **laser**, and **fire-extinguisher-style weapon**. Attack processing includes collision checks, damage calculations, cooldowns, and optional effects such as ricochets, explosions, and life-steal behavior.

The enemy roster is implemented as distinct C++ classes rather than one monolithic enemy script. Enemy selection and boss placement depend on the current floor.

### Inventory, data, and character builds

[`Assets/Items.json`](Assets/Items.json) defines item IDs, names, descriptions, icons, and stat effects. Runtime code reads this data through **nlohmann/json**.

[`Inventory`](Assets/Scripts/Items/Inventory.cpp) separates **passive items**, **single-use items**, **gadgets**, and **weapons**. It uses `std::unique_ptr` to transfer item ownership between world slots and inventory slots. Passive effects can change damage, attack speed, critical-hit parameters, movement speed, maximum health, size, and other statistics. Gadgets track cooldowns based on time or cleared rooms.

### Rendering, map, and debugging

The game uses raylib's 2D drawing and input functions, with a player-following camera. The [`LevelMap`](Assets/Scripts/levels_related/LevelMap.cpp) derives its visualization from generated room connections, discovered rooms, and special-room types.

[`main.cpp`](main.cpp) draws gameplay to a **1920 × 1080** `RenderTexture2D` and fits it into resizable or fullscreen windows without stretching. The project targets 60 FPS. Debug builds with GCC or Clang enable **AddressSanitizer and UndefinedBehaviorSanitizer** through CMake.

## Tech stack

| Area | Technologies |
| --- | --- |
| Language | C++20 |
| Rendering/input | raylib; GLFW dependency |
| Data | JSON, nlohmann/json |
| Build | CMake 3.20+ |
| Platforms configured | Linux, Windows/MinGW |

## Build

A C++20-capable compiler and packages exporting the CMake targets `raylib`, `glfw`, and `nlohmann_json::nlohmann_json` are required.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

The executable is named `Roguelike`. **Run it with a working directory containing `Assets/`**, either the repository root or a build output directory where CMake has copied the required assets. Asset paths in the code are relative (for example, `Assets/Sprites/...`).

## Controls

`WASD` / arrows move · Mouse aim · Left click / `Space` attack · `E` interact · `Tab` map · `Ctrl` gadget · `Shift` consumable · `F11` fullscreen.

## Project structure

```text
Assets/
├── Scripts/
│   ├── Enemies/         Enemy types and boss encounters
│   ├── Items/           Inventory, gadgets, consumables, stat modifiers
│   └── levels_related/  Procedural floors, rooms, doors, keys, map
├── Sprites/             2D art and interface assets
└── Items.json           Data-driven item configuration
main.cpp                 Main loop, floor progression, rendering
CMakeLists.txt           Build settings and development sanitizers
```
