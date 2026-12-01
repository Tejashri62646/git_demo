#include <iostream>
#include <pthread.h>
#include <unistd.h>
using namespace std;

#define MAX 100

int q[MAX], front = 0, rear = 0, waiting = 0;
int chairs, n, closing = 0;
bool served[MAX + 1] = {};

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t available = PTHREAD_COND_INITIALIZER;
pthread_cond_t done[MAX + 1];

void* barber(void*) {
    while(true) {
        pthread_mutex_lock(&mutex);

        while(waiting == 0 && !closing)
            pthread_cond_wait(&available, &mutex);

        if(waiting == 0 && closing) {
            pthread_mutex_unlock(&mutex);
            break;
        }

        int id = q[front];
        front = (front + 1) % chairs;
        waiting--;

        cout << "Barber serving customer " << id << endl;
        pthread_mutex_unlock(&mutex);

        sleep(1);

        pthread_mutex_lock(&mutex);
        served[id] = true;
        pthread_cond_signal(&done[id]);
        pthread_mutex_unlock(&mutex);
    }

    cout << "Barber closes shop." << endl;
    return NULL;
}

void* customer(void* arg) {
    int id = *(int*)arg;

    pthread_mutex_lock(&mutex);

    if(waiting == chairs) {
        cout << "Customer " << id << " leaves." << endl;
        pthread_mutex_unlock(&mutex);
        return NULL;
    }

    q[rear] = id;
    rear = (rear + 1) % chairs;
    waiting++;

    cout << "Customer " << id << " is waiting." << endl;
    pthread_cond_signal(&available);

    while(!served[id])
        pthread_cond_wait(&done[id], &mutex);

    pthread_mutex_unlock(&mutex);

    cout << "Customer " << id << " leaves after haircut." << endl;
    return NULL;
}

int main() {
    pthread_t b, c[MAX + 1];
    int id[MAX + 1];

    cout << "Enter number of chairs and customers: ";
    cin >> chairs >> n;

    if(chairs < 1 || chairs > MAX || n < 1 || n > MAX)
        return 1;

    for(int i = 1; i <= n; i++)
        pthread_cond_init(&done[i], NULL);

    pthread_create(&b, NULL, barber, NULL);

    for(int i = 1; i <= n; i++) {
        id[i] = i;
        pthread_create(&c[i], NULL, customer, &id[i]);
    }

    for(int i = 1; i <= n; i++)
        pthread_join(c[i], NULL);

    pthread_mutex_lock(&mutex);
    closing = 1;
    pthread_cond_signal(&available);
    pthread_mutex_unlock(&mutex);

    pthread_join(b, NULL);

    return 0;
}