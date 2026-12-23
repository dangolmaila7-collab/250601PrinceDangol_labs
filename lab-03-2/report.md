# Lab 3.2 Report: Mapping Process Runtime Topography Using GDB

## Environment
- OS: Kali Linux (64-bit, `x86_64-linux-gnu`)
- Compiler / Debugger: GCC (`-g`), GNU GDB 17.2
- Binary format: `elf64-x86-64` (`DYN` Position-Independent Executable, Entry point: `0x555555555080`)
- Process ID (GDB session): `6666`

## Segment Address Matrix (`.bss`, `[heap]`, `[stack]`)

| Segment | Start Address | End Address | Size / Perms | Observed Variable | Runtime Address | Fits? |
| --- | --- | --- | --- | --- | --- | --- |
| `.bss` | `0x0000555555558030` | `0x0000555555558038` | 8 bytes | `bss_global_var` | `0x555555558034` | Yes |
| `[heap]` | `0x0000555555559000` | `0x000055555557a000` | `0x21000` (`rw-p`) | `*heap_ptr` | `0x555555559010` | Yes |
| `[stack]` | `0x00007ffffffde000` | `0x00007ffffffff000` | `0x21000` (`rw-p`) | `stack_local_var` | `0x7fffffffdce4` | Yes |

## Low-Level Inspection (Task E)
- `print stack_local_var`: `42` (`&stack_local_var = 0x7fffffffdce4`)
- `x/4wx $sp`: `0x7fffffffdce0: 0x00000000  0x0000002a  0x55559010  0x00005555` (`0x2a` = `42` at `0x7fffffffdce4`, followed by `heap_ptr` `0x0000555555559010`)
- `print heap_ptr`: `0x555555559010`
- `x/1wd heap_ptr`: `99`

## Mechanics of `x/1wd` (Deliverable #3)
- `x`: examine memory command.
- `1`: repeat count — fetch and display **1** unit.
- `w`: unit size — **word** (4 bytes / 32 bits, matching a standard C `int`).
- `d`: display format — signed **decimal** integer (so `99` is printed instead of hex `0x63`).

## Post-Lab Technical Assessment Answers
1. **Stack vs. Heap migration:** `stack_local_var` (`0x7fffffffdce4`) is near the top of the `[stack]` range (`0x7ffffffde000`–`0x7ffffffff000`), while `heap_ptr` (`0x555555559010`) is near the bottom of the `[heap]` range (`0x555555559000`–`0x55555557a000`). The gap between them is `0x7fffffffdce4 - 0x555555559010 = 0x2aaaaaaa4cd4` (`46,912,496,094,420` bytes), and the unmapped gap between `[heap]` end and `[stack]` start is `0x7ffffffde000 - 0x55555557a000 = 0x2aaaaaa64000` (`46,912,495,828,992` bytes). As the heap allocates upward (increasing addresses) and the stack pushes frames downward (decreasing addresses), both regions move toward each other across that gap.
2. **Two simultaneous runs:** Both processes get independent **Virtual Memory Spaces** enforced by the OS and MMU for process isolation, so one process cannot read or corrupt the other's RAM even if virtual addresses match. In practice, with Linux ASLR (Address Space Layout Randomization) enabled outside GDB, the two runs display **different (unique) randomized virtual addresses**; inside GDB (which disables ASLR by default), they show identical virtual addresses mapped to **different physical RAM frames**.
