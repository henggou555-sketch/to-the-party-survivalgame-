# to-the-party-survivalgame-
A survival game where you ascend floors, complete puzzles, and fight monsters.

Your family is having a party on the top floor of an old office building. Follow the arrow to the office, fight your way up 7 floors, solve the puzzle on each one, and get to the party.

## Run it
Build with the VS Code build task (raylib from Homebrew), then run `./main` from this folder so it can find the art and sounds.

## Controls
| Key | What it does |
| --- | --- |
| WASD or arrows | Move |
| Mouse | Aim and shoot (hold it down with the SMG, Machine Gun and Minigun) |
| R | Reload |
| E | Read notes, search, use switches and keypads |
| 1 to 5 | Change gun |
| F | Use a bandage |
| B | Shop |
| H | Buy a puzzle hint |
| M | Sound on or off |
| Esc | Pause |

## Where things are
| File | What is in it |
| --- | --- |
| `main.cpp` | Opens the window, reads the keys, runs the game loop |
| `game/types.h` | The structs and the gun list |
| `game/game.h` | Puts everything together: updating and drawing |
| `game/ground.h`, `game/outside.h` | The grass and dirt world, trees, cars and the office |
| `game/floors.h` | The 7 floors: walls, furniture, zombies, stairs and fades |
| `game/combat.h`, `game/movement.h` | Zombies, bullets, coins, and walking around walls |
| `game/shop.h`, `game/puzzles.h` | The shop, puzzles, notes and hints |
| `game/party.h`, `game/menus.h` | The ending, title screen and pause menu |
| `tools/` | Python scripts that draw the art and make the sounds. Change them and run them again to change the look |
