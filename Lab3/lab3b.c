#include <stdio.h>
#include <pthread.h>

int sum1 = 0, sum2 = 0;

void* student1(void* arg) {
    int marks1[5] = {8, 7, 9, 6, 8};

    for (int i = 0; i < 5; i++)
        sum1 += marks1[i];

    return NULL;
}

void* student2(void* arg) {
    int marks2[5] = {7, 8, 6, 9, 7};

    for (int i = 0; i < 5; i++)
        sum2 += marks2[i];

    return NULL;
}

int main() {
    pthread_t t1, t2;

    pthread_create(&t1, NULL, student1, NULL);
    pthread_create(&t2, NULL, student2, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Student 1 Total Marks = %d\n", sum1);
    printf("Student 2 Total Marks = %d\n", sum2);

    if (sum1 > sum2)
        printf("Student 1 scored highest\n");
    else if (sum2 > sum1)
        printf("Student 2 scored highest\n");
    else
        printf("Both students scored equal marks\n");

    return 0;
}

