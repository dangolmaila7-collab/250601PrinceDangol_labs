# Lab 6 Report: Function, Process Creation, Execution and Synchronization

## Objectives
- Create three child processes from one parent using `fork()`.
- Isolate each child's task and terminate it immediately with `return 0;`.
- Observe non-deterministic scheduling across ten runs.
- Synchronize parent termination after all children finish using `wait(NULL)`.

## Key Observations
- Across ten runs, five different child output orders appeared (`1-3-2` four times, `2-1-3` three times, and `2-3-1`, `3-1-2`, `3-2-1` once each); strict `1-2-3` never occurred.
- In every run, `[Parent Process] All children finished their work. Exiting.` printed last because the three `wait(NULL)` calls act as a synchronization barrier and prevent zombie processes.

## Conclusion
`fork()` provides independent memory copies for each child, `return 0;` prevents unintended grandchild forks, and `wait(NULL)` ensures the parent waits for all asynchronously scheduled children to finish.
