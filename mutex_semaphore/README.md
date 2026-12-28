# Lesson 5: Mutex and Semaphores

**Student:** Prince Dangol (250601)
**Course:** ST5039CMD Programming and Operating Systems
**College:** Softwarica College of IT & E-Commerce

## Overview
This lab demonstrates how POSIX synchronization primitives resolve race conditions and limit concurrent access to shared resources in multithreaded C programs:
1. **Scenario 1 (`bank_mutex.c`)**: Fixes the bank account race condition using a mutex (`pthread_mutex_t`) so the final balance is always `1000`.
2. **Scenario 2 (`db_semaphore.c`)**: Uses a counting semaphore (`sem_t`) initialized to `3` to limit 5 client threads to at most 3 concurrent database connections.

## Structure
- `src/` — C source files (`bank_mutex.c`, `db_semaphore.c`)
- `outputs/` — Saved terminal outputs (`bank_mutex.txt`, `db_semaphore.txt`)
- `screenshots/` — Terminal screenshots
- `brief/` — Lab sheet PDF

## Build and Run
    gcc -pthread src/bank_mutex.c -o bank_mutex && ./bank_mutex
    gcc -pthread src/db_semaphore.c -o db_semaphore && time ./db_semaphore
