
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define READERS 5
#define WRITERS 3

int shared_data = 0;
int active_readers = 0;
int waiting_writers = 0;
int active_writer = 0;

pthread_mutex_t mutex;
pthread_cond_t readers_ok;
pthread_cond_t writers_ok;
sem_t resource;

// Reader function
void *reader(void *arg)
{
    int id = *(int *)arg;

    for (int i = 0; i < 2; i++)
    {
        pthread_mutex_lock(&mutex);

        while (active_writer || waiting_writers > 0)
            pthread_cond_wait(&readers_ok, &mutex);

        active_readers++;

        pthread_mutex_unlock(&mutex);

        // Reading section
        printf("Reader %d is reading shared_data = %d\n",
               id, shared_data);

        sleep(1);

        pthread_mutex_lock(&mutex);

        active_readers--;

        if (active_readers == 0)
            pthread_cond_signal(&writers_ok);

        pthread_mutex_unlock(&mutex);

        sleep(1);
    }

    return NULL;
}

// Writer function
void *writer(void *arg)
{
    int id = *(int *)arg;

    for (int i = 0; i < 2; i++)
    {
        pthread_mutex_lock(&mutex);

        waiting_writers++;

        while (active_readers > 0 || active_writer)
            pthread_cond_wait(&writers_ok, &mutex);

        waiting_writers--;
        active_writer = 1;

        pthread_mutex_unlock(&mutex);

        // Writing section
        sem_wait(&resource);

        shared_data++;

        printf("Writer %d is writing shared_data = %d\n",
               id, shared_data);

        sleep(1);

        sem_post(&resource);

        pthread_mutex_lock(&mutex);

        active_writer = 0;

        if (waiting_writers > 0)
            pthread_cond_signal(&writers_ok);
        else
            pthread_cond_broadcast(&readers_ok);

        pthread_mutex_unlock(&mutex);

        sleep(1);
    }

    return NULL;
}

int main()
{
    pthread_t r[READERS], w[WRITERS];
    int rid[READERS], wid[WRITERS];

    // Initialize synchronization variables
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&readers_ok, NULL);
    pthread_cond_init(&writers_ok, NULL);
    sem_init(&resource, 0, 1);

    // Create 5 reader threads
    for (int i = 0; i < READERS; i++)
    {
        rid[i] = i + 1;
        pthread_create(&r[i], NULL, reader, &rid[i]);
    }

    // Create 3 writer threads
    for (int i = 0; i < WRITERS; i++)
    {
        wid[i] = i + 1;
        pthread_create(&w[i], NULL, writer, &wid[i]);
    }

    // Wait for all readers
    for (int i = 0; i < READERS; i++)
        pthread_join(r[i], NULL);

    // Wait for all writers
    for (int i = 0; i < WRITERS; i++)
        pthread_join(w[i], NULL);

    // Destroy synchronization variables
    sem_destroy(&resource);
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&readers_ok);
    pthread_cond_destroy(&writers_ok);

    printf("\nFinal shared_data = %d\n", shared_data);

    return 0;
}


