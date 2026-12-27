# Multiplayer Board Game Manager

A **C++17 console application** that manages clockwise player turns and dice-based eliminations using a manually implemented **circular singly linked list**. Developed for **COMP 2233 Data Structures**, Project #34, at Yaşar University.

Players register at a circular table, a six-sided die determines who is eliminated each round, and the final remaining player becomes the champion. This is a local turn-and-elimination simulation; it does not implement online multiplayer or a graphical board.

## What the project demonstrates

- **Data structures:** a circular list for active players and a separate linked list for chronological elimination history.
- **Pointer management:** `head`, `tail`, `current` and `previous` maintain the ring and support constant-time removal at the current position.
- **Resource ownership:** non-copyable owning classes, iterative cleanup and value copies in history.
- **State management:** setup, running and completed states, including pause/resume and reset.
- **Input handling:** complete-line integer parsing, invalid-input retries and player-name validation.
- **Performance analysis:** a reproducible benchmark with seven trials for populations from 10 to 100,000.

## Features

| Player management | Game flow | Analysis |
| --- | --- | --- |
| Add, remove and search players | Automatic or manual dice | Deterministic demonstration |
| Display the circular player order | Pause, resume and reset | Elimination history and champion |
| Generated, monotonic player IDs | Empty and single-player handling | CSV benchmark output |

## Build and run with Visual Studio

Requirements: Windows, Visual Studio with **Desktop development with C++**, the **MSVC v143** toolset and a compatible Windows SDK. The native project targets **C++17 / x64**.

1. Open `MultiplayerBoardGame.sln`.
2. Select **Release** and **x64**, then build the solution.
3. Run with **Ctrl+F5** to open the console menu.

The default executable is `build/x64/Release/board_game.exe`. The Visual Studio working directory is the repository root, so the existing `docs/` directory is available for benchmark output.

From a **Developer PowerShell for Visual Studio**, the equivalent commands are:

```powershell
msbuild .\MultiplayerBoardGame.sln /p:Configuration=Release /p:Platform=x64
.\build\x64\Release\board_game.exe
```

Command-line modes:

```powershell
# Run the fixed five-player example
.\build\x64\Release\board_game.exe --demo

# Run the benchmark and write a CSV
.\build\x64\Release\board_game.exe --benchmark docs/benchmark-local.csv
```

The benchmark's default CSV destination is `docs/benchmark_results.csv`. When choosing another destination, its parent directory must already exist. The supplied Visual Studio solution is the supported build entry point; no CMake configuration is included.

## Deterministic example

Registered players: **Ali, Ayse, Mehmet, Zeynep, Can**. Manual dice: **3, 2, 4, 1**.

| Round | Dice | Eliminated | Next starting player / survivor |
| --- | --- | --- | --- |
| 1 | 3 | Mehmet (#3) | Zeynep |
| 2 | 2 | Can (#5) | Ali |
| 3 | 4 | Ali (#1) | Ayse |
| 4 | 1 | Ayse (#2) | Zeynep |

```text
CHAMPION: Zeynep (#4)
```

[Full output captured from the original application](docs/demo-output.txt).

The current player counts as position 1. A roll of `d` advances `d - 1` links, eliminates the reached player and starts the next round at that player's successor. A valid `n`-player game therefore ends after `n - 1` eliminations. A single player wins immediately; an empty game cannot start.

## Design and complexity

| Component | Responsibility |
| --- | --- |
| `CircularLinkedList` | Own active players, maintain ring invariants and move/delete at the cursor |
| `EliminationHistory` | Own independent records of eliminated players |
| `GameManager` | Enforce game states and coordinate rounds, results and reset |
| `InputUtils` | Trim/validate names and parse bounded integer input |
| `Benchmark` | Measure construction and simulation time and export CSV |
| `main.cpp` | Original console menu and command-line modes |

With names bounded to 80 bytes and dice fixed to 1-6:

| Operation | Complexity |
| --- | --- |
| Append a player | O(1) |
| Search/remove by ID | O(n) |
| Eliminate current player with its predecessor | O(1) |
| Complete a game with verbose output disabled | O(n) time, O(n) total storage |
| Print all remaining players after every round | O(n²) output/traversal |

The `PointerAdvances` counter measures cursor movement only; the separate victim-preview traversal is not included in that counter. [The report](docs/project-report.pdf) explains the assumptions and trade-offs in detail.

## Verification and results

The original application was compiled in **Release x64 with MSVC v143** during publication preparation. **11 command-line checks passed**, covering the fixed demo, menu exit, empty/single-player games, invalid dice, pause/resume, automatic play, EOF, argument validation, player management and the five-size benchmark.

- [Verification details and limits](docs/verification.md)
- [Recorded benchmark CSV](docs/benchmark-results.csv)
- [Public copy of the original project report](docs/project-report.pdf)

Recorded times depend on the machine, compiler and runtime. They are illustrative measurements rather than guaranteed performance. Seeded random sequences can differ across standard-library implementations; the manual-dice example is the portable deterministic scenario.

## Repository layout

```text
include/                         Original C++ headers
src/                             Original C++ implementation and console menu
MultiplayerBoardGame.sln          Native Visual Studio solution
MultiplayerBoardGame.vcxproj      C++17 / x64 project configuration
MultiplayerBoardGame.vcxproj.filters
docs/                           Report, captured output and verification results
```

## Author and publication notes

**Ece Naz Dağhan** — COMP 2233 Data Structures, Yaşar University.

The implementation and console interface in `src/` and `include/` are preserved from the supplied project archive. Publication preparation adds this README, ignore rules and verification records. The solution/project GUID was renewed to remove a student-number-derived identifier; this does not change gameplay. The report is the supplied report with student-number occurrences redacted for public sharing, including its references.

The original report discloses AI assistance for implementation and documentation; that disclosure is retained. Visual Studio caches and build artifacts are excluded. There is no GUI, networking, persistence or production-service component, and no new interface screenshots have been added.
