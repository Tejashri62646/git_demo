
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/shm.h>
#include <sys/wait.h>

struct shared_data
{
    volatile int ready;
    char message[100];
};

int main()
{
    int id;
    struct shared_data *ptr;
    int pid;

    // Create shared memory
    id = shmget(IPC_PRIVATE, sizeof(struct shared_data),
                IPC_CREAT | 0666);

    if (id == -1)
    {
        perror("Shared memory creation failed");
        return 1;
    }

    // Attach shared memory
    ptr = (struct shared_data *)shmat(id, NULL, 0);

    if (ptr == (void *)-1)
    {
        perror("Shared memory attachment failed");
        shmctl(id, IPC_RMID, NULL);
        return 1;
    }

    ptr->ready = 0;

    // Create child process
    pid = fork();

    if (pid < 0)
    {
        perror("Fork failed");
        shmdt(ptr);
        shmctl(id, IPC_RMID, NULL);
        return 1;
    }

    // Parent Process
    if (pid > 0)
    {
        printf("Parent Process\n");

        printf("Enter message: ");
        fgets(ptr->message, sizeof(ptr->message), stdin);

        // Inform child that message is ready
        ptr->ready = 1;

        wait(NULL);

        shmdt(ptr);
        shmctl(id, IPC_RMID, NULL);
    }

    // Child Process
    else
    {
        // Wait until parent writes the message
        while (ptr->ready == 0)
        {
            usleep(1000);
        }

        printf("\nChild Process\n");
        printf("Received message: %s", ptr->message);

        shmdt(ptr);
        exit(0);
    }

    return 0;
}
