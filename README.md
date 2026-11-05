<div align="center">
  <h1>LCOMBAT</h1>
  <p>A Worms-inspired, two-player artillery game built in C for MINIX 3.</p>

  <p>
    <img src="https://img.shields.io/badge/language-C-blue?style=for-the-badge&logo=c" alt="Language: C">
    <img src="https://img.shields.io/badge/OS-MINIX%203-orange?style=for-the-badge" alt="OS: MINIX 3">
    <img src="https://img.shields.io/badge/build-make-green?style=for-the-badge" alt="Build: make">
    <a href="LICENSE"><img src="https://img.shields.io/badge/license-MIT-yellow?style=for-the-badge" alt="License: MIT"></a>
  </p>

  <img src="images/gameplay.png" alt="LCOMBAT gameplay: red and blue teams on destructible terrain, with health bars, turn timer and weapon hotbar" width="800">
  <p><em>Two teams. Destructible terrain. One team left standing.</em></p>

  <p>
    <a href="#about-the-project">About</a> ·
    <a href="#screenshots">Screenshots</a> ·
    <a href="#getting-started">Getting started</a> ·
    <a href="#controls">Controls</a> ·
    <a href="#architecture">Architecture</a>
  </p>
</div>

## About the Project

**LCOMBAT** is a turn-based artillery game developed for **Laboratório de Computadores (LCOM)** at **FEUP**. Inspired by the classic Worms games, it brings local two-player battles to **MINIX 3**, using the device drivers developed during the course and the `liblcf` framework.

Move your worms, choose a weapon, adjust your aim and charge a shot before the **30-second turn timer** runs out. Explosions reshape the battlefield, projectiles follow gravity, and worms that fall into the water are eliminated.

### Features

- **Local multiplayer:** two teams of five worms, each starting with 100 HP.
- **Procedural terrain:** landscapes generated from an RTC-based seed.
- **Destructible environments:** explosions carve craters into the terrain's pixel collision mask.
- **Two weapons:** a bazooka that explodes on impact and a bouncing grenade with a three-second fuse.
- **Custom physics:** gravity, projectile trajectories, terrain collisions and grenade ricochets.
- **Animated sprites:** movement, weapon handling, explosions and other effects using XPM assets.
- **Interactive HUD:** team health, individual health bars, turn countdown and clickable weapon slots.
- **Complete game flow:** splash screen, main menu, controls, pause and game-over screens.
- **800 × 600 graphics** with a 60 Hz game loop and double buffering.

## Screenshots

The screenshots and architecture diagram below were extracted from the project report.

### Procedurally Generated Battlefields

Each match starts with a new landscape, including uneven ground, cliffs and craters.

<table>
  <tr>
    <td width="33%"><img src="images/terrain-01.png" alt="First procedurally generated battlefield" width="100%"></td>
    <td width="33%"><img src="images/terrain-02.png" alt="Second procedurally generated battlefield" width="100%"></td>
    <td width="33%"><img src="images/terrain-03.png" alt="Third procedurally generated battlefield" width="100%"></td>
  </tr>
</table>

### Weapons and Aiming

Equip the bazooka or grenade, adjust the firing angle and hold Space to charge your shot. The aiming reticle and power bar provide feedback before you fire.

<p align="center">
  <img src="images/weapon-aiming-01.png" alt="Worm holding a weapon with the aiming reticle and power bar visible" width="40%">
  <img src="images/weapon-aiming-02.png" alt="Worm aiming a weapon with trajectory preview dots" width="40%">
</p>

### Menus and Match Results

<table>
  <tr>
    <th>Main menu</th>
    <th>Pause menu</th>
    <th>Game over</th>
  </tr>
  <tr>
    <td width="33%"><img src="images/main-menu.png" alt="Main menu with Play, Controls and Exit options" width="100%"></td>
    <td width="33%"><img src="images/pause-menu.png" alt="Pause menu over the battlefield" width="100%"></td>
    <td width="33%"><img src="images/game-over.png" alt="Game-over screen announcing the winning team" width="100%"></td>
  </tr>
</table>

<details>
<summary><strong>More screenshots: terrain destruction, physics and sprite animation</strong></summary>

### Terrain Destruction and Physics

Explosions remove solid terrain, leaving worms to fall when the ground beneath them disappears.

