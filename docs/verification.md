# Publication verification

## Build

The supplied `MultiplayerBoardGame.vcxproj` and `MultiplayerBoardGame.sln` both built successfully in **Release / x64** using the installed **MSVC v143 (14.44.35207)** toolset and Visual Studio MSBuild. Temporary build output was directed outside the public repository.

All 12 `.cpp` / `.h` files in `src/` and `include/` were compared byte for byte with the supplied ZIP and matched. Application source and the console interface were not redesigned. Only the project GUID was renewed in the `.sln` / `.vcxproj` configuration to remove its student-number-derived suffix.

## Executed checks

Each scenario invoked the compiled original executable. Inputs, return codes and output were checked during publication preparation.

| Scenario | Result |
| --- | --- |
| Deterministic demonstration | PASS |
| Menu exit | PASS |
| Empty game is rejected | PASS |
| Single player wins without eliminations | PASS |
| Invalid manual dice are retried | PASS |
| Pause/resume preserves state and rejects setup edits | PASS |
| Three-player automatic game completes | PASS |
| End-of-input exits cleanly | PASS |
| Unknown command-line argument is rejected | PASS |
| Add/search/remove and monotonic IDs | PASS |
| Benchmark: five populations, seven trials, n-1 eliminations | PASS |

The deterministic demonstration eliminated IDs **3, 5, 1, 2** and announced **Zeynep (#4)** after four rounds. The [captured output](demo-output.txt) can be compared with `board_game.exe --demo`.

## Repeat key console scenarios

Run the program from the repository root, then enter these menu inputs, one line at a time:

| Scenario | Input sequence | Expected result |
| --- | --- | --- |
| Empty game | `5`, `0` | Start rejected; clean exit |
| Single player | `1`, `Solo`, `5`, `1`, `0` | Solo wins with zero rounds |
| Invalid dice | `1`, `Ali`, `1`, `Ayse`, `6`, `7`, `x`, `2`, `0` | Two retries; Ali wins |
| Pause/resume and setup guard | `1`, `A`, `1`, `B`, `1`, `C`, `6`, `0`, `1`, `Forbidden`, `6`, `1`, `1`, `0` | Paused setup edit rejected; C wins after resume |
| Player management | `1`, `Ali`, `1`, `Ayse`, `3`, `2`, `2`, `2`, `3`, `2`, `1`, `Can`, `4`, `0` | Search/remove work; next assigned ID is 3 |

## Benchmark

[Recorded results](benchmark-results.csv) were produced by the unchanged `--benchmark` implementation. All five populations (10, 100, 1,000, 10,000 and 100,000) completed seven trials. Each reported exactly `n - 1` eliminations, with the cursor advance count between 0 and `5(n - 1)`. The program also checks the final ring's validity.

Each timing column reports its own median. Validation and destruction are outside the timed interval; per-round verbose output is disabled. These are machine-specific samples, not a performance guarantee or a process-memory measurement.

## Limits and provenance

The supplied report describes an earlier development-only harness with 23 groups and 137,391 checks. That harness is not present in the supplied source archive, so those results were **not rerun or claimed as new publication checks**. The 11 command-line checks above are separate.

No sanitizer, Valgrind or Linux/macOS verification was performed during publication preparation. No GitHub Actions workflow is enabled. Names are limited by byte length, the project has no saved games or network play, and observed node pointers must not outlive deletion/reset.

The public report retains its original content and AI-assistance disclosure, with student-number occurrences removed from the PDF text. The original uploaded files remain unchanged outside this publication copy.
