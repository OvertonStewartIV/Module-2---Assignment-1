#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

int main(int argc, char **argv) {
    int pid, status;
    int newfd;
    char* cmd[] = { "/bin/ls", "-al", "/", 0 };

    // 1. Argument check: ensure a filename was provided
    if (argc != 2) {
        fprintf(stderr, "usage: %s output_file\n", argv[0]);
        exit(1);
    }

    // 2. Open the file specified in the argument
    if ((newfd = open(argv[1], O_CREAT | O_TRUNC | O_WRONLY, 0644)) < 0) {
        perror(argv[1]);
        exit(1);
    }

    // 3. Fork the process
    pid = fork();

    if (pid < 0) {
        // Fork failed
        perror("fork");
        exit(1);
    } 
    else if (pid == 0) {
        // --- CHILD PROCESS ---
        // Redirect stdout (fd 1) to our file descriptor
        dup2(newfd, 1);
        
        // Close the original fd as it's no longer needed
        close(newfd);

        // Execute the ls command
        execvp(cmd[0], cmd);

        // If execvp returns, it failed
        perror(cmd[0]);
        exit(1);
    } 
    else {
        // --- PARENT PROCESS ---
        // Close the file descriptor in the parent
        close(newfd);

        // Wait for the child process to finish
        wait(&status);

        // Print "all done" to the terminal (stdout is still the terminal here)
        printf("all done\n");
    }

    return 0;
}
