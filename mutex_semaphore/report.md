# Observation Report: Mutex and Semaphores

**Student:** Prince Dangol (250601)
**Course:** ST5039CMD Programming and Operating Systems

## Scenario 1: Securing Critical Sections with Mutexes
- **Program:** `src/bank_mutex.c`
- **Mechanism:** `pthread_mutex_t account_lock` initialized with `pthread_mutex_init()`, locked before modifying `bank_balance`, and unlocked immediately after.
- **Observation:** Across all 5 runs, the output is consistently `Final Balance: 1000`. Mutual exclusion prevents both threads from entering the critical section at the same time, eliminating the race condition.

## Scenario 2: Resource Limiting with Counting Semaphores
- **Program:** `src/db_semaphore.c`
- **Mechanism:** `sem_t db_pool` initialized with `sem_init(&db_pool, 0, 3)` to allow 3 concurrent threads out of 5 total.
- **Observation:** Three threads acquire the database connection immediately and hold it for 2 seconds. The remaining two threads block in the waiting state until a slot is released via `sem_post()`. Total execution time is approximately 4 seconds.

## Discussion Summary
1. **Crash while holding a mutex:** If a thread crashes after `pthread_mutex_lock()` without calling `pthread_mutex_unlock()`, the lock remains held permanently and waiting threads block indefinitely (deadlock / indefinite blocking).
2. **Concurrency vs. parallelism with a mutex:** A mutex reduces true parallelism inside the critical section because only one thread can execute it at a time, trading some CPU utilization for correctness.
3. **Mutex vs. semaphore:** A mutex enforces binary ownership (1 thread, same thread locks and unlocks), whereas a counting semaphore tracks a pool of available permits (N threads). Replacing the semaphore in Scenario 2 with a mutex would limit the DB pool to 1 thread at a time (~10 seconds total instead of ~4 seconds).
