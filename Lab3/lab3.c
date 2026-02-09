#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void* fun(void* arg) {
    printf("Hello world from the thread - Thread ID: %lu\n",
           (unsigned long)pthread_self());
    return NULL;
}

int main() {
    pthread_t threads[3];
    int status;

    for (int i = 0; i < 3; i++) {
        status = pthread_create(&threads[i], NULL, fun, NULL);

        if (status != 0) {
            printf("Thread creation failed\n");
        }
    }

    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}
