# Lab 3.1: Auditing of Text and Initialized Data Segments via Hardware Disassembly

Compiled `demo2.c` with debugging symbols (`-g`) and audited the `.text`, `.rodata`, `.data`, and `.bss` memory segments and byte ordering using GDB on 64-bit Kali Linux.

## Files
- `brief/` contains the lab brief/report PDF.
- `src/` contains `demo2.c`.
- `screenshots/` contains the 6 terminal captures from compilation through GDB exit.
- `report.md` records the segment address matrix, byte-order audit, and assessment answers.

## Compile and debug
```bash
cd lab-03-1/src
gcc -g demo2.c -o demo2
gdb ./demo2
