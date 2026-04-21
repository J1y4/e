/*
 * FIRST COME FIRST SERVED (FCFS) SCHEDULING
 * - Non-Preemptive
 * - Processes are sorted by Arrival Time
 * - In case of tie in AT, earlier index wins
 */

#include <stdio.h>

#define MAX 100

typedef struct {
    int pid, at, bt, ct, tat, wt;
} Process;

/* Bubble sort by Arrival Time */
void sortByAT(Process p[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (p[j].at > p[j+1].at) {
                Process tmp = p[j]; p[j] = p[j+1]; p[j+1] = tmp;
            }
}

void printTable(Process p[], int n) {
    float totalTAT = 0, totalWT = 0;
    printf("\n%-6s %-6s %-6s %-6s %-6s %-6s\n",
           "PID", "AT", "BT", "CT", "TAT", "WT");
    printf("────────────────────────────────────────\n");
    for (int i = 0; i < n; i++) {
        printf("P%-5d %-6d %-6d %-6d %-6d %-6d\n",
               p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
        totalTAT += p[i].tat;
        totalWT  += p[i].wt;
    }
    printf("────────────────────────────────────────\n");
    printf("Average TAT = %.2f\n", totalTAT / n);
    printf("Average WT  = %.2f\n", totalWT  / n);
}

int main() {
    int n;
    Process p[MAX];

    printf("╔══════════════════════════════════╗\n");
    printf("║   FCFS Scheduling Simulator      ║\n");
    printf("╚══════════════════════════════════╝\n");

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Process P%d -> Arrival Time: ", i+1); scanf("%d", &p[i].at);
        printf("Process P%d -> Burst Time  : ", i+1); scanf("%d", &p[i].bt);
    }

    sortByAT(p, n);

    int currentTime = 0;
    for (int i = 0; i < n; i++) {
        if (currentTime < p[i].at)
            currentTime = p[i].at;      /* CPU idle gap */
        currentTime  += p[i].bt;
        p[i].ct       = currentTime;
        p[i].tat      = p[i].ct - p[i].at;
        p[i].wt       = p[i].tat - p[i].bt;
    }

    printf("\n══════════════════════════════════════════\n");
    printf("  FCFS — Results\n");
    printf("══════════════════════════════════════════");
    printTable(p, n);

    return 0;
}
