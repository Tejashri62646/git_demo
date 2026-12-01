#include <iostream>
#include <pthread.h>
#include <semaphore.h>
using namespace std;

int sharedData = 0, readers = 0;

pthread_mutex_t m;
sem_t wrt;

void* reader(void* arg)
{
    pthread_mutex_lock(&m);

    readers++;

    if (readers == 1)
        sem_wait(&wrt);

    pthread_mutex_unlock(&m);

    cout << "Reader reads: " << sharedData << endl;

    pthread_mutex_lock(&m);

    readers--;

    if (readers == 0)
        sem_post(&wrt);

    pthread_mutex_unlock(&m);

    return NULL;
}

void* writer(void* arg)
{
    sem_wait(&wrt);

    sharedData++;

    cout << "Writer writes: " << sharedData << endl;

    sem_post(&wrt);

    return NULL;
}

int main()
{
    pthread_t r[5], w[3];

    pthread_mutex_init(&m, NULL);
    sem_init(&wrt, 0, 1);

    for (int i = 0; i < 5; i++)
        pthread_create(&r[i], NULL, reader, NULL);

    for (int i = 0; i < 3; i++)
        pthread_create(&w[i], NULL, writer, NULL);

    for (int i = 0; i < 5; i++)
        pthread_join(r[i], NULL);

    for (int i = 0; i < 3; i++)
        pthread_join(w[i], NULL);

    pthread_mutex_destroy(&m);
    sem_destroy(&wrt);

    cout << "Final data: " << sharedData << endl;

    return 0;
}