/*
 * Program 2: Multilevel Queue (MLQ) Scheduling
 *
 * Queue 1 (Higher Priority) → Priority Scheduling (lower number = higher priority)
 * Queue 2 (Lower Priority)  → FCFS Scheduling
 * Fixed Priority between queues (Queue 1 always first)
 *
 * a) Non-Preemptive between queues
 * b) Preemptive between queues
 */

#include <stdio.h>
#include <limits.h>
#include <string.h>

#define MAX 100

typedef struct {
    int pid;
    int at;       /* Arrival Time   */
    int bt;       /* Burst Time     */
    int rem;      /* Remaining Time */
    int priority; /* for Queue 1    */
    int queue;    /* 1 or 2         */
    int ct;       /* Completion Time */
    int tat;      /* Turnaround Time */
    int wt;       /* Waiting Time    */
    int completed;
} Process;

/* ─────────────────────────────────────────────
   Print results table
───────────────────────────────────────────── */
void printResults(Process p[], int n, const char *title) {
    float totalTAT = 0, totalWT = 0;

    printf("\n══════════════════════════════════════════════════════════\n");
    printf("  %s\n", title);
    printf("══════════════════════════════════════════════════════════\n");
    printf("%-5s %-5s %-5s %-5s %-5s %-5s %-5s %-5s\n",
           "PID", "Q", "AT", "BT", "PRI", "CT", "TAT", "WT");
    printf("──────────────────────────────────────────────────────────\n");

    for (int i = 0; i < n; i++) {
        printf("P%-4d %-5d %-5d %-5d %-5d %-5d %-5d %-5d\n",
               p[i].pid, p[i].queue, p[i].at, p[i].bt,
               (p[i].queue == 1) ? p[i].priority : 0,
               p[i].ct, p[i].tat, p[i].wt);
        totalTAT += p[i].tat;
        totalWT  += p[i].wt;
    }

    printf("──────────────────────────────────────────────────────────\n");
    printf("Average TAT = %.2f\n", totalTAT / n);
    printf("Average WT  = %.2f\n", totalWT  / n);
}

/* ─────────────────────────────────────────────
   Input helper
───────────────────────────────────────────── */
void inputProcesses(Process p[], int n) {
    for (int i = 0; i < n; i++) {
        p[i].pid       = i + 1;
        p[i].completed = 0;
        printf("\nProcess P%d:\n", i + 1);
        printf("  Arrival Time : "); scanf("%d", &p[i].at);
        printf("  Burst Time   : "); scanf("%d", &p[i].bt);
        printf("  Queue (1/2)  : "); scanf("%d", &p[i].queue);
        if (p[i].queue == 1) {
            printf("  Priority     : "); scanf("%d", &p[i].priority);
        } else {
            p[i].priority = 0;
        }
        p[i].rem = p[i].bt;
    }
}

/* ─────────────────────────────────────────────
   Check if any Queue-1 process is ready
───────────────────────────────────────────── */
int queue1Ready(Process p[], int n, int currentTime) {
    for (int i = 0; i < n; i++)
        if (!p[i].completed && p[i].queue == 1 && p[i].at <= currentTime)
            return 1;
    return 0;
}

/* ─────────────────────────────────────────────
   a) Non-Preemptive MLQ
   Once a process starts, it runs to completion.
   But Queue 1 is always checked before Queue 2.
───────────────────────────────────────────── */
void mlqNonPreemptive(Process p[], int n) {
    int currentTime = 0, done = 0;
    Process proc[MAX];
    memcpy(proc, p, sizeof(Process) * n);

    while (done < n) {
        int selected = -1;

        /* ── Queue 1: Priority Scheduling (non-preemptive) ── */
        int minPri = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!proc[i].completed && proc[i].queue == 1
                    && proc[i].at <= currentTime
                    && proc[i].priority < minPri) {
                minPri   = proc[i].priority;
                selected = i;
            }
        }

        /* ── Queue 2: FCFS (only if Queue 1 empty) ── */
        if (selected == -1) {
            int minAT = INT_MAX;
            for (int i = 0; i < n; i++) {
                if (!proc[i].completed && proc[i].queue == 2
                        && proc[i].at <= currentTime
                        && proc[i].at < minAT) {
                    minAT    = proc[i].at;
                    selected = i;
                }
            }
        }

        if (selected == -1) {
            currentTime++;
            continue;
        }

        /* Execute to completion (non-preemptive) */
        currentTime          += proc[selected].bt;
        proc[selected].ct     = currentTime;
        proc[selected].tat    = proc[selected].ct - proc[selected].at;
        proc[selected].wt     = proc[selected].tat - proc[selected].bt;
        proc[selected].completed = 1;
        done++;
    }

    printResults(proc, n, "MLQ Non-Preemptive — Results");
}

/* ─────────────────────────────────────────────
   b) Preemptive MLQ
   Queue 1 can preempt a running Queue 2 process.
   Within Queue 1: Priority scheduling (preemptive).
   Within Queue 2: FCFS (non-preemptive within queue,
                   but preemptable by Queue 1).
───────────────────────────────────────────── */
void mlqPreemptive(Process p[], int n) {
    int currentTime = 0, done = 0;
    Process proc[MAX];
    memcpy(proc, p, sizeof(Process) * n);

    while (done < n) {
        int selected = -1;

        /* ── Queue 1: Preemptive Priority ── */
        int minPri = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!proc[i].completed && proc[i].queue == 1
                    && proc[i].at <= currentTime
                    && proc[i].priority < minPri) {
                minPri   = proc[i].priority;
                selected = i;
            }
        }

        /* ── Queue 2: FCFS, only if Queue 1 empty ── */
        if (selected == -1) {
            int minAT = INT_MAX;
            for (int i = 0; i < n; i++) {
                if (!proc[i].completed && proc[i].queue == 2
                        && proc[i].at <= currentTime
                        && proc[i].at < minAT) {
                    minAT    = proc[i].at;
                    selected = i;
                }
            }
        }

        if (selected == -1) {
            currentTime++;
            continue;
        }

        /* Run 1 time unit */
        proc[selected].rem--;
        currentTime++;

        if (proc[selected].rem == 0) {
            proc[selected].ct  = currentTime;
            proc[selected].tat = proc[selected].ct  - proc[selected].at;
            proc[selected].wt  = proc[selected].tat - proc[selected].bt;
            proc[selected].completed = 1;
            done++;
        }
    }

    printResults(proc, n, "MLQ Preemptive — Results");
}

/* ─────────────────────────────────────────────
   main
───────────────────────────────────────────── */
int main() {
    int n, choice;
    Process p[MAX];

    printf("╔══════════════════════════════════════════╗\n");
    printf("║   Multilevel Queue (MLQ) Scheduler       ║\n");
    printf("╚══════════════════════════════════════════╝\n");
    printf("1. Non-Preemptive MLQ\n");
    printf("2. Preemptive MLQ\n");
    printf("3. Both\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    printf("Enter number of processes: ");
    scanf("%d", &n);

    inputProcesses(p, n);

    if (choice == 1 || choice == 3) mlqNonPreemptive(p, n);
    if (choice == 2 || choice == 3) mlqPreemptive(p, n);

    return 0;
}
