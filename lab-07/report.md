# Lab 7 Report: Sample OS Process Control Block (PCB) Table Using C Structures

## Observations
- **PID 101:** Running (`X`), Program Counter `0x4000`, Burst `50`.
- **PID 102:** Ready (`R`), Program Counter `0x5000`, Burst `30`.
- **PID 103:** Waiting (`W`), Program Counter `0x6000`, Burst `80`.

## Discussion and Verification Answers
1. **Memory Alignment and Padding:** On 64-bit Linux (`int` = 4 bytes, `char` = 1 byte), raw field sizes sum to `4 + 1 + 4 + 16 + 4 = 29` bytes. The compiler inserts **3 bytes of padding** after `char state` so `int pc` aligns on a 4-byte boundary (offset 8). `int cpu_registers[4]` starts at offset 12 (already 4-byte aligned), and `int burst_time` starts at offset 28, giving a total `sizeof(struct PCB)` of **32 bytes**.
2. **Context Switching Mechanics:** `pc` stores the next instruction address and `cpu_registers` stores the CPU register snapshot. During a switch from PID 101 to PID 102, the OS saves PID 101's live `pc` and registers into `process_table[0]`, sets PID 101's state to `'R'` (or `'W'`), loads PID 102's saved `pc` (`0x5000`) and registers from `process_table[1]`, and sets PID 102's state to `'X'`.
3. **Process State Transitions:** If PID 101 requests I/O (such as reading from disk), the OS changes its `state` from `'X'` (Running) to `'W'` (Waiting) so the CPU is not wasted stalling on I/O. The scheduler then picks **PID 102** (currently `'R'`, Ready) to run next.
4. **Process Table Architecture:** A fixed-size static array cannot grow when many processes spawn via `fork()` and wastes memory when few run. Real operating systems like Linux use **dynamic data structures**—specifically **doubly linked lists** (with hash tables/trees such as radix/maple trees for fast lookup) of dynamically allocated `task_struct` records.
