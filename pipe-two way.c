
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main()
{
    int fd1[2], fd2[2];
    char message[] = "Hello Child!";
    char reply[] = "Hello Parent!";
    char buffer[100];

    pipe(fd1);
    pipe(fd2);

    if (fork() == 0)
    {
        // Child Process
        close(fd1[1]);
        close(fd2[0]);

        read(fd1[0], buffer, sizeof(buffer));
        printf("Child received: %s\n", buffer);

        write(fd2[1], reply, strlen(reply) + 1);

        close(fd1[0]);
        close(fd2[1]);
    }
    else
    {
        // Parent Process
        close(fd1[0]);
        close(fd2[1]);

        write(fd1[1], message, strlen(message) + 1);
        printf("Parent sent: %s\n", message);

        read(fd2[0], buffer, sizeof(buffer));
        printf("Parent received: %s\n", buffer);

        close(fd1[1]);
        close(fd2[0]);

        wait(NULL);
    }

    return 0;
}
