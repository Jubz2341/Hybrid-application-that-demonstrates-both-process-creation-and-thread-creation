# A-hybrid-application-that-demonstrates-both-process-creation-and-thread-creation
This program demonstrates the creation of processes and threads in Linux using the fork() system call and POSIX threads (pthreads).

Two variants are implemented:
- Parent waits for child using wait()
- Parent does not wait for child
  
The objective is to observe how process scheduling affects output order and execution behavior.

# Features
- Creates a thread in the parent process.
- Creates a child process using fork().
- Displays Process IDs (PID) and Thread IDs (TID).
- Compares synchronized and unsynchronized execution.

# Compilation
gcc p1_oghenedore.c -o p1_oghenedore -pthread
