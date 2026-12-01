#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5

sem_t forks[N];
sem_t room;

// Philosopher function
void *philosopher(void *arg)
{
    int id = *(int *)arg;

    for (int i = 0; i < 2; i++)
    {
        printf("Philosopher %d is thinking\n", id + 1);

        sem_wait(&room);

        sem_wait(&forks[id]);
        sem_wait(&forks[(id + 1) % N]);

        printf("Philosopher %d is eating\n", id + 1);

        sleep(1);

        sem_post(&forks[id]);
        sem_post(&forks[(id + 1) % N]);

        sem_post(&room);

        printf("Philosopher %d finished eating\n", id + 1);
    }

    return NULL;
}

int main()
{
    pthread_t p[N];
    int id[N];

    // Initialize semaphores
    sem_init(&room, 0, 4);

    for (int i = 0; i < N; i++)
    {
        sem_init(&forks[i], 0, 1);
    }

    // Create philosopher threads
    for (int i = 0; i < N; i++)
    {
        id[i] = i;
        pthread_create(&p[i], NULL, philosopher, &id[i]);
    }

    // Wait for all threads
    for (int i = 0; i < N; i++)
    {
        pthread_join(p[i], NULL);
    }

    // Destroy semaphores
    sem_destroy(&room);

    for (int i = 0; i < N; i++)
    {
        sem_destroy(&forks[i]);
    }

    return 0;
}