<table>
  <tr>
    <td width="33%"><img src="images/physics-01.png" alt="Worm standing near the edge of a terrain crater" width="100%"></td>
    <td width="33%"><img src="images/physics-02.png" alt="Explosion on the terrain beneath a worm" width="100%"></td>
    <td width="33%"><img src="images/physics-03.png" alt="Worm falling into the crater after terrain destruction" width="100%"></td>
  </tr>
</table>

### Sprite Animation

The animation system advances through XPM frames on game ticks, selecting frames according to the worm's state and direction.

<p align="center">
  <img src="images/worm-animation-01.png" alt="First worm animation frame from the project report" width="40%">
  <img src="images/worm-animation-02.png" alt="Second worm animation frame from the project report" width="40%">
</p>

</details>

## Built With

| Technology | Role |
|---|---|
| **C** | Game logic, custom engine and device drivers |
| **MINIX 3** | Target operating system |
| **liblcf** | LCOM framework and hardware integration |
| **Make** | Project build |
| **XPM** | Sprites and bitmap assets |

## Getting Started

### Prerequisites

- The LCOM **MINIX 3 environment**, with `liblcf` and `make` installed.
- This repository's folder structure preserved: `worms/` and `lab1/` through `lab5/` must be siblings, since the game builds with the lab drivers.

### Build and Run

From the repository root, inside the MINIX environment:

```sh
cd worms
make
lcom_run proj
```

## Controls

| Input | Action |
|---|---|
| `←` / `→` | Move the active worm when no weapon is equipped |
| `↑` | Jump when no weapon is equipped |
| `↑` / `↓` with a weapon equipped | Adjust the firing angle |
| Hold `Space` with a weapon equipped | Charge shot power |
| Release `Space` | Fire the charged shot |
| `1` | Equip or put away the bazooka |
| `2` | Equip or put away the grenade |
| Left mouse click | Select a friendly worm, choose a hotbar weapon or interact with menus |
| `Esc` | Pause; return from pause or controls |
| `Q` | Quit the application |

Menus also support `↑` / `↓` navigation and `Enter` to confirm.

## Architecture

The project separates hardware access, device drivers, an abstraction layer, the game engine and game entities. Entities use a **Model-View-Controller (MVC)** structure, while a finite-state machine manages menus, aiming, projectile flight, explosions and turn changes.

<p align="center">
  <img src="images/architecture.png" alt="LCOMBAT architecture diagram showing hardware, LCOM driver projects, abstraction layer, game engine and game entities" width="800">
</p>

### Project Structure

```text
LCOMBAT/
├── images/                  # Screenshots and architecture diagram
├── worms/                   # Main game project
│   ├── Makefile
│   └── src/
│       ├── config.h         # Resolution, timing and gameplay constants
│       ├── main.c           # Hardware initialization and entry point
│       ├── engine/          # Events, rendering, input, hitboxes and UI
│       ├── game/            # Game context, physics and entity logic
│       │   ├── state/       # Finite-state machine
│       │   ├── worm/        # Worm model, controller and viewer
│       │   ├── weapons/     # Bazooka, grenade and shared weapon utilities
│       │   ├── terrain/     # Procedural generation and destruction
│       │   ├── explosion/   # Blast effects and damage
│       │   ├── water/       # Water rendering and collision handling
│       │   └── hud/         # Health bars, countdown and weapon hotbar
│       ├── menu/            # Splash, menus, controls, pause and game over
│       └── assets/          # XPM sprites and bitmap fonts
├── lab1/ … lab5/            # LCOM device drivers
└── experiment/              # I/O experimentation sandbox
```

### Hardware Integration

| Device | Purpose |
|---|---|
| VBE video mode `0x115` | 800 × 600 display with a 24-bit framebuffer |
| 8254 timer | 60 Hz ticks for physics, animations, rendering and the turn timer |
| PS/2 keyboard | Movement, aiming, weapons and menu navigation |
| PS/2 mouse | Cursor, worm selection, hotbar and menu interaction |
| RTC | Date and time used to seed procedural terrain generation |

## Team

Developed for **LCOM · FEUP · 2025/2026**, class **2LEIC08**, group **3**.

- Afonso Cabral
- Guilherme Nunes
- Henrique Oliveira
- Henrique Pereira

## License

Distributed under the **MIT License**. See [LICENSE](LICENSE) for details.

GitHub: [@RiquiFeup](https://github.com/RiquiFeup)
