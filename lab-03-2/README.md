# Lab 3.2: Mapping Process Runtime Topography Using Low-Level Hardware Debugging Infrastructure

Compiled `demo.c` with debugging symbols (`-g`) and mapped the `.bss`, `[heap]`, and `[stack]` runtime segments using `readelf` and GDB on 64-bit Kali Linux.

## Files
- `brief/` contains the lab brief/report PDF.
- `src/` contains `demo.c`.
- `screenshots/` contains the 7 terminal captures from source listing through GDB exit.
- `report.md` records the segment matrix, `x/1wd` breakdown, and post-lab assessment answers.

## Compile and debug
```bash
cd lab-03-2/src
gcc -g demo.c -o demo
readelf -l demo
gdb ./demo
