#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t pid;
    int a = 10, b = 20;

    pid = fork();
    if (pid == 0) {
        printf("\n=== Addition Process ===\n");
        printf("PID        : %d\n", getpid());
        printf("Parent PID : %d\n", getppid());
        printf("Result     : %d\n", a + b);
        fflush(stdout);
        return 0;
    }

    pid = fork();
    if (pid == 0) {
        printf("\n=== Subtraction Process ===\n");
        printf("PID        : %d\n", getpid());
        printf("Parent PID : %d\n", getppid());
        printf("Result     : %d\n", a - b);
        fflush(stdout);
        return 0;
    }

    pid = fork();
    if (pid == 0) {
        printf("\n=== Multiplication Process ===\n");
        printf("PID        : %d\n", getpid());
        printf("Parent PID : %d\n", getppid());
        printf("Result     : %d\n", a * b);
        fflush(stdout);
        return 0;
    }

    pid = fork();
    if (pid == 0) {
        printf("\n=== Division Process ===\n");
        printf("PID        : %d\n", getpid());
        printf("Parent PID : %d\n", getppid());
        printf("Result     : %d\n", a / b);
        fflush(stdout);
        return 0;
    }

    return 0;
}
