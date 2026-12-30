# Linux Processes and Threads

A C experiment showing how process creation and thread creation interact on Linux. It compares the execution order when a parent process waits for its child and when it does not.

## What the program shows

- Creates a POSIX thread in the parent process.
- Creates a child process with fork().
- Prints process IDs (PID) and thread IDs (TID).
- Compares execution with and without wait().

## Build and run

Requires GCC and POSIX threads on Linux.

```bash
gcc p1_oghenedore.c -o p1_oghenedore -pthread
./p1_oghenedore
```

## Example output

![Variants with and without wait](Screenshoot%20of%20Variant%20with%20and%20without%20wait.png)

The example illustrates scheduling and synchronization behavior; concurrent output ordering may vary between runs.


## Demo screenshot

Process and thread creation with waiting and non-waiting execution modes.

![Hybrid application that demonstrates both process creation and thread creation demo output](04-Hybrid-application-that-demonstrates-both-process-creation-and-thread-creation%281%29.png)
