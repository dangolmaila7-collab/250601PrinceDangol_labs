# Lab 3 Report: Data Types and OS Memory Management

## 1. Data Type Size Exploration
- `char`: 1 byte | `int`: 4 bytes | `float`: 4 bytes | `double`: 8 bytes | `long`: 8 bytes | `unsigned int`: 4 bytes | `long long`: 8 bytes (matches 64-bit LP64).
- **Why `sizeof(long)` differs (32-bit vs 64-bit):** 32-bit systems use ILP32 (4-byte `long`), while 64-bit Linux uses LP64 (8-byte `long` to match 64-bit pointers).

## 2. Memory Segment Address Mapping
- **Highest addresses:** Stack (`local_var` at `0x7ffcc412a124`, `heap_var` pointer at `0x7ffcc412a118`).
- **Lowest addresses:** Data and BSS (`global_init` at `0x560f2f0bb030`, `global_uninit` at `0x560f2f0bb038`).
- **Heap:** `*heap_var` at `0x560f5c2c7010`.
- **Stack - Heap difference:** `0x29ed67e63114` (`46,099,627,127,060` bytes), leaving virtual address space for the heap to grow upward and the stack to grow downward.

## Conclusion
Data types define memory size and interpretation, while the OS maps initialized globals (Data), uninitialized globals (BSS), locals (Stack), and dynamic allocations (Heap) into isolated virtual address segments.
