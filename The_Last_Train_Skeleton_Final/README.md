# The Last Train

CS-1002: Programming Fundamentals (AI & DS) - Semester Project

The Last Train is a deterministic, procedural C++17 console game set in a five-floor building. The player explores 20 rooms, manages Energy and Time, collects tools and clues, rescues a passenger and a cat, restores Lift 2, unlocks the train cabinet, and prepares for departure.

## Requirements Coverage

- Five floors and 20 uniquely addressed rooms (F1-R1 through F5-R4)
- Text/ASCII building map, room entities, and player location
- Primitive state variables, 1D/2D/3D char arrays, and parallel objective arrays
- Modular C++ functions and headers
- Movement through doors, windows, stairs, lifts, and locked doors
- Master Key, lift, rescue, fuse, inventory, clue, and cabinet prerequisites
- Energy and Time costs, bonuses, clamps, and mission win/loss checks
- 520-point maximum score model
- Room inspection, item collection, item use, save, load, and quit commands
- ASCII dashboard, room details, inventory, objectives, and building visualization
- Input and boundary validation
- Save state serialization and final game summary report
- Deterministic, reproducible command execution
- Required documentation, diagrams, build instructions, and presentation artifacts

## Project Structure

```text
include/
  config.h
  state.h
  level.h
  simulator.h
  physics.h
  switches.h
  logger.h
  util.h
  viewer_iface.h
src/core/
  main_core.cpp
  level.cpp
  simulator.cpp
  physics.cpp
  switches.cpp
  logger.cpp
  util.cpp
  viewer_iface_core.cpp
data/
  building.txt
  initial-state.txt
  test-input.txt
  test-input-movement.txt
docs/
  architecture.jpg
  Project_Diagram.jpg
  flowchart.png
  consoleUI.png
out/
  savegame.txt
  game_summary.txt
```

## Build

Run from the project root:

```bash
mkdir -p out
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
```

CMake is also available:

```bash
cmake -S . -B build
cmake --build build
./build/last_train
```

## Run

```bash
./last_train
```

Enter a valid starting room when prompted, for example:

```text
1 1
```

## Command Guide

| Command | Syntax | Purpose |
|---|---|---|
| Move | `move FLOOR ROOM` | Move to a valid connected room |
| Inspect | `inspect` | Display entities in the current room |
| Collect | `collect SYMBOL` | Pick up an entity shown by inspection |
| Use | `use SYMBOL` | Use an inventory item or puzzle tool |
| Unlock | `unlock 427` | Unlock the cabinet after discovering all clues |
| Board | `board` | Prepare and board the train |
| Save | `save` | Save the current state to `out/savegame.txt` |
| Load | `load` | Restore the saved state from `out/savegame.txt` |
| Quit | `quit` | End the session and write `out/game_summary.txt` |

Examples:

```text
move 1 2
inspect
collect <
use %
unlock 427
board
save
load
quit
```

## Entity Symbols

