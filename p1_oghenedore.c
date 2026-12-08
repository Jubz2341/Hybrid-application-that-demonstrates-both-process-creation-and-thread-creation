#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/wait.h>

void *thread_fun(void *args) {
    pid_t pid = getpid();
    pthread_t tid = pthread_self();
    int *id = (int *) args;
	printf("Thread %d is running\n", *id);
    return NULL;
}

int main() {
    pthread_t parent_thread;
    int p1;
    p1 = pthread_create(&parent_thread, NULL, thread_function, "Parent Thread");
    if (p1) {
        perror("Failed to create parent thread");
        return 1;
    }
     pthread_join(parent_thread, NULL);
    pid_t child_pid = fork();

    if (child_pid == -1) {
        perror("Fork failed");
        return 1;
    }

    if (child_pid == 0) {
        pthread_t child_thread1, child_thread2;

        p1 = pthread_create(&child_thread1, NULL, thread_function, "Child Thread 1");
        if (p1) {
            perror("Failed to create child thread 1");
            exit(1);
        }

        p1 = pthread_create(&child_thread2, NULL, thread_function, "Child Thread 2");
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
         wait(NULL);
         printf("Child process is finished.\n");

        // Variant 2: Without wait()
        // printf("Parent process continues.\n");
    }

    return 0;
}


