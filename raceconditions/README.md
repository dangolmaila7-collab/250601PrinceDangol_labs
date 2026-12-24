# Race Conditions: Thread Creation and Shared Data Hazards

Two multithreaded C programs using `pthreads` (without mutexes or synchronization) demonstrating race conditions on Kali Linux.

## Files
- `brief/` contains the task brief/report PDF.
- `src/` contains `bank_race.c` and `log_race.c`.
- `outputs/` contains the raw 5-run outputs for both programs.
- `screenshots/` contains the terminal captures.
- `report.md` records the observations, expected vs. actual results, and discussion answers.

## Compile and run
```bash
cd raceconditions/src
gcc -pthread bank_race.c -o bank_race && ./bank_race
gcc -pthread log_race.c -o log_race && ./log_race
EOFF
