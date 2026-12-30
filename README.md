# Swarm Shooter (C + SDL2)

A fixed-screen arcade shooter written in C11 with SDL2. Work in progress: this is milestone 4.

## Features

- 992x800 window, drawn on a 248x200 logical canvas with sharp pixel scaling
- State machine: menu (black background) and playing (dark blue background)
- Fixed 60 ticks per second game loop
- Player ship that moves left and right and stops at both screen edges
- Shots with a 0.4 s cooldown: holding Space fires at that rate, not every frame
- Ground line under the ship
- Swarm of 4 rows of 10 enemies that glides as one body, and at a screen edge turns around
  and drops lower. It speeds up as it shrinks, and walks further once its outer columns are gone
- Enemies have lives: the top row (white core) needs two hits, the others one
- Bombs fall from the lowest enemy of a random column. A hit costs a life, then a 1.5 s pause
- Points: 15 for the two lower rows, 25 for the second row, 40 for the top row
- A bonus ship crosses the top now and then for 60, 120 or 180 points
- Clearing the swarm starts a faster wave that begins lower; score and lives are kept
- Three shields built from one-pixel cells with 2 hit points each. Shots and bombs both chew
  ragged holes into them, worn cells turn dark, and later projectiles fly through open holes.
  Enemies that come down that far wipe the shield cells under them
- A bomb that reaches the ground line cuts a 3 px gap into it; the next bomb there falls through
- Game over at zero lives, or when the swarm reaches the ship's row
- Menu with the controls and a fading start prompt, score, wave and lives on screen during
  play, and a game over screen with the final score
- `--smoke N` runs N ticks with scripted input, for memory checks without a display

## Controls

| Key | Menu | Game | Game over |
|---|---|---|---|
| Space | start | fire (can be held) | back to the menu |
| Left, Right | - | move the ship | - |
| Esc | quit | back to the menu | back to the menu |

Closing the window quits from any state.

## Dependencies

C11 compiler, CMake 3.16+, SDL2, SDL2_image, SDL2_ttf. On Ubuntu, Debian or WSL:

```sh
sudo apt install build-essential cmake pkg-config libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev
```

## Build and run

```sh
cmake -S . -B build
cmake --build build
./build/swarm_shooter
```

## Checking memory

```sh
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug -DENABLE_ASAN=ON
cmake --build build-asan
./build-asan/swarm_shooter

cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug
valgrind --leak-check=full ./build-debug/swarm_shooter
```

## How it works

- `src/config.h`: every constant (sizes, timing, colours)
- `src/main.c`: SDL startup and shutdown, the fixed-timestep loop, smoke mode
- `src/game.c`, `src/game.h`: the `Game` struct and the state machine. Events, update and
  render each handle the states with a `switch`. Update never draws, render never changes state.
  It also remembers which keys are held, and passes the ship and the shots what they need.
- `src/player.c`, `src/player.h`: ship position, shot cooldown, lives and the respawn pause
- `src/bullet.c`, `src/bullet.h`: a fixed pool of 16 projectiles, no `malloc`. Player shots fly
  up and bombs fly down, so the direction tells them apart
- `src/shield.c`, `src/shield.h`: one shield as a grid of cell hit points, the splash damage
  and drawing
- `src/assets.c`, `src/assets.h`: loads the font and owns it, together with every text texture
- `src/ui.c`, `src/ui.h`: menu, HUD and game over text. `text_draw` is the only function that
  renders text, and it keeps the texture until the string changes
- `src/enemy.c`, `src/enemy.h`: the swarm (one shared position plus a grid of lives), who drops
  the next bomb, and the bonus ship

The ship, the projectiles and the swarm do not know about each other or about `Game`. `game.c`
asks the ship and the swarm whether they fired, puts the projectile into the pool, and checks
every collision in one place (`resolve_hits`).

The font is copied next to the program on every build and found through `SDL_GetBasePath()`,
so the game starts from any working directory.

## Credits

- Font: Press Start 2P, SIL Open Font License (`assets/OFL.txt`)
