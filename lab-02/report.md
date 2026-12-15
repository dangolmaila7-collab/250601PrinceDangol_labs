# Lab 2 Report: Investigating Process Lifecycles and OS Interaction

## Objective
Understand how Linux manages processes, process identities (PID/PPID), exit codes, standard I/O streams, and conditional execution using C.

## Tasks & Observations
1. **Task 1 (Long-Running Process):** Running `./task1 &` kept the process active for 30 seconds and visible in the process table via `ps aux | grep task1`.
2. **Task 2 (PID & PPID):** `getpid()` and `getppid()` matched the PID and PPID reported by `ps -p $! -o pid,ppid,cmd`.
3. **Task 3 (Exit Codes):** Positive input returned exit code `0` (`Success`) and negative input returned exit code `1` (`Failure`), verified via `echo $?`.
4. **Task 4 (Standard I/O):** The program read user input from `stdin` and printed the greeting to `stdout`.
5. **Task 5 (Conditional Execution):** Entering `1` continued and exited with `0`, while `0` terminated with exit code `1`.

## Conclusion
This lab demonstrated Linux process lifecycle management with `getpid()`, `getppid()`, and `sleep()`, standard I/O handling, and exit status codes.