| Symbol | Entity | Room |
|---|---|---|
| `<` | Master Key | F1-R2 |
| `)` | Energy Pack | F1-R4 |
| `\` | Emergency Toolkit | F2-R3 |
| `4` | Clue Digit 4 | F3-R2 |
| `*` | Fuse | F3-R2 |
| `~` | Cat | F3-R3 |
| `;` | Control Panel | F3-R4 |
| `(` | Lift Pass | F3-R4 |
| `!` | Passenger | F4-R1 |
| `%` | Medical Kit | F4-R2 |
| `$` | Emergency Access Card | F4-R2 |
| `2` | Clue Digit 2 | F4-R3 |
| `7` | Clue Digit 7 | F5-R1 |
| `^` | Cabinet / Train Key | F5-R1 |
| `@` | Cat Carrier | F5-R3 |
| `&` | Observation Token | F5-R4 |

## Mission Rules

### Navigation

- Ordinary door/stair movement: **-2 Energy, -1 Time**
- Window traversal: **-3 Energy, -2 Time**
- Lift journey: **-4 Energy, -3 Time**
- Room inspection: **-1 Energy, -1 Time**
- Item pickup: **-1 Energy, -1 Time**
- Item use/puzzle action: **-1 Energy, -1 Time**
- Invalid/rejected actions consume no resources

The Master Key is required for the locked door at F3-R1/F3-R2. Lift 1 connects F1-R2/F1-R3 to F2-R2/F2-R3. Lift 2 normally requires the Fuse and Lift Pass.

### Resources

- Energy and Time are clamped between 0 and 100
- Energy Packs restore 25 Energy
- The Emergency Toolkit restores 15 Energy
- The Observation Token restores 15 Time
- Energy or Time reaching zero before mission victory ends the game as a defeat

### Objectives

1. Collect the Master Key
2. Inspect F3-R2 and find clue digit 4
3. Inspect F4-R3 and find clue digit 2
4. Inspect F5-R1 and find clue digit 7
5. Unlock the cabinet with code `427`
6. Collect the Train Key
7. Collect and install the Fuse at F3-R4
8. Collect the Lift Pass
9. Rescue the passenger using the Medical Kit
10. Collect the Cat Carrier and secure the cat
11. Prepare the train at F5-R2
12. Board the train

## Scoring

| Objective | Points |
|---|---:|
| Master Key | 10 |
| Each clue digit (3 total) | 30 |
| Cabinet unlocked | 30 |
| Train Key | 10 |
| Passenger rescued | 100 |
| Cat secured | 100 |
| Fuse installed | 20 |
| Lift Pass collected | 20 |
| Train prepared and boarded | 100 |
| Mission victory bonus | 100 |
| **Maximum** | **520** |

## Persistence

The `save` command serializes the location, resources, inventory, emergency trips, objective flags, and remaining entities to `out/savegame.txt`.

The `load` command restores those values from `out/savegame.txt`. At startup, enter any valid starting room when prompted, then use `load` to resume the saved state.

The game writes `out/game_summary.txt` when the session ends. It contains the final result, score, remaining resources, and every objective's status.

The application exits only through `quit`, mission victory, or mission defeat.

## Deterministic Testing

The command sequence in `data/test-input.txt` provides a simple reproducible run:

```bash
mkdir -p out
./last_train < data/test-input.txt
```

To verify repeated runs:

```bash
./last_train < data/test-input.txt > run1.txt
./last_train < data/test-input.txt > run2.txt
cmp run1.txt run2.txt
```

The `out/savegame.txt` and `out/game_summary.txt` files are text files and can be inspected after each run. Identical command input and unchanged initial files should produce identical state transitions.

## Safety and Validation

The implementation validates:

- File opening for the building map and initial state
- Array dimensions and entity counts
- Starting floor and room values
- Movement targets and connectivity
- Inventory capacity
- Missing or invalid collected symbols
- Puzzle prerequisites
- Resource and Time bounds
- Save/load numeric ranges

Invalid actions provide console feedback and do not consume resources.

## Design Documentation

- `docs/architecture.jpg` - subsystem and data-flow architecture
- `docs/Project_Diagram.jpg` - project diagram for submission
- `docs/flowchart.png` - player action and mission flowchart
- `docs/consoleUI.png` - representative console dashboard and command interface

## Required Submission Package

Before submission:

1. Commit all source, header, data, documentation, and output files.
2. Create release tag `v1.0.{RollNo}` on the submitted commit.
3. Add at least one completed sample run under `out/`.
4. Include a presentation named `TheLastTrain-{RollNo1}-{RollNo2}.pptx`.
5. Share the public GitHub repository link on GCR.
6. Submit a ZIP named `TheLastTrain-{RollNo1}-{RollNo2}.zip`.
7. Reproduce the demo live and explain:
   - ASCII parsing
   - 1D/2D/3D arrays
   - pointers and function parameters
   - state transitions
   - movement and puzzle constraints
   - save and summary file I/O
   - determinism
