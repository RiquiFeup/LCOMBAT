# 🪱 LCOM Project — Worms (MS-DOS Style) · Architecture & Project Plan

> **Team:** 4 elements · **Deadline:** 5 June 2026 · **Environment:** Minix / LCOM

---

## Table of Contents

1. [Project Overview](#1-project-overview)
2. [Game Design Document (GDD)](#2-game-design-document)
3. [System Architecture](#3-system-architecture)
    - [3.1 MVC Architecture](#31-mvc-architecture)
    - [3.2 Complete UML State Diagram](#32-complete-uml-state-diagram)
    - [3.3 High-Level Layer Diagram](#33-high-level-layer-diagram)
    - [3.4 Data Flow](#34-data-flow)
4. [Module Breakdown & Responsibilities](#4-module-breakdown--responsibilities)
5. [Device Usage Map](#5-device-usage-map)
6. [File & Directory Structure](#6-file--directory-structure)
7. [OOP-in-C Conventions](#7-oop-in-c-conventions)
8. [Rendering Pipeline](#8-rendering-pipeline)
9. [State Machine](#9-state-machine)
10. [Team Split & Ownership](#10-team-split--ownership)
11. [Sprint Plan & Milestones](#11-sprint-plan--milestones)
12. [Git Workflow](#12-git-workflow)
13. [Grading Checklist](#13-grading-checklist)
14. [Technical Risks & Mitigations](#14-technical-risks--mitigations)
15. [Report Outline](#15-report-outline)
16. [Lab Migration & Template Usage](#16-lab-migration--template-usage-fábio-sás-guidelines)

---

## 1. Project Overview

**Game:** A simplified clone of the classic **Worms** (Team17 / MS-DOS era).

**Concept:** Turn-based 2-player (or 1P vs AI-stub) artillery game. Each player controls a worm on a destructible 2D terrain. On their turn they choose a weapon, aim using the arrow keys (a live trajectory arc is shown), and fire. The goal is to eliminate the opposing worm before yours is destroyed.

### Why this game fits LCOM perfectly

| Device | Usage |
|---|---|
| **Graphics Card** | Full-screen mode, double buffering, sprite animation, terrain rendering |
| **Keyboard** | Move worm, aim weapon, confirm actions, pause |
| **Mouse** | Navigate menus, select weapon from HUD panel |
| **Timer** | Game clock, fixed-rate render loop (~60 Hz), turn countdown |
| **RTC** | Display real time in HUD; seed random terrain generation |
| **Serial Port** *(extra +10%)* | 2-player over UART: sync turns between two Minix instances |

---

## 2. Game Design Document

### 2.1 Core Loop

```
[MENU] ──(New Game)──► [GAME]
                          │
               ┌──────────┴──────────┐
         [PLAYER TURN]         [ANIMATION / FLIGHT]
               │                     │
         (fire weapon) ─────────────►│
                                     │
                              [COLLISION CHECK]
                                     │
                         ┌───────────┴────────────┐
                   (hit worm)               (miss / out of bounds)
                         │                         │
                  [DAMAGE / DEATH]          [NEXT TURN]
                         │
               ┌─────────┴──────────┐
           (game over)        [NEXT TURN]
               │
           [SCORES / MENU]
```

### 2.2 Simplified Feature Set (MVP)

- **Two worms** on screen — one per player (or player vs. CPU stub).
- **One weapon type for MVP:** Bazooka (parabolic trajectory, single explosion).
- **Destructible terrain** using a pixel-level bitmask (terrain hit = pixels zeroed).
- **Turn timer:** 30-second countdown per turn (shown on HUD).
- **Health bars** rendered on HUD.
- **Wind indicator** (affects projectile, increases difficulty).
- **Menus:** Main menu (mouse-driven), weapon selection panel (mouse), pause (keyboard).

### 2.3 Screens / States

| State | Description |
|---|---|
| `STATE_SPLASH` | Animated splash / title screen |
| `STATE_MENU` | Main menu — mouse navigation |
| `STATE_SETTINGS` | Resolution / sound stub options |
| `STATE_GAME` | Active gameplay |
| `STATE_AIM` | Sub-state: player is aiming (arrow preview) |
| `STATE_FLIGHT` | Projectile is in the air (no input) |
| `STATE_EXPLOSION` | Explosion animation plays |
| `STATE_TURN_END` | Brief pause, next turn begins |
| `STATE_GAME_OVER` | Win/loss screen, back to menu |
| `STATE_PAUSE` | Pause overlay |

---

## 3. System Architecture

### 3.1 MVC Architecture
The project follows a strict Model-View-Controller (MVC) separation to ensure modularity and decoupling between the game state, rendering, and hardware input.

```mermaid
classDiagram
    %% Models
    class GameState {
      +int current_turn
      +int wind
      +update()
    }
    class Worm {
      +int x, y
      +int health
      +move()
      +take_damage()
    }
    class Projectile {
      +float x, y, vx, vy
      +tick()
    }
    class Terrain {
      +uint8_t[] bitmask
      +destroy_radius()
    }
    
    %% Views
    class Renderer {
      +uint8_t* hidden_buffer
      +begin_frame()
      +commit_frame()
    }
    class Sprite {
      +draw(x,y)
      +animate()
    }
    class HUD {
      +draw_health()
      +draw_timer()
    }

    %% Controllers
    class StateMachine {
      +handle_event()
      +change_state()
    }
    class InputHandler {
      +process_keyboard()
      +process_mouse()
    }
    class Physics {
      +apply_gravity()
      +check_collisions()
    }

    %% Relationships
    GameState "1" *-- "2" Worm : contains
    GameState "1" *-- "1" Terrain : contains
    GameState "1" *-- "0..1" Projectile : tracks
    
    StateMachine --> GameState : updates
    InputHandler --> StateMachine : sends events
    Physics --> GameState : mutates
    
    Renderer --> GameState : reads
    Renderer --> Sprite : uses
    Renderer --> HUD : uses
```

### 3.2 Complete UML State Diagram
The game state is managed by a centralized State Machine, processing hardware events pushed to an Event Queue.

```mermaid
stateDiagram-v2
    [*] --> STATE_SPLASH
    
    STATE_SPLASH --> STATE_MENU : Timer (e.g. 3s)
    
    STATE_MENU --> STATE_GAME : New Game Clicked
    STATE_MENU --> STATE_SETTINGS : Settings Clicked
    STATE_SETTINGS --> STATE_MENU : Back / Esc
    
    state STATE_GAME {
        [*] --> STATE_AIM
        STATE_AIM --> STATE_PAUSE : Esc
        STATE_PAUSE --> STATE_AIM : Resume
        
        STATE_AIM --> STATE_FLIGHT : Fire (Enter)
        STATE_FLIGHT --> STATE_EXPLOSION : Collision
        STATE_FLIGHT --> STATE_TURN_END : Out of Bounds
        
        STATE_EXPLOSION --> STATE_TURN_END : Anim Done
        STATE_TURN_END --> STATE_AIM : Next Turn / Timer End
        STATE_TURN_END --> STATE_GAME_OVER : Worm Dead
    }
    
    STATE_GAME_OVER --> STATE_MENU : Continue
```

### 3.3 High-Level Layer Diagram

```
┌──────────────────────────────────────────────────────────┐
│                     APPLICATION LAYER                    │
│  main.c → proj_main_loop()                               │
│  ┌───────────┐  ┌────────────┐  ┌──────────────────────┐ │
│  │ State     │  │ Game Logic │  │  UI / HUD            │ │
│  │ Machine   │  │ (physics,  │  │  (menus, healthbar,  │ │
│  │           │  │  collision)│  │   turn timer, wind)  │ │
│  └───────────┘  └────────────┘  └──────────────────────┘ │
├──────────────────────────────────────────────────────────┤
│                    ENGINE / MIDDLEWARE                    │
│  ┌──────────┐ ┌──────────┐ ┌──────────┐ ┌────────────┐  │
│  │ Renderer │ │ Sprite   │ │ Collision│ │ Asset      │  │
│  │ (double  │ │ Manager  │ │ System   │ │ Loader     │  │
│  │  buffer) │ │          │ │          │ │ (XPM)      │  │
│  └──────────┘ └──────────┘ └──────────┘ └────────────┘  │
├──────────────────────────────────────────────────────────┤
│                   DRIVER / DEVICE LAYER                  │
│  ┌────────┐ ┌──────────┐ ┌───────┐ ┌─────┐ ┌─────────┐ │
│  │ Video  │ │ Keyboard │ │ Mouse │ │Timer│ │  RTC    │ │
│  │ (vg_*) │ │ (kbd_*)  │ │(mouse)│ │     │ │         │ │
│  └────────┘ └──────────┘ └───────┘ └─────┘ └─────────┘ │
│                                      ┌─────────────────┐ │
│                                      │  Serial Port    │ │
│                                      │  (extra credit) │ │
│                                      └─────────────────┘ │
└──────────────────────────────────────────────────────────┘
```

### 3.4 Data Flow

```
Hardware Interrupts
       │
       ▼
  driver_receive()   ←─── Minix IPC
       │
  IRQ demux (timer / kbd / mouse / serial)
       │
       ├──► event_queue_push(event_t)
       │
  [Every timer tick, at FPS rate]
       │
       ├──► state_update(event_queue)   ← Game logic
       │
       └──► render_frame()             ← Draw to hidden buffer
                                            │
                                       memcpy → VRAM
```

---

## 4. Module Breakdown & Responsibilities

### 4.1 `src/drivers/` — Device Drivers (from Labs)

> **Policy:** Drivers expose clean interfaces. They know nothing about game state.

| Module | File(s) | Key Interface |
|---|---|---|
| Video / Graphics | `video.c / .h` | `vg_init()`, `vg_draw_sprite()`, `vg_flip()` |
| Keyboard | `keyboard.c / .h` | `kbd_subscribe()`, `kbd_get_scancode()` |
| Mouse | `mouse.c / .h` | `mouse_subscribe()`, `mouse_get_event()` |
| Timer | `timer.c / .h` | `timer_subscribe()`, `timer_get_counter()` |
| RTC | `rtc.c / .h` | `rtc_get_time()`, `rtc_get_date()` |
| Serial Port | `serial.c / .h` | `serial_send()`, `serial_recv()` |

### 4.2 `src/engine/` — Game Engine

| Module | File(s) | Responsibility |
|---|---|---|
| Renderer | `renderer.c / .h` | Double-buffer management, Painter's Algorithm, `render_scene()` |
| Sprite Manager | `sprite.c / .h` | `sprite_t`, `animated_sprite_t`, `sprite_draw()`, `sprite_animate()` |
| Asset Loader | `assets.c / .h` | Load XPM files, cache pixmaps, free on exit |
| Collision | `collision.c / .h` | AABB first, then pixel-perfect check; terrain hit detection |
| Physics | `physics.c / .h` | Projectile parabola, wind effect, `projectile_update()` |
| Event Queue | `event_queue.c / .h` | Ring buffer for device events consumed by game logic |
| Input Handler | `input.c / .h` | Translate raw device events → typed `game_event_t` |

### 4.3 `src/game/` — Game Logic

| Module | File(s) | Responsibility |
|---|---|---|
| State Machine | `state_machine.c / .h` | Current state pointer, `state_transition()`, dispatch table |
| Game State | `game.c / .h` | Worm positions, healths, current turn, `game_update()` |
| Worm | `worm.c / .h` | `worm_t` struct, movement, damage, death, animation |
| Projectile | `projectile.c / .h` | `projectile_t`, trajectory preview, `projectile_tick()` |
| Terrain | `terrain.c / .h` | Terrain bitmask, `terrain_destroy(x, y, radius)`, `terrain_draw()` |
| Weapon System | `weapon.c / .h` | Weapon registry, stats (damage, radius), selection |
| HUD | `hud.c / .h` | Health bars, turn timer, wind indicator, weapon icon, RTC clock |
| Menu | `menu.c / .h` | Button list, hover detection (mouse), confirm (click / Enter) |
| AI Stub | `ai.c / .h` | Simple CPU opponent: random valid shot *(optional for MVP)* |

### 4.4 `src/assets/` — Art & Data

All sprites are XPM files included directly via `#include`.

```
assets/
  worm_idle.xpm        (4 frames)
  worm_walk.xpm        (6 frames per direction)
  worm_aim.xpm
  worm_hurt.xpm
  worm_death.xpm
  bazooka.xpm
  projectile.xpm
  explosion_1..5.xpm   (5 frames)
  terrain_tile.xpm
  background.xpm
  ui_healthbar.xpm
  ui_panel.xpm
  cursor.xpm
  font_small.xpm       (bitmap font sprite sheet, 8×8 chars)
```

---

## 5. Device Usage Map

### Timer — `timer.c`

- Subscribe to timer interrupts at **~60 Hz** (FPS counter).
- Main loop advances `tick_counter`; every `TICKS_PER_FRAME` ticks → call `state_update()` + `render_frame()`.
- Separate counter for **turn countdown** (30 s): decrement each second, trigger `STATE_TURN_END` on zero.
- Decouple physics from render rate: physics can tick at a fixed sub-rate (e.g. 20 Hz).

### Keyboard — `keyboard.c`

| Key | Action |
|---|---|
| `A` / `D` | Move worm left / right |
| `Space` | Jump |
| `←` / `→` | Adjust aim angle |
| `↑` / `↓` | Adjust power |
| `Enter` | Fire |
| `Tab` | Open weapon menu (keyboard fallback) |
| `Esc` | Pause |
| `F1` | Toggle debug overlay |

- Read scancodes via interrupt; maintain a **key-state bitmap** (pressed / released).
- Differentiate **hold** (move) vs **tap** (fire, jump).

### Mouse — `mouse.c`

- Custom **software cursor sprite** drawn last (topmost layer).
- **Menu navigation:** hover detection on button rectangles; left-click = confirm.
- **Weapon selection panel:** click weapon icon → equip.
- **Aim phase:** optionally click+drag to set angle (bonus UX feature).
- Track `mouse_x`, `mouse_y`, `mouse_lb` (left button state).

### Graphics Card — `video.c`

- **Mode:** 1024×768 or 800×600 @ 16/24 bpp (choose based on lab drivers).
- **Double buffering:** hidden buffer in process memory → single `memcpy` to VRAM per frame.
- **Painter's Algorithm rendering order:**
  1. Background (sky / scenery)
  2. Terrain
  3. Projectile (if in flight)
  4. Worms
  5. Explosion effects
  6. HUD overlays
  7. Weapon panel (if open)
  8. Mouse cursor (always last)
- **Transparent pixels:** XPM colour `None` → skip pixel during blit (key-color masking).
- **Animated sprites:** `animated_sprite_t` cycles through frames on a per-worm timer.

### RTC — `rtc.c`

- Read current **real-world time** at game start → display in HUD top bar ("HH:MM:SS").
- Update once per second via timer counter.
- Use RTC output to **seed `srand()`** for random terrain generation and wind values.

### Serial Port *(+10% extra)* — `serial.c`

- **2-player networked mode** over UART between two Minix machines.
- **Protocol (simple fixed-length packets):**

```c
typedef struct {
    uint8_t  type;       // PKT_TURN_START | PKT_FIRE | PKT_MOVE | PKT_SYNC
    int16_t  param1;     // angle / x_delta
    int16_t  param2;     // power / damage
    uint8_t  checksum;
} net_packet_t;
```

- Host sends `PKT_TURN_START`; guest echoes actions back; both simulate deterministically.
- On receive, validate checksum; if mismatch, request resend.

---

## 6. File & Directory Structure

```
proj/
├── Makefile
├── plan.md                    ← this file
├── README.md
├── report/
│   └── report.pdf             (max 5 pages)
├── demo/
│   └── demo.mp4               (max 5 min)
├── docs/
│   ├── architecture.png       (diagram for report)
│   └── api/                   (Doxygen output)
├── src/
│   ├── main.c                 ← proj_main_loop() entry point
│   ├── drivers/
│   │   ├── video.c / .h
│   │   ├── keyboard.c / .h
│   │   ├── mouse.c / .h
│   │   ├── timer.c / .h
│   │   ├── rtc.c / .h
│   │   └── serial.c / .h      (extra)
│   ├── engine/
│   │   ├── renderer.c / .h
│   │   ├── sprite.c / .h
│   │   ├── assets.c / .h
│   │   ├── collision.c / .h
│   │   ├── physics.c / .h
│   │   ├── event_queue.c / .h
│   │   └── input.c / .h
│   ├── game/
│   │   ├── state_machine.c / .h
│   │   ├── game.c / .h
│   │   ├── worm.c / .h
│   │   ├── projectile.c / .h
│   │   ├── terrain.c / .h
│   │   ├── weapon.c / .h
│   │   ├── hud.c / .h
│   │   ├── menu.c / .h
│   │   └── ai.c / .h
│   └── assets/
│       ├── *.xpm
│       └── font_small.xpm
└── tests/
    ├── test_collision.c
    ├── test_physics.c
    └── test_event_queue.c
```

---

## 7. OOP-in-C Conventions

Following the professor's guidelines, all major game entities are implemented as **Abstract Data Types**.

### 7.1 Convention Rules

1. Each entity lives in its own `.c` / `.h` pair.
2. **Opaque struct** in `.h` (forward declaration only); full definition in `.c`.
3. All "methods" take a pointer to their struct as first argument.
4. Private helpers are `static` functions in `.c`.
5. Always provide `new_X()` (constructor) and `delete_X()` (destructor).
6. Use `malloc` / `free`; always check for NULL.

### 7.2 Core Types

```c
/* worm.h — opaque */
typedef struct worm worm_t;

worm_t*  new_worm(int16_t x, int16_t y, uint8_t player_id);
void     delete_worm(worm_t* w);
void     worm_move(worm_t* w, int8_t dir);
void     worm_take_damage(worm_t* w, uint8_t dmg);
bool     worm_is_dead(worm_t* w);
void     worm_draw(worm_t* w, uint8_t* buffer);
```

```c
/* projectile.h — opaque */
typedef struct projectile projectile_t;

projectile_t* new_projectile(int16_t x, int16_t y, float angle, float power, float wind);
void          delete_projectile(projectile_t* p);
bool          projectile_tick(projectile_t* p);   // returns true while in-flight
void          projectile_draw(projectile_t* p, uint8_t* buffer);
void          projectile_get_pos(projectile_t* p, int16_t* x, int16_t* y);
```

```c
/* sprite.h — public struct (small, no sensitive data) */
typedef struct {
    uint8_t*  pixmap;
    uint16_t  width;
    uint16_t  height;
} sprite_t;

typedef struct {
    uint8_t    num_frames;
    uint8_t    cur_frame;
    uint8_t    ticks_per_frame;
    uint8_t    tick_counter;
    sprite_t   frames[8];
    int16_t    x, y;
} animated_sprite_t;

void animated_sprite_tick(animated_sprite_t* as);
void animated_sprite_draw(animated_sprite_t* as, uint8_t* buffer);
```

```c
/* event_queue.h — generic ring buffer */
typedef enum {
    EVT_NONE,
    EVT_KEY_DOWN, EVT_KEY_UP,
    EVT_MOUSE_MOVE, EVT_MOUSE_BTN,
    EVT_TICK,
    EVT_NET_RECV
} event_type_t;

typedef struct {
    event_type_t type;
    union {
        uint8_t  scancode;
        struct { int16_t dx, dy; uint8_t buttons; } mouse;
        uint32_t tick;
        uint8_t  net_data[8];
    };
} game_event_t;

typedef struct event_queue event_queue_t;

event_queue_t* new_event_queue(uint16_t capacity);
void           delete_event_queue(event_queue_t* q);
int            event_queue_push(event_queue_t* q, game_event_t* evt);
int            event_queue_pop(event_queue_t* q, game_event_t* evt);
bool           event_queue_empty(event_queue_t* q);
```

---

## 8. Rendering Pipeline

### 8.1 Double Buffer Setup

```c
// In renderer.c
static uint8_t* hidden_buffer = NULL;

void renderer_init(uint16_t width, uint16_t height, uint8_t bpp) {
    hidden_buffer = malloc(width * height * (bpp / 8));
}

void renderer_begin_frame(void) {
    memset(hidden_buffer, 0, BUFFER_SIZE); // clear
}

void renderer_commit_frame(void) {
    memcpy(vg_get_vram(), hidden_buffer, BUFFER_SIZE);
}
```

### 8.2 Frame Structure (per tick)

```
renderer_begin_frame()
  draw_background()
  terrain_draw(terrain)
  if (projectile_in_flight) projectile_draw(proj, hidden_buffer)
  worm_draw(worm1, hidden_buffer)
  worm_draw(worm2, hidden_buffer)
  if (explosion_active) explosion_draw(expl, hidden_buffer)
  hud_draw(game_state, hidden_buffer)
  if (weapon_panel_open) weapon_panel_draw(hidden_buffer)
  if (aim_phase) trajectory_preview_draw(hidden_buffer)
  cursor_draw(mouse_x, mouse_y, hidden_buffer)   // always last
renderer_commit_frame()
```

### 8.3 Transparent Pixel Blitting

```c
// In renderer.c (private helper)
static void blit_sprite(uint8_t* dst, sprite_t* s, int16_t x, int16_t y) {
    for (uint16_t row = 0; row < s->height; row++) {
        for (uint16_t col = 0; col < s->width; col++) {
            uint32_t color = sprite_get_pixel(s, col, row);
            if (color == TRANSPARENT_KEY) continue;  // skip
            uint32_t dst_idx = (y + row) * SCREEN_W + (x + col);
            if (dst_idx >= SCREEN_W * SCREEN_H) continue; // bounds check
            set_pixel(dst, dst_idx, color);
        }
    }
}
```

### 8.4 Trajectory Preview

During `STATE_AIM`, draw a dotted parabolic arc using the current angle + power + wind, updating every frame. Use the same physics formulas as `projectile_tick()` — simulate N steps ahead and plot dots.

```c
void trajectory_preview_draw(float angle, float power, float wind, uint8_t* buf) {
    float vx = cosf(angle) * power;
    float vy = sinf(angle) * power;
    float px = worm_x, py = worm_y;
    for (int i = 0; i < TRAJECTORY_STEPS; i++) {
        vx += wind * DT;
        vy += GRAVITY * DT;
        px += vx * DT;
        py += vy * DT;
        if (i % 4 == 0)  // dotted every 4 steps
            draw_dot(buf, (int16_t)px, (int16_t)py, COLOR_WHITE);
        if (terrain_is_solid(terrain, (int16_t)px, (int16_t)py)) break;
    }
}
```

---

## 9. State Machine

### 9.1 Transition Table

```
STATE_SPLASH  ──(timer)───────────────────────────────► STATE_MENU
STATE_MENU    ──(mouse click "New Game")────────────────► STATE_GAME
STATE_MENU    ──(mouse click "Settings")────────────────► STATE_SETTINGS
STATE_SETTINGS──(Esc / Back)────────────────────────────► STATE_MENU
STATE_GAME    ──(player's turn begins)──────────────────► STATE_AIM
STATE_AIM     ──(Enter / fire)──────────────────────────► STATE_FLIGHT
STATE_AIM     ──(Esc)───────────────────────────────────► STATE_PAUSE
STATE_FLIGHT  ──(collision detected)────────────────────► STATE_EXPLOSION
STATE_FLIGHT  ──(out of bounds)─────────────────────────► STATE_TURN_END
STATE_EXPLOSION─(animation done)────────────────────────► STATE_TURN_END
STATE_TURN_END──(worm dead)─────────────────────────────► STATE_GAME_OVER
STATE_TURN_END──(timer elapsed)─────────────────────────► STATE_AIM (next player)
STATE_PAUSE   ──(Esc / Resume)──────────────────────────► STATE_GAME (previous sub)
STATE_GAME_OVER─(Enter / mouse)─────────────────────────► STATE_MENU
```

### 9.2 Implementation Skeleton

```c
// state_machine.h
typedef enum {
    STATE_SPLASH, STATE_MENU, STATE_SETTINGS,
    STATE_GAME, STATE_AIM, STATE_FLIGHT,
    STATE_EXPLOSION, STATE_TURN_END,
    STATE_PAUSE, STATE_GAME_OVER
} game_state_t;

typedef game_state_t (*state_fn_t)(game_context_t*, event_queue_t*);

// Dispatch table
static state_fn_t dispatch[STATE_COUNT] = {
    [STATE_SPLASH]     = state_splash,
    [STATE_MENU]       = state_menu,
    [STATE_GAME]       = state_game,
    [STATE_AIM]        = state_aim,
    [STATE_FLIGHT]     = state_flight,
    [STATE_EXPLOSION]  = state_explosion,
    [STATE_TURN_END]   = state_turn_end,
    [STATE_PAUSE]      = state_pause,
    [STATE_GAME_OVER]  = state_game_over,
};

// Main loop (proj_main_loop calls this)
void state_machine_run(game_context_t* ctx) {
    game_state_t cur = STATE_SPLASH;
    for (;;) {
        // 1. Collect device events
        collect_events(ctx->eq);
        // 2. Update state
        game_state_t next = dispatch[cur](ctx, ctx->eq);
        // 3. Render
        render_frame(ctx, cur);
        // 4. Transition
        if (next != cur) {
            state_exit(ctx, cur);
            state_enter(ctx, next);
            cur = next;
        }
    }
}
```

---

## 10. Team Split & Ownership

> Each member owns their modules end-to-end (design → implement → test → document). Cross-review is mandatory before merge.

### Member A — "Engine & Graphics Lead"

**Primary:** Renderer, Sprite Manager, Asset Loader, Double Buffering, Video driver integration.

**Deliverables:**
- Working double-buffer `renderer.c` with `blit_sprite()`, transparent pixel support.
- `animated_sprite_t` with frame cycling.
- All XPM assets loaded and accessible via `assets.c`.
- Trajectory preview drawing.
- Explosion animation system.

**Secondary support:** Help Member D with HUD rendering.

---

### Member B — "Physics & Collision Lead"

**Primary:** Physics engine, Projectile, Collision, Terrain destruction, Weapon system.

**Deliverables:**
- `projectile_tick()` with parabolic physics + wind.
- AABB + pixel-perfect collision against terrain and worms.
- `terrain_destroy(x, y, radius)` zeroing terrain bitmask.
- Weapon registry (at least Bazooka + one extra: grenade or airstrike).

**Secondary support:** Help Member C with game logic calls into physics.

---

### Member C — "Game Logic & State Machine Lead"

**Primary:** State machine, Game context, Turn management, Worm entity, AI stub.

**Deliverables:**
- Full state machine with all transitions implemented.
- `worm_t` ADT: movement, damage, death detection.
- Turn timer logic (30 s countdown → forced fire / turn skip).
- Simple AI: pick random angle + power when CPU turn.
- Wind generation (random seed from RTC).

**Secondary support:** Help Member D wire up input to game events.

---

### Member D — "Input, HUD & Serial Lead"

**Primary:** Keyboard driver, Mouse driver, Input handler, HUD, Menu, Serial Port (extra).

**Deliverables:**
- Keyboard scancode → `game_event_t` translation; key-hold detection.
- Mouse event → cursor position + button state.
- Fully mouse-driven menus with hover + click feedback.
- HUD: health bars, turn timer display, wind bar, weapon icon, RTC clock.
- Weapon selection panel (mouse).
- Serial port protocol and 2-player networked mode.

**Secondary support:** Help Member A with cursor sprite rendering order.

---

### Shared / All Members

- **RTC integration** (small, split evenly).
- **XPM sprite creation** (each member draws assets for their entities).
- **Code review** (every PR reviewed by at least one other member).
- **Report sections** (each member writes their own device/module section).
- **Demo video** (recorded together).

---

## 11. Sprint Plan & Milestones

> Working in ~1-week sprints. Project start assumed after proposal submission (April 24).

| Sprint | Dates | Goals & Modules | Files Authored / Modified (Parallel Work) | Owner(s) |
|---|---|---|---|---|
| **0 · Kickoff** | Apr 24–27 | Repository setup, Makefile, clean `proj.c` | `Makefile`, `proj.c`, `config.h` | All |
| **1 · Foundation** | Apr 28–May 4 | Video double-buffering, input stubs, state skeleton. | **A:** `video.c/h`, `renderer.c/h`<br>**C:** `state_machine.c/h`<br>**D:** `keyboard.c/h`, `mouse.c/h`, `timer.c/h` | A, C, D |
| **2 · Entities** | May 5–11 | Sprite rendering, basic menus, worms, event queue. | **A:** `assets.c/h`, `sprite.c/h`<br>**B:** `terrain.c/h` (initial)<br>**C:** `event_queue.c/h`, `game.c/h`, `worm.c/h`<br>**D:** `menu.c/h`, `input.c/h` | A, B, C, D |
| **3 · Physics** | May 12–18 | Gravity, parabolas, AABB collision, terrain. | **A:** `renderer.c` (trajectory update)<br>**B:** `physics.c/h`, `projectile.c/h`, `collision.c/h`<br>**C:** `state_machine.c` (Aim states)<br>**D:** `rtc.c/h` | A, B, C, D |
| **4 · Game Loop** | May 19–25 | Turns, health damage, win/loss states, HUD. | **B:** `weapon.c/h`, `terrain.c` (destruction)<br>**C:** `state_machine.c` (Turns), `ai.c/h`<br>**D:** `hud.c/h` | B, C, D |
| **5 · Polish** | May 26–Jun 1 | Sprite animation, explosions, UART, bugs. | **A:** `sprite.c` (animations)<br>**C:** `ai.c` (refine)<br>**D:** `serial.c/h`<br>**All:** Bugfixes | All |
| **6 · Finalization**| Jun 2–5 | Report written; demo video recorded. | `report.pdf`, `demo.mp4` | All |

### Internal Soft Deadlines

- **May 4:** `proj_main_loop` compiles and runs without crash in Minix.
- **May 11:** Both worms visible and controlled by keyboard/mouse.
- **May 18:** Full physics simulation + terrain destruction working.
- **May 25:** Complete game loop playable end-to-end (even if rough).
- **Jun 1:** Feature freeze — only bug fixes after this point.
- **Jun 3:** Report first draft reviewed by all.
- **Jun 4:** Demo video recorded and committed.

---

## 12. Git Workflow

### Branch Strategy

```
main          ← protected, only tagged releases
  └── develop ← integration branch; all features merge here
        ├── feat/renderer-double-buffer    (Member A)
        ├── feat/physics-projectile        (Member B)
        ├── feat/state-machine             (Member C)
        ├── feat/mouse-hud                 (Member D)
        └── fix/...
```

### Commit Convention

```
<type>(<scope>): <short description>

Types: feat | fix | refactor | docs | test | chore
Examples:
  feat(renderer): implement double buffer with memcpy commit
  fix(collision): correct bounding box off-by-one in x-axis
  docs(worm): add Doxygen comments to worm_t methods
  test(physics): add projectile trajectory unit test
```

### Pull Request Rules

1. Branch off `develop`, not `main`.
2. PR title follows commit convention.
3. At least **one approval** from another member before merge.
4. All `make` warnings treated as errors — no PR with new warnings.
5. No PR > 400 lines changed (split into smaller PRs if needed).

### Tags

- `v0.1-alpha` after Sprint 2 (basic entities working).
- `v0.5-beta` after Sprint 4 (full game loop).
- `v1.0` final submission.

---

## 13. Grading Checklist

| Criterion | Weight | Our Plan |
|---|---|---|
| Individual lab progress | 10% | Each member attends and completes their labs; professor tracks individually |
| RTC | 5% | Display real time in HUD; seed RNG; update each second |
| Timer | 5% | 60 Hz main loop; turn countdown; animation timing |
| Keyboard | 10% | Move, aim, fire, pause; hold vs tap; scancode translation |
| Mouse | 10% | Software cursor; menu hover+click; weapon panel selection |
| Graphics Card | 20% | Double buffer; painter's algo; animated sprites; transparency; terrain rendering |
| Code structure | 10% | OOP-in-C ADTs; Doxygen; Makefile; no global state leakage |
| Demo + Discussion | 20% | Full game demo; each member explains their modules |
| Serial Port (extra) | +10% | 2-player networked mode over UART |
| Report + Video | 10% | 5-page report with architecture diagram; 5-min demo video |

### Code Quality Non-Negotiables

- `static` on all private functions.
- Opaque structs for all major ADTs.
- Every `malloc` checked for NULL.
- Every driver interface abstracted — no device calls from game logic.
- No magic numbers — use named constants (`#define` or `enum`).
- Doxygen comment on every public function.

---

## 14. Technical Risks & Mitigations

| Risk | Probability | Impact | Mitigation |
|---|---|---|---|
| Minix memory limits — terrain bitmask too large | Medium | High | Use `uint8_t` bitmask (1 bit per pixel via bitfields) or reduce resolution |
| Frame rate too slow for double-buffer memcpy | Low | Medium | Profile early (Sprint 1); reduce resolution or simplify terrain if needed |
| XPM sprites too large / slow to load | Low | Low | Cache all XPMs at startup in `assets_init()`; never load mid-game |
| Keyboard + Mouse interrupt conflicts | Medium | High | Test in Sprint 1; use the event queue to decouple ISR from logic |
| Collision pixel-perfect too slow | Medium | Medium | AABB gate first; pixel-perfect only if AABB passes |
| Serial port framing errors | Medium | Low (extra only) | Add checksum byte; implement simple retry protocol |
| Team coordination / merge conflicts | Medium | Medium | Small PRs; clear ownership; daily 5-min sync on group chat |
| Running out of time | High | High | Feature freeze Jun 1; AI and serial are optional — core game first |

---

## 15. Report Outline

*(Max 5 pages — follow exactly)*

### Page 1 — Introduction
- What is Worms (MS-DOS simplified)?
- Team members and individual roles.
- Summary of what was achieved.

### Page 2 — Architecture
- Layer diagram (Application → Engine → Drivers).
- State machine diagram.
- Short description of each layer.

### Page 3 — Devices
- One paragraph per device: what we use it for, how it integrates, any advanced techniques (double buffering, pixel-perfect collision, etc.).

### Page 4 — Differentiating Features
- Double-buffered renderer with painter's algorithm.
- Pixel-accurate terrain destruction.
- Parabolic physics with live trajectory preview.
- Real-time RTC clock in HUD.
- Serial port 2-player mode *(if implemented)*.
- OOP-in-C architecture with opaque ADTs.

### Page 5 — Conclusions
- What worked well.
- What was hardest.
- What we would do differently.
- Individual contributions table.

---

## Quick Reference — Key Constants

```c
// graphics
#define SCREEN_W          1024
#define SCREEN_H          768
#define BITS_PER_PIXEL    16
#define FPS               60
#define TICKS_PER_FRAME   1     // timer fires at FPS Hz

// game
#define TURN_DURATION_SEC 30
#define GRAVITY           9.8f  // pixels/s² (tune to feel right)
#define WIND_MAX          3.0f
#define WORM_MAX_HP       100
#define EXPLOSION_RADIUS  40    // pixels

// rendering
#define TRANSPARENT_KEY   0x00000000
#define TRAJECTORY_STEPS  120
#define TRAJECTORY_DOT_GAP 4
```

---

*Plan authored by the team · Last updated April 2026 · Version 1.0*

## 16. Lab Migration & Template Usage (Fábio Sá's Guidelines)

### 16.1. Necessary Changes to Lab Files (e.g., lab4)
* **Delete `labX.c` files:** All high-level files like `lab4.c` must be deleted. The main entry point for the project will exclusively be `proj.c` via `proj_main_loop()`.
* **Clean up Mask Passing (`subscribe_int`):** Hardware initialization functions should not receive `bit_no` as an argument. Inside the device's `.c` file (e.g., `mouse.c`), store the `hook_id` as a `static` variable and have the function directly return the calculated bitmask.
* **New Mouse Struct (`MouseInfo`):** Instead of sending the heavy `struct packet` from the LCF framework to the rest of the game, create a simpler, utility-focused struct in `mouse.h` containing only `x`, `y`, `left_click`, and `right_click`.

### 16.2. What to Reuse from the Professor's Template
* **Central `config.h`:** The template uses a `config.h` to avoid spreading "magic numbers" throughout the code. Adopt this idea and centrally define constants like `GAME_FREQUENCY 60`, `VIDEO_MODE 0x115`, `DOUBLE_BUFFER 1`, and `TRANSPARENT_KEY 0x00000000`.
* **Safe Sprite Management (`sprite.c` and `sprite.h`):** Reuse the base functions `create_sprite_xpm()` and the indispensable `destroy_sprite()` (which frees the color map and the sprite pointer itself using a double `free()`). This prevents memory leaks when destroying worms and explosions.
* **Expanding `vbe.h`:** Add useful color constants (e.g., `#define COLOR_WHITE 0xFFFFFF`) directly to your `vbe.h`. 
* **`Makefile` (Optimization Flag -O2):** It is mandatory to copy the `Makefile` from the template to enable: `CFLAGS += -pedantic -D_LCOM_OPTIMIZED_ -O2`. Without `-O2`, projectile physics and double buffering on a large screen will cause Minix to lag and drastically drop the FPS!
* **Safe Debugging (`LCF Debug`):** Follow the recommendation to use `lcf_trace_calls()` and `lcf_log_output()` in the startup function instead of raw `printf`. Printing in graphics mode corrupts the VBE and fills the top of the screen with text. This way, logs are safely written to `output.txt`.