#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    int fd[2];
    pid_t pid;

    char message[] = "Hello Child Process!";
    char buffer[100];

    // Create unnamed pipe
    if (pipe(fd) == -1)
    {
        perror("Pipe creation failed");
        return 1;
    }

    // Create child process
    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        return 1;
    }

    // Parent Process
    if (pid > 0)
    {
        close(fd[0]);

        write(fd[1], message, strlen(message) + 1);

        printf("Parent: Message sent successfully.\n");

        close(fd[1]);

        wait(NULL);
    }

    // Child Process
    else if (pid == 0)
    {
        close(fd[1]);

        read(fd[0], buffer, sizeof(buffer));

        printf("Child: Received message: %s\n", buffer);

        close(fd[0]);

        exit(0);
    }

    return 0;
}