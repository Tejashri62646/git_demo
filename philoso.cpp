
#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
using namespace std;

#define N 5

sem_t forks[N];
sem_t room;

void* philosopher(void* arg)
{
    int id = *(int*)arg;

    for (int i = 0; i < 2; i++)
    {
        cout << "Philosopher " << id + 1 << " is thinking" << endl;

        sem_wait(&room);

        sem_wait(&forks[id]);
        sem_wait(&forks[(id + 1) % N]);

        cout << "Philosopher " << id + 1 << " is eating" << endl;

        sleep(1);

        sem_post(&forks[id]);
        sem_post(&forks[(id + 1) % N]);

        sem_post(&room);

        cout << "Philosopher " << id + 1
             << " finished eating" << endl;
    }

    return NULL;
}

int main()
{
    pthread_t p[N];
    int id[N];

    sem_init(&room, 0, 4);

    for (int i = 0; i < N; i++)
        sem_init(&forks[i], 0, 1);

    for (int i = 0; i < N; i++)
    {
        id[i] = i;
        pthread_create(&p[i], NULL, philosopher, &id[i]);
    }

    for (int i = 0; i < N; i++)
        pthread_join(p[i], NULL);

    sem_destroy(&room);

    for (int i = 0; i < N; i++)
        sem_destroy(&forks[i]);

    return 0;
}
