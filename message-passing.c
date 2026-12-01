
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>

struct message
{
    long type;
    char text[100];
};

int main()
{
    int id, pid;
    struct message msg;

    // Create message queue
    id = msgget(IPC_PRIVATE, IPC_CREAT | 0666);

    if (id == -1)
    {
        perror("Message queue creation failed");
        return 1;
    }

    // Create child process
    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        msgctl(id, IPC_RMID, NULL);
        return 1;
    }

    // Parent Process
    if (pid > 0)
    {
        printf("Parent Process\n");

        msg.type = 1;

        printf("Enter message: ");
        fgets(msg.text, sizeof(msg.text), stdin);

        // Send message
        if (msgsnd(id, &msg, sizeof(msg.text), 0) == -1)
        {
            perror("Message sending failed");
        }
        else
        {
            printf("Message sent successfully.\n");
        }

        wait(NULL);

        // Delete message queue
        msgctl(id, IPC_RMID, NULL);

        printf("Parent terminated.\n");
    }

    // Child Process
    else
    {
        // Receive message
        if (msgrcv(id, &msg, sizeof(msg.text), 1, 0) == -1)
        {
            perror("Message receiving failed");
            exit(1);
        }

        printf("\nChild Process\n");
        printf("Received message: %s", msg.text);

        printf("Child terminated.\n");

        exit(0);
    }

    return 0;
}
