#include <stdio.h>
#include <string.h>

#define MAX 50

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    char pid[MAX][10];
    int at[MAX], bt[MAX], pr[MAX];
    int rt[MAX], wt[MAX] = {0}, tat[MAX] = {0}, ct[MAX];

    // Input
    for (int i = 0; i < n; i++) {
        scanf("%s %d %d %d", pid[i], &at[i], &bt[i], &pr[i]);
        rt[i] = bt[i]; // remaining time
    }

    int completed = 0, time = 0;
    int min_pr, idx;

    while (completed < n) {
        min_pr = 9999;
        idx = -1;

        // Find process with highest priority (lowest value)
        for (int i = 0; i < n; i++) {
            if (at[i] <= time && rt[i] > 0) {
                if (pr[i] < min_pr) {
                    min_pr = pr[i];
                    idx = i;
                }
            }
        }

        if (idx != -1) {
            rt[idx]--; // execute for 1 unit
            time++;

            // If process completes
            if (rt[idx] == 0) {
                completed++;
                ct[idx] = time;
                tat[idx] = ct[idx] - at[idx];
                wt[idx] = tat[idx] - bt[idx];
            }
        } else {
            time++; // CPU idle
        }
    }

    float total_wt = 0, total_tat = 0;

    printf("\nWaiting Time:\n");
    for (int i = 0; i < n; i++) {
        printf("%s %d\n", pid[i], wt[i]);
        total_wt += wt[i];
    }

    printf("Turnaround Time:\n");
    for (int i = 0; i < n; i++) {
        printf("%s %d\n", pid[i], tat[i]);
        total_tat += tat[i];
    }

    printf("Average Waiting Time: %.2f\n", total_wt / n);
    printf("Average Turnaround Time: %.2f\n", total_tat / n);

    return 0;
}
