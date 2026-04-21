/*
 * Program 1: Shortest Job First (SJF) Scheduling
 * a) Non-Preemptive SJF
 * b) Preemptive SJF (Shortest Remaining Time First - SRTF)
 */

#include <stdio.h>
#include <limits.h>

#define MAX 100

/* ─────────────────────────────────────────────
   Helper: print table header
───────────────────────────────────────────── */
void printHeader() {
    printf("\n%-5s %-5s %-5s %-5s %-5s %-5s\n",
           "PID", "AT", "BT", "CT", "TAT", "WT");
    printf("─────────────────────────────────────────\n");
}

/* ─────────────────────────────────────────────
   a) Non-Preemptive SJF
───────────────────────────────────────────── */
void sjfNonPreemptive(int n) {
    int at[MAX], bt[MAX], ct[MAX], tat[MAX], wt[MAX];
    int completed[MAX];
    int pid[MAX];

    for (int i = 0; i < n; i++) {
        printf("Process P%d -> Arrival Time: ", i + 1);
        scanf("%d", &at[i]);
        printf("Process P%d -> Burst Time:   ", i + 1);
        scanf("%d", &bt[i]);
        pid[i]       = i + 1;
        completed[i] = 0;
    }

    int currentTime  = 0;
    int done         = 0;
    float totalTAT   = 0, totalWT = 0;

    while (done < n) {
        /* Find arrived, unfinished process with shortest burst */
        int shortest = -1;
        int minBT    = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (!completed[i] && at[i] <= currentTime && bt[i] < minBT) {
                minBT    = bt[i];
                shortest = i;
            }
        }

        if (shortest == -1) {
            /* No process ready: advance time */
            currentTime++;
            continue;
        }

        /* Execute to completion */
        currentTime    += bt[shortest];
        ct[shortest]    = currentTime;
        tat[shortest]   = ct[shortest] - at[shortest];
        wt[shortest]    = tat[shortest] - bt[shortest];
        completed[shortest] = 1;
        done++;

        totalTAT += tat[shortest];
        totalWT  += wt[shortest];
    }

    printf("\n══════════════════════════════════════════\n");
    printf("  SJF Non-Preemptive — Results\n");
    printf("══════════════════════════════════════════");
    printHeader();

    for (int i = 0; i < n; i++)
        printf("P%-4d %-5d %-5d %-5d %-5d %-5d\n",
               pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);

    printf("─────────────────────────────────────────\n");
    printf("Average TAT = %.2f\n", totalTAT / n);
    printf("Average WT  = %.2f\n", totalWT  / n);
}

/* ─────────────────────────────────────────────
   b) Preemptive SJF — Shortest Remaining Time First
───────────────────────────────────────────── */
void sjfPreemptive(int n) {
    int at[MAX], bt[MAX], rem[MAX], ct[MAX], tat[MAX], wt[MAX];
    int completed[MAX];
    int pid[MAX];

    for (int i = 0; i < n; i++) {
        printf("Process P%d -> Arrival Time: ", i + 1);
        scanf("%d", &at[i]);
        printf("Process P%d -> Burst Time:   ", i + 1);
        scanf("%d", &bt[i]);
        pid[i]        = i + 1;
        rem[i]        = bt[i];
        completed[i]  = 0;
    }

    int currentTime = 0;
    int done        = 0;
    float totalTAT  = 0, totalWT = 0;

    /* Find the last possible finish time (upper bound) */
    int totalTime = 0;
    for (int i = 0; i < n; i++) totalTime += bt[i];
    /* also account for possible idle time */
    int maxAT = 0;
    for (int i = 0; i < n; i++) if (at[i] > maxAT) maxAT = at[i];
    totalTime += maxAT;

    while (done < n) {
        /* Find arrived process with shortest remaining time */
        int shortest = -1;
        int minRem   = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (!completed[i] && at[i] <= currentTime && rem[i] < minRem) {
                minRem   = rem[i];
                shortest = i;
            }
        }

        if (shortest == -1) {
            currentTime++;
            continue;
        }

        /* Run for 1 unit */
        rem[shortest]--;
        currentTime++;

        if (rem[shortest] == 0) {
            ct[shortest]  = currentTime;
            tat[shortest] = ct[shortest] - at[shortest];
            wt[shortest]  = tat[shortest] - bt[shortest];
            completed[shortest] = 1;
            done++;
            totalTAT += tat[shortest];
            totalWT  += wt[shortest];
        }
    }

    printf("\n══════════════════════════════════════════\n");
    printf("  SRTF (Preemptive SJF) — Results\n");
    printf("══════════════════════════════════════════");
    printHeader();

    for (int i = 0; i < n; i++)
        printf("P%-4d %-5d %-5d %-5d %-5d %-5d\n",
               pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);

    printf("─────────────────────────────────────────\n");
    printf("Average TAT = %.2f\n", totalTAT / n);
    printf("Average WT  = %.2f\n", totalWT  / n);
}

/* ─────────────────────────────────────────────
   main
───────────────────────────────────────────── */
int main() {
    int n, choice;

    printf("╔══════════════════════════════════════╗\n");
    printf("║    SJF Scheduling Simulator          ║\n");
    printf("╚══════════════════════════════════════╝\n");
    printf("1. Non-Preemptive SJF\n");
    printf("2. Preemptive SJF (SRTF)\n");
    printf("3. Both\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    printf("Enter number of processes: ");
    scanf("%d", &n);

    if (choice == 1 || choice == 3) {
        printf("\n--- Non-Preemptive SJF Input ---\n");
        sjfNonPreemptive(n);
    }

    if (choice == 2 || choice == 3) {
        printf("\n--- Preemptive SJF (SRTF) Input ---\n");
        sjfPreemptive(n);
    }

    return 0;
}
