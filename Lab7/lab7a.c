#include <stdio.h>

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int pid[n], burst[n], priority[n], wt[n], tat[n];

    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("\nEnter burst time for P%d: ", pid[i]);
        scanf("%d", &burst[i]);
        printf("Enter priority for P%d: ", pid[i]);
        scanf("%d", &priority[i]);
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (priority[i] > priority[j]) {
                int temp;

                temp = priority[i]; priority[i] = priority[j]; priority[j] = temp;
                temp = burst[i]; burst[i] = burst[j]; burst[j] = temp;
                temp = pid[i]; pid[i] = pid[j]; pid[j] = temp;
            }
        }
    }

    wt[0] = 0;
    for (int i = 1; i < n; i++)
        wt[i] = wt[i - 1] + burst[i - 1];

    for (int i = 0; i < n; i++)
        tat[i] = wt[i] + burst[i];

    float avg_wt = 0, avg_tat = 0;

    printf("\nPriority Scheduling\n");
    printf("PID\tBurst\tPriority\tWT\tTAT\n");

    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t\t%d\t%d\n",
               pid[i], burst[i], priority[i], wt[i], tat[i]);
        avg_wt += wt[i];
        avg_tat += tat[i];
    }

    printf("\nAverage Waiting Time = %.2f", avg_wt / n);
    printf("\nAverage Turnaround Time = %.2f\n", avg_tat / n);

    return 0;
}




