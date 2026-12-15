# Lab 2.1 Report: C Libraries, Linking, and ELF

## Environment
- OS: Kali Linux (64-bit)
- Compiler: GCC

## Commands Executed
```bash
gcc procinfo.c -o procinfo_dynamic
gcc -static procinfo.c -o procinfo_static
./procinfo_dynamic
ldd procinfo_dynamic
file procinfo_dynamic procinfo_static
