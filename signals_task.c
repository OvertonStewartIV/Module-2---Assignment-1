#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void handler(int signum) {
    char choice;
    // Use write syscall for the prompt
    write(1, "\nDo you really want to quit [y/n]? ", 35);
    
    // Use read syscall to get 1 character from stdin (fd 0)
    read(0, &choice, 1);
    
    if (choice == 'y' || choice == 'Y') {
        _exit(0); // Exit immediately if 'y'
    } else {
        // If 'n', we just return to the main loop
        write(1, "Continuing...\n", 14);
    }
}

int main() {
    // Register the custom handler for SIGINT (Ctrl+C)
    signal(SIGINT, handler);

    write(1, "Program running. Press Ctrl+C to test the prompt.\n", 50);

    // Infinite loop to keep program alive
    while(1) {
        sleep(1); 
    }

    return 0;
}

