# Report: Thread Creation and Race Conditions

## Question 1: Bank Account Race Condition (`bank_race.c`)
- **Initial balance:** `1000` (Thread A adds `10` 100,000 times; Thread B subtracts `10` 100,000 times; no mutex).
- **Expected result:** `1000`.
- **Observed 5 runs:** `-999000`, `-768570`, `784330`, `-901660`, `-710800`.
- **Observation:** Non-atomic `+= 10` and `-= 10` updates overwrite each other under concurrent scheduling.

## Question 2: Shared Log Buffer Corruption (`log_race.c`)
- **Expected result:** `15` characters written and `log_index = 15`.
- **Observed 5 runs:** `21222`, `11122`, `22332`, `33231`, `11132` — all ending with `log_index = 5` (`10` lost entries per run).
- **Observation:** Concurrent threads read the same `log_index` (interleaved with `usleep(1000)`), overwrite the same array slots, and increment from the same stale index.

## Discussion Answers
1. **Why `fork()` avoids this race condition:** Threads share the same data section and heap, so they overwrite the same variables. `fork()` creates isolated copy-on-write virtual address spaces, so each process modifies only its own copy.
2. **Three CPU steps of `bank_balance += 10` and context switching:** (1) **Load** from memory into a register, (2) **Modify** inside the register, and (3) **Store** back to memory. A context switch between Load and Store causes the resumed thread to write back a stale value, erasing the other thread's update. (On real CPUs, threads preserve separate register snapshots on context switch while sharing the same memory variable.)

## Conclusion
Without synchronization primitives such as mutexes, concurrent threads sharing mutable data produce non-deterministic, corrupted results.
