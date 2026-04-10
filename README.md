 # 🌸 lily58 Split-KB w/ Dual Rotary Encoders

A feature-rich QMK keymap, and useful configs, for the **Lily58 split keyboard** running on an RP2040 microcontroller. <br/>
This is my personal setup which I use across multiple OS's for gaming and development, complete with some dev-specific QoL configs <br/>
This keyboard was my introduction to QMK, split-keyboards, dual OLED's, and rotary encoders (alongside custom designing + printing mounts for them)<br/>

Mostly here so I don't lose my configs and keymaps

![lily58-split-rotary keyboard](./keyboard.jpg)

---

## Hardware

### Keyboard
[**Ergomech Lily58 Sandwich**](https://ergomech.store/shop/lily58-sandwich-style-10#attr=44,46,45,52,1043,1010) — a sandwich-style Lily58 kit with an RP2040-based controller. Flashed using QMK's `CONVERT_TO=rp2040_ce` conversion flag to use the UF2 drag-to-flash bootloader.

### Rotary Encoders
Two rotary encoders with **custom 3D-printed top mounts** — one on each half. The encoder placement and layer-aware mapping was heavily inspired by [this video by Joe Scotto](https://www.youtube.com/watch?v=2YKcasiAyxs), which does an excellent job showing how to cut, wire, and configure rotary encoders for QMK - I simply adapted it 2X.

The 3D-printed mounts I designed specifically for this keyboard with it's top-case layout. It's probably not applicable to all lily58 kb's, but it worked for me.
It should work with all standard EC11 rotary encoders; simply add a nut to the underside of the mount to keep in place.

I originally wanted to implement a trackpad like this [reddit user did](https://www.reddit.com/r/olkb/comments/1bkikow/lily58_with_cirque_trackpad_and_096_inch_vertical/), but found the size, placement, and use case fairly limited. I also burned a solenoid in trying to solder it on so /shrug 

### Print Files

| File | Description |
|---|---|
| [`stls/ec11-v4.stl`](./stls/ec11-v4.stl) | EC11 rotary encoder top mount — v4 |

Standard PLA or PETG works fine. No supports needed.

---

## Features at a Glance

| Feature | Detail |
|---|---|
| **Layers** | QWERTY · LOWER · RAISE · ADJUST (SYMB + CONFIG) |
| **Encoders** | Layer-aware — different function on each of the 4 layers |
| **OS Detection** | Auto-detects Windows / macOS / Linux at USB connect |
| **KVM / Synergy override** | Manual OS force keys for multi-machine setups |
| **Bongocat** | WPM-reactive animation on the right (slave) OLED |
| **Tap Dance ESC** | Single tap = ESC, double-tap = Ctrl+C |
| **Caps Lock indicator** | OLED shows `CAPS ON` when active |
| **Programming symbols** | Digraph macros (`=>`, `->`, `!=`, `::`, etc.) on ADJUST layer |
| **Dynamic Macros** | Record and replay keystroke sequences on the fly |
| **Sticky Alt-Tab** | OS-aware modifier that holds until you stop tabbing |

---

## Layers

### QWERTY (Base)

```
┌─────┬─────┬─────┬─────┬─────┬─────┐         ┌─────┬─────┬─────┬─────┬─────┬─────┐
│ESC/^│  1  │  2  │  3  │  4  │  5  │         │  6  │  7  │  8  │  9  │  0  │  `  │
├─────┼─────┼─────┼─────┼─────┼─────┤         ├─────┼─────┼─────┼─────┼─────┼─────┤
│ Tab │  Q  │  W  │  E  │  R  │  T  │         │  Y  │  U  │  I  │  O  │  P  │  -  │
├─────┼─────┼─────┼─────┼─────┼─────┤         ├─────┼─────┼─────┼─────┼─────┼─────┤
│LCTL │  A  │  S  │  D  │  F  │  G  │         │  H  │  J  │  K  │  L  │  ;  │  '  │
├─────┼─────┼─────┼─────┼─────┼─────┼─────┐ ┌─┼─────┼─────┼─────┼─────┼─────┼─────┤
│LSFT │  Z  │  X  │  C  │  V  │  B  │ALTB │ │MUTE│  N  │  M  │  ,  │  .  │  /  │RSFT │
└─────┴─────┴─────┼─────┼─────┼─────┼─────┘ └─┼─────┼─────┼─────┼─────┴─────┴─────┘
                  │LAlt │LGUI │LOWR │SPC        │ENT  │RASE │BSPC │RGUI │
                  └─────┴─────┴─────┘           └─────┴─────┴─────┘
```

`ESC/^C` — single tap = ESC, double-tap = Ctrl+C (great for cancelling terminal processes mid-sentence)  
`ALTB` — sticky Alt-Tab; holds the modifier open until you stop pressing, then releases after 600ms

### LOWER (Symbols & F-keys)

```
┌─────┬─────┬─────┬─────┬─────┬─────┐         ┌─────┬─────┬─────┬─────┬─────┬─────┐
│CAPS │     │     │     │     │     │         │     │     │     │  [  │  ]  │     │
├─────┼─────┼─────┼─────┼─────┼─────┤         ├─────┼─────┼─────┼─────┼─────┼─────┤
│ F1  │ F2  │ F3  │ F4  │ F5  │ F6  │         │ F7  │ F8  │ F9  │ F10 │ F11 │ F12 │
├─────┼─────┼─────┼─────┼─────┼─────┤         ├─────┼─────┼─────┼─────┼─────┼─────┤
│  `  │  !  │  @  │  #  │  $  │  %  │         │  ^  │  &  │  *  │  (  │  )  │  ~  │
├─────┼─────┼─────┼─────┼─────┼─────┼─────┐ ┌─┼─────┼─────┼─────┼─────┼─────┼─────┤
│     │     │     │     │     │     │     │ │  │     │  _  │  +  │  {  │  }  │  |  │
└─────┴─────┴─────┼─────┼─────┼─────┼─────┘ └─┼─────┼─────┼─────┼─────┴─────┴─────┘
                  │     │     │LOWR │           │     │     │     │
                  └─────┴─────┴─────┘           └─────┴─────┴─────┘
```

`CAPS` (top-left) — Caps Lock toggle. Also shows on the OLED.

### RAISE (Navigation & F-keys)

```
┌─────┬─────┬─────┬─────┬─────┬─────┐         ┌─────┬─────┬─────┬─────┬─────┬─────┐
│     │     │     │     │     │     │         │     │     │     │  {  │  }  │     │
├─────┼─────┼─────┼─────┼─────┼─────┤         ├─────┼─────┼─────┼─────┼─────┼─────┤
│  `  │  1  │  2  │  3  │  4  │  5  │         │  6  │  7  │  8  │  9  │  0  │     │
├─────┼─────┼─────┼─────┼─────┼─────┤         ├─────┼─────┼─────┼─────┼─────┼─────┤
│ F1  │ F2  │ F3  │ F4  │ F5  │ F6  │         │     │ ←   │ ↓   │ ↑   │ →   │     │
├─────┼─────┼─────┼─────┼─────┼─────┼─────┐ ┌─┼─────┼─────┼─────┼─────┼─────┼─────┤
│ F7  │ F8  │ F9  │ F10 │ F11 │ F12 │     │ │  │  +  │  -  │  =  │  [  │  ]  │  \  │
└─────┴─────┴─────┼─────┼─────┼─────┼─────┘ └─┼─────┼─────┼─────┼─────┴─────┴─────┘
                  │     │     │     │           │     │RASE │     │
                  └─────┴─────┴─────┘           └─────┴─────┴─────┘
```

### ADJUST — Symbols + Config (LOWER + RAISE)

This is where I've been adding development and programming specific symbols and macros.
I change this up all the time depending on what / what language i'm working on/in.
I'm actually using a more specific fish/zsh shell macro layout these days but I'm not going to upload that.
Do whatever you want; if you code these are probably handy in many languages.

```
┌─────┬─────┬─────┬─────┬─────┬─────┐         ┌─────┬─────┬─────┬─────┬─────┬─────┐
│BOOT │     │     │     │     │     │         │     │     │     │     │     │     │
├─────┼─────┼─────┼─────┼─────┼─────┤         ├─────┼─────┼─────┼─────┼─────┼─────┤
│CAPS │ =>  │ ->  │ !=  │ ==  │ ::  │         │     │DM_R │DM_P │DM_S │     │     │
├─────┼─────┼─────┼─────┼─────┼─────┤         ├─────┼─────┼─────┼─────┼─────┼─────┤
│     │ &&  │ ||  │ >=  │ <=  │ |>  │         │     │ WIN │ MAC │ LNX │AUTO │     │
├─────┼─────┼─────┼─────┼─────┼─────┼─────┐ ┌─┼─────┼─────┼─────┼─────┼─────┼─────┤
│     │ ... │ ??  │ ?.  │ //  │     │     │ │  │     │     │     │     │     │     │
└─────┴─────┴─────┼─────┼─────┼─────┼─────┘ └─┼─────┼─────┼─────┼─────┴─────┴─────┘
                  │     │     │LOWR │           │     │RASE │     │
                  └─────┴─────┴─────┘           └─────┴─────┴─────┘
```

See the [Programming Layer](#programming-layer--adjust) and [OS Detection](#os-detection--kvm--synergy) sections below for full details.

---

## Rotary Encoders

Each encoder is **layer-aware** — the same physical knob does something completely different depending on which layer is active. 
This idea came directly from [Joe Scotto's encoder video](https://www.youtube.com/watch?v=2YKcasiAyxs), which makes a compelling case for treating encoders as contextual tools rather than glorified volume knobs.

| Layer | Left Encoder | Right Encoder |
|---|---|---|
| **QWERTY** | Scroll (↑ / ↓) | Volume (up / down) |
| **LOWER** | Page (PgUp / PgDn) | Media (prev / next) |
| **RAISE** | Brightness (up / down) | Arrow keys (← / →) |
| **ADJUST** | Undo / Redo* | Zoom out / in* |

\* OS-aware: uses Cmd on macOS, Ctrl on Windows/Linux

### 3D-Printed Mounts

The encoders sit in custom-designed top mounts that integrate flush with the case, keeping the overall profile clean. STL files are included in the [`/stls`](./stls/) directory.


---

## OS Detection & KVM / Synergy

### Auto-Detection

QMK's `OS_DETECTION` feature fires when the keyboard enumerates over USB, reading OS-specific descriptor requests to identify the host. This means the keyboard knows — within about 250ms of plugging in — whether it's talking to Windows, macOS, or Linux.

This drives several behaviours:
- **Sticky Alt-Tab** (`ALTB` key): uses `Alt` on Windows/Linux, `Cmd` on macOS
- **ADJUST encoder undo/redo**: uses `Ctrl+Z`/`Ctrl+Y` on Windows/Linux, `Cmd+Z`/`Cmd+Shift+Z` on macOS
- **ADJUST encoder zoom**: uses `Ctrl`+`=`/`-` on Windows/Linux, `Cmd`+`=`/`-` on macOS

### The KVM / Synergy Problem

Running a KVM switch or [Synergy](https://symless.com/synergy) breaks OS detection in a subtle way:

- **KVM:** The keyboard re-enumerates on every switch, so detection re-fires and usually works — but there's a brief window where the OS is wrong.
- **Synergy:** The keyboard is always physically connected to the *host* machine. When Synergy moves your cursor to a different computer, the keyboard still thinks it's talking to the host OS, not the OS your cursor is on.

### The Fix: Manual OS Override Keys

The ADJUST layer has four keys on the right home row for this:

| Key | Action |
|---|---|
| `WIN` | Force Windows modifier behaviour |
| `MAC` | Force macOS modifier behaviour |
| `LNX` | Force Linux modifier behaviour |
| `AUTO` | Return to auto-detect |

When overridden, the OLED shows a `[!]` badge next to the OS name so you can see at a glance that you've manually locked it. **The override resets when the keyboard is unplugged.**

**Workflow with Synergy:** When you move to a macOS machine via Synergy, hit `ADJUST + K` (MAC). All OS-aware shortcuts now use Cmd. When you switch back to your Windows host, hit `ADJUST + L` (AUTO) or `ADJUST + J` (WIN).

---

## Programming Layer — ADJUST

The entire left side of the ADJUST layer is dedicated to programming digraphs. These are single keypresses that output two-character sequences, keeping common operators fast to type without leaving home position.

### Symbol Digraphs (Left Hand)

Positions mirror the QWERTY layout so muscle memory transfers naturally:

| Position | Output | Common use |
|---|---|---|
| Q | `=>` | JS/TS fat arrow, Rust closures |
| W | `->` | C/Rust/PHP pointer/return arrow |
| E | `!=` | Not equal |
| R | `==` | Equality check |
| T | `::` | C++/Rust scope, Ruby method |
| A | `&&` | Logical AND |
| S | `\|\|` | Logical OR |
| D | `>=` | Greater than or equal |
| F | `<=` | Less than or equal |
| G | `\|>` | Pipe operator (Elixir, F#, shell) |
| Z | `...` | Spread/rest (JS/TS), Rust ranges |
| X | `??` | Null coalescing (JS/C#) |
| C | `?.` | Optional chaining (JS/TS) |
| V | `//` | Line comment |

### Dynamic Macros (Right Hand)

| Key | Action |
|---|---|
| `DM_R` | Start recording macro |
| `DM_P` | Play back macro |
| `DM_S` | Stop recording |

Record any sequence of keystrokes and replay it on demand — useful for repetitive refactoring, boilerplate, or repeated terminal commands. Macros are RAM-only and reset on unplug.

### BOOT Key

`ADJUST + top-left` (where ESC normally lives) sends the keyboard into bootloader mode which is way easier than hitting the stupid boot/reset buttons all the time to flash firmware.

---

## OLED Displays

**Left (master):**
```
Layer: QWERTY
WPM: 74
CAPS ON          ← only visible when Caps Lock is active
OS: Windows      ← shows [!] when manually overridden
```

**Right (slave):**
A WPM-reactive bongocat animation. Idle at low WPM, typing animation scales speed with your actual words per minute.

---

## Build & Flash

### Requirements
- [QMK Firmware](https://docs.qmk.fm/) (tested on v0.28.x)
- [QMK MSYS](https://msys.qmk.fm/) (Windows) or standard QMK toolchain (Mac/Linux)

### Install

1. Clone or download this repo
2. Copy the keymap folder into your QMK installation:
   ```
   qmk_firmware/keyboards/lily58/keymaps/lily58custom/
   ```
3. Place `bongocat.c` and `bongocat.h` in the keymap root. The `layer_state_reader.c` dependency is already part of the lily58 keyboard directory in QMK.

### Compile

```bash
qmk compile -kb lily58/light -km lily58custom -e CONVERT_TO=rp2040_ce
```

### Flash

Hold the **BOOT** button while plugging in the keyboard half, or double tap it / hit reset depending on your qmk / firmware version (You probably already know)

```bash
qmk flash -kb lily58/light -km lily58custom -e CONVERT_TO=rp2040_ce
```

Flash **both halves** — left side first (master), then right side (slave). After the first flash, you can also enter bootloader from the keyboard itself via `ADJUST + ESC` (the `QK_BOOT` key on the ADJUST layer).

---

## Shoutouts

- [Joe Scotto](https://www.youtube.com/@joe_scotto) — encoder layer mapping inspiration
- [Ergomech](https://ergomech.store) — the Lily58 sandwich kit
- [QMK Firmware](https://qmk.fm) — the whole thing runs on this
- bongocat animation adapted from the QMK community

---
