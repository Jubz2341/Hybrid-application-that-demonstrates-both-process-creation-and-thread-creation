#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

void *thread_fun(void *args) {
    pid_t pid = getpid();
    pthread_t tid = pthread_self();
    const char *label = args;
    printf("%s is running (PID: %d, TID: %lu)\n", label, (int)pid, (unsigned long)tid);
    return NULL;
}

int main(int argc, char **argv) {
    int no_wait = argc > 1 && strcmp(argv[1], "--no-wait") == 0;
    pthread_t parent_thread;
    int p1;
    p1 = pthread_create(&parent_thread, NULL, thread_fun, "Parent Thread");
    if (p1) {
        perror("Failed to create parent thread");
        return 1;
    }
     pthread_join(parent_thread, NULL);
    fflush(stdout); // Avoid duplicating buffered parent output after fork.
    pid_t child_pid = fork();

    if (child_pid == -1) {
        perror("Fork failed");
        return 1;
    }

    if (child_pid == 0) {
        pthread_t child_thread1, child_thread2;

        p1 = pthread_create(&child_thread1, NULL, thread_fun, "Child Thread 1");
        if (p1) {
            perror("Failed to create child thread 1");
            exit(1);
        }

        p1 = pthread_create(&child_thread2, NULL, thread_fun, "Child Thread 2");
        if (p1) {
            perror("Failed to create child thread 2");
            exit(1);
        }

        pthread_join(child_thread1, NULL);
        pthread_join(child_thread2, NULL);

        printf("Child process completed\n");
        exit(0);
    } else {
        printf("Parent process (PID: %d) creates child (PID: %d)\n", getpid(), child_pid);

        // Variant 1: With wait()
        if (!no_wait) {
            int status;
            if (waitpid(child_pid, &status, 0) == -1) { perror("waitpid"); return 1; }
            printf("Child process is finished.\n");
            return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
        }
        printf("Parent process continues without waiting.\n");
    }

    return 0;
}

