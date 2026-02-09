#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

sem_t wrt;                 
pthread_mutex_t mutex;     
int read_count = 0;
int shared_data = 0;

void* reader(void* arg) {
    int id = *(int*)arg;

    pthread_mutex_lock(&mutex);
    read_count++;
    if (read_count == 1)
        sem_wait(&wrt);   
    pthread_mutex_unlock(&mutex);

    printf("\n[READER %d] Started Reading\n", id);
    printf("[READER %d] Shared Data = %d\n", id, shared_data);
    sleep(1);
    printf("[READER %d] Finished Reading\n", id);

    pthread_mutex_lock(&mutex);
    read_count--;
    if (read_count == 0)
        sem_post(&wrt);   // Last reader allows writers
    pthread_mutex_unlock(&mutex);

    return NULL;
}

void* writer(void* arg) {
    int id = *(int*)arg;

    printf("\n[WRITER %d] Waiting to write...\n", id);
    sem_wait(&wrt);

    printf("[WRITER %d] Started Writing\n", id);
    shared_data += 10;
    printf("[WRITER %d] Updated Shared Data = %d\n", id, shared_data);
    sleep(1);
    printf("[WRITER %d] Finished Writing\n", id);

    sem_post(&wrt);
    return NULL;
}

int main() {
    pthread_t readers[3], writers[2];
    int r_id[3] = {1, 2, 3};
    int w_id[2] = {1, 2};

    sem_init(&wrt, 0, 1);
    pthread_mutex_init(&mutex, NULL);

    printf("===== Readers-Writers Problem =====\n");
    printf("Multiple Readers | Exclusive Writer\n\n");

    for (int i = 0; i < 3; i++)
        pthread_create(&readers[i], NULL, reader, &r_id[i]);

    for (int i = 0; i < 2; i++)
        pthread_create(&writers[i], NULL, writer, &w_id[i]);

    for (int i = 0; i < 3; i++)
        pthread_join(readers[i], NULL);

    for (int i = 0; i < 2; i++)
        pthread_join(writers[i], NULL);

    sem_destroy(&wrt);
    pthread_mutex_destroy(&mutex);

    printf("\n===== All Readers and Writers Finished =====\n");
    return 0;
}



