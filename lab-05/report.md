# Lab 5 Report: Classification of C Functions by Arguments and Return Values

## Function Categories
- **Type 1 (`void f(void)`):** No arguments, no return value (`type1.c` -> `No arguments and No return`).
- **Type 2 (`int f(void)`):** No arguments, with return value (`type2.c` -> `Got: 42`).
- **Type 3 (`void f(int, int)`):** With arguments, no return value (`type3.c` -> `Sum is: 8`).
- **Type 4 (`int f(int, int)`):** With arguments, with return value (`type4.c` -> `Result: 8`).

## Technical Observations
- `(void)` explicitly states no parameters in all C standards.
- C passes arguments by value (callers' variables are unchanged unless pointers are passed).
- On x86-64 Linux, the first two integer arguments use `edi` and `esi`, and integer return values use `eax`.

## Conclusion
All four programs compiled cleanly with `gcc -Wall -Wextra` and produced the expected outputs, illustrating modular C function interfaces.
