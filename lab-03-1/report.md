# Lab 3.1 Report: Auditing of Text and Initialized Data Segments

## Environment
- OS: Kali Linux (64-bit, `x86_64-linux-gnu`)
- Compiler / Debugger: GCC (`-g`), GNU GDB 17.2
- Host thread library: `/usr/lib/x86_64-linux-gnu/libthread_db.so.1`
- Binary format: `elf64-x86-64` (64-bit ELF, Little-Endian)

## Segment Address Matrix (Task C: `info files`)

| Section | Start Address | End Address | Observed Symbol / Variable | Runtime Address | Fits? |
| --- | --- | --- | --- | --- | --- |
| `.text` | `0x0000555555555060` | `0x00005555555551e7` | `check_execution` | `0x555555555149` | Yes |
| `.rodata` | `0x0000555555556000` | `0x00005555555560e8` | `text_string_literal` (string) | `0x555555556008` | Yes |
| `.data` | `0x0000555555558010` | `0x0000555555558030` | `data_global_var` / `&text_string_literal` | `0x555555558020` / `0x555555558028` | Yes |
| `.bss` | `0x0000555555558030` | `0x0000555555558038` | *(no variable printed)* | - | - |

## Task B Verification Answers
1. **Hardware architecture:** 64-bit x86 (`x86_64-linux-gnu`), shown by `/usr/lib/x86_64-linux-gnu/libthread_db.so.1`.
2. **Global initialized data address:** `0x555555558020`.
3. **Data vs. Text Code:** Text Code (`0x555555555149`) sits lower in memory than Data (`0x555555558020`).
4. **Why `break 22` hit line 23:** Line 22 is a comment (`// Breakpoint here...`) with no executable machine instructions, so GDB attaches the breakpoint to the next executable line (line 23, `printf`).

## Task C Verification Answers
1. **`elf64-x86-64`:** Indicates a 64-bit ELF executable targeting the x86-64 architecture (Little-Endian byte order).
2. **`.text` bounds:** `0x555555555060` to `0x5555555551e7`. `check_execution` (`0x555555555149`) lies inside this range.
3. **`.rodata` bounds:** `0x555555556000` to `0x5555555560e8`. `text_string_literal` (`0x555555556008`) satisfies `0x555555556000 <= 0x555555556008 < 0x5555555560e8`.
4. **`.data` bounds:** `0x555555558010` to `0x555555558030`. `data_global_var` (`0x555555558020`) lies inside this range.
5. **`.data` vs. `.bss`:** `.data` (`0x555555558010`–`0x555555558030`) occupies the lower range, immediately before `.bss` (`0x555555558030`–`0x555555558038`).

## Task D & Post-Lab Technical Answers
- **Word inspection (`x/wx &data_global_var`):** `0x12345678` at `0x555555558020`.
- **Byte-by-byte inspection (`x/4bx &data_global_var`):** `0x78  0x56  0x34  0x12`.
- **Endianness (Post-Lab Q1):** The system is **Little-Endian**. The least significant byte (`0x78`) is stored at the lowest address (`0x555555558020`), and the most significant byte (`0x12`) is stored at the highest address (`0x555555558023`).
- **Isolating `.text` and `.rodata` (Post-Lab Q2):** Both are read-only, but separating executable instructions (`.text`) from read-only constants (`.rodata`) lets CPU instruction caches (I-Cache) cache only instructions without pollution from data, prevents accidental execution of data bytes (enabling NX / `X` permission only on `.text`), and improves paging locality.
