# Swarm Shooter (C + SDL2)

A fixed-screen arcade shooter written in C11 with SDL2.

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
- Menu with the controls, three settings, the top 10 scores and a fading start prompt
- Settings: difficulty (enemy lives: Easy 1 everywhere, Normal 2 in the top row, Hard 3 in the
  top row and 2 elsewhere), enemy speed (Slow, Normal, Fast) and starting lives (1 to 5)
- Score, wave and lives on screen during play, with one ship icon per life
- Pixel-art sprites loaded from PNG files with SDL2_image: three enemy kinds with two animation
  frames each, the ship, the bonus ship, a burst when an enemy or the ship is destroyed, and
  key pictures in the menu
- Game over screen with the final score. A score that reaches the top 10 asks for a name of up
  to 7 letters and digits; an empty name is stored as `PLAYER`
- High scores are saved in `highscores.txt` next to the program, one `score name` per line. A
  missing, empty or damaged file is not an error: unreadable lines are skipped
- `--smoke N` runs N ticks with scripted input, for memory checks without a display

## Controls

| Key | Menu | Game | Game over |
|---|---|---|---|
| Space | start | fire (can be held) | back to the menu |
| Left, Right | change the selected setting | move the ship | - |
| Up, Down | select a setting | - | - |
| Letters, digits, Backspace | - | - | type the name |
| Enter | - | - | save the score |
| Esc | quit | back to the menu | back to the menu without saving |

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
- `src/highscore.c`, `src/highscore.h`: load, insert and save the score table. Plain C file
  I/O with no SDL. Saving writes a temporary file first and renames it, so a failed write
  cannot destroy the old scores
- `src/assets.c`, `src/assets.h`: loads the sprites and the font and owns them, together with
  every text texture. Sprites are white and are tinted when drawn, so all colours stay in
  `config.h`
- `tools/make_sprites.py`: draws the sprite PNGs from text patterns. Only needed to change the
  art: `python3 tools/make_sprites.py assets/sprites`
- `src/ui.c`, `src/ui.h`: menu, HUD and game over text. `text_draw` is the only function that
  renders text, and it keeps the texture until the string changes
- `src/enemy.c`, `src/enemy.h`: the swarm (one shared position plus a grid of lives), who drops
  the next bomb, and the bonus ship

The ship, the projectiles and the swarm do not know about each other or about `Game`. `game.c`
asks the ship and the swarm whether they fired, puts the projectile into the pool, and checks
every collision in one place (`resolve_hits`).

The `assets` folder is copied next to the program on every build and found through `SDL_GetBasePath()`,
so the game starts from any working directory.

## Credits

- Font: Press Start 2P, SIL Open Font License (`assets/OFL.txt`)
- Sprites: drawn for this project by `tools/make_sprites.py`, nothing downloaded
