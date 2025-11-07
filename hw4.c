/*
 * AIT 542: Fundamentals of Computing Platforms
 * Homework 4 - Process Creation and Pipes
 * Student: Kelvin Ngeno
 * Date: NOv 6, 2025
 *
 * Description:
 * This program demonstrates process creation using fork()
 * and inter-process communication via a pipe.
 * The child process executes Kaprekar’s operation for a 3-digit number
 * and sends the final converged result (495) to the parent process.
 */

 #include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 10
#define READ_END 0
#define WRITE_END 1

// Function to rearrange digits in ascending or descending order
int rearrange(int n, int descending) {
    int digits[3];
    for (int i = 0; i < 3; i++) {
        digits[i] = n % 10;
        n /= 10;
    }

    // Sort digits (simple bubble sort)
    for (int i = 0; i < 3; i++) {
        for (int j = i + 1; j < 3; j++) {
            if ((descending && digits[i] < digits[j]) || (!descending && digits[i] > digits[j])) {
                int temp = digits[i];
                digits[i] = digits[j];
                digits[j] = temp;
            }
        }
    }

    return digits[0]*100 + digits[1]*10 + digits[2];
}

int kaprekar_process(int n) {
    int count = 1;
    int result = 0;

    while (1) {
        int asc = rearrange(n, 0);
        int desc = rearrange(n, 1);
        result = desc - asc;

        printf("Child process %d: %dth: %d - %d = %d\n", getpid(), count, desc, asc, result);

        if (result == n) break; // converged
        n = result;
        count++;
    }

    return result;
}

int main(int argc, char *argv[]) {
    int n;
    if (argc != 2) {
        fprintf(stderr, "Usage: ./hw4 <starting 3-digit value>\n");
        return 1;
    }

    n = atoi(argv[1]);
    printf("\nInput number is %d\n\n", n);

    int fd[2];
    pid_t pid;
    pipe(fd);

    pid = fork();

    if (pid < 0) {
        fprintf(stderr, "Fork failed.\n");
        return 1;
    }

    if (pid == 0) {
        // Child process
        close(fd[READ_END]);

        int final = kaprekar_process(n);

        // Send result to parent
        write(fd[WRITE_END], &final, sizeof(final));
        close(fd[WRITE_END]);

        exit(0);
    } else {
        // Parent process
        close(fd[WRITE_END]);
        int result;

        read(fd[READ_END], &result, sizeof(result));
        close(fd[READ_END]);

        wait(NULL);
        printf("\nResult from child process %d: %d\n", pid, result);
    }

    return 0;
}