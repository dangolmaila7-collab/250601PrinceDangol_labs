# Lab 7: Process Control Block (PCB) Table Using C Structures

Simulates an OS Process Table using a `struct PCB` array (`pcb_table.c`) with PID, state, Program Counter, saved CPU registers, and burst time on Kali Linux.

## Files
- `brief/` contains the lab brief/report PDF.
- `src/` contains `pcb_table.c`.
- `outputs/` contains `pcb_table.txt`.
- `screenshots/` contains the terminal captures.
- `report.md` records the output and discussion answers.

## Compile and run
```bash
cd lab-07/src
gcc pcb_table.c -o pcb_table
./pcb_table
