/*
 * PRIORITY SCHEDULING
 * a) Non-Preemptive
 * b) Preemptive
 *
 * Lower priority number = Higher priority
 * Tie-break: earlier Arrival Time wins
 */

#include <stdio.h>
#include <limits.h>
#include <string.h>

#define MAX 100

typedef struct {
    int pid, at, bt, rem, priority;
    int ct, tat, wt;
    int completed;
} Process;

/* ─── Input ─── */
void inputProcesses(Process p[], int n) {
    for (int i = 0; i < n; i++) {
        p[i].pid       = i + 1;
        p[i].completed = 0;
        printf("\nProcess P%d:\n", i+1);
        printf("  Arrival Time : "); scanf("%d", &p[i].at);
        printf("  Burst Time   : "); scanf("%d", &p[i].bt);
        printf("  Priority     : "); scanf("%d", &p[i].priority);
        p[i].rem = p[i].bt;
    }
}

/* ─── Print Table ─── */
void printTable(Process p[], int n, const char *title) {
    float totalTAT = 0, totalWT = 0;

    printf("\n══════════════════════════════════════════════════\n");
    printf("  %s\n", title);
    printf("══════════════════════════════════════════════════\n");
    printf("%-6s %-6s %-6s %-6s %-6s %-6s %-6s\n",
           "PID", "AT", "BT", "PRI", "CT", "TAT", "WT");
    printf("──────────────────────────────────────────────────\n");

    for (int i = 0; i < n; i++) {
        printf("P%-5d %-6d %-6d %-6d %-6d %-6d %-6d\n",
               p[i].pid, p[i].at, p[i].bt, p[i].priority,
               p[i].ct, p[i].tat, p[i].wt);
        totalTAT += p[i].tat;
        totalWT  += p[i].wt;
    }

    printf("──────────────────────────────────────────────────\n");
    printf("Average TAT = %.2f\n", totalTAT / n);
    printf("Average WT  = %.2f\n", totalWT  / n);
}

/* ─────────────────────────────────────────────
   a) Non-Preemptive Priority Scheduling
      At each scheduling point, pick the arrived
      process with the highest priority (lowest number).
      Run it to completion.
───────────────────────────────────────────── */
void priorityNonPreemptive(Process src[], int n) {
    Process p[MAX];
    memcpy(p, src, sizeof(Process) * n);

    int currentTime = 0, done = 0;

    while (done < n) {
        int selected = -1;
        int minPri   = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (!p[i].completed && p[i].at <= currentTime) {
                if (p[i].priority < minPri ||
                   (p[i].priority == minPri && p[i].at < p[selected].at)) {
                    minPri   = p[i].priority;
                    selected = i;
                }
            }
        }

        if (selected == -1) { currentTime++; continue; }

        /* Run to completion */
        currentTime        += p[selected].bt;
        p[selected].ct      = currentTime;
        p[selected].tat     = p[selected].ct  - p[selected].at;
        p[selected].wt      = p[selected].tat - p[selected].bt;
        p[selected].completed = 1;
        done++;
    }

    printTable(p, n, "Priority Scheduling — Non-Preemptive");
}

/* ─────────────────────────────────────────────
   b) Preemptive Priority Scheduling
      Every clock tick, pick the arrived process
      with highest priority. The current process is
      preempted immediately if a higher-priority
      process arrives.
───────────────────────────────────────────── */
void priorityPreemptive(Process src[], int n) {
    Process p[MAX];
    memcpy(p, src, sizeof(Process) * n);

    int currentTime = 0, done = 0;

    while (done < n) {
        int selected = -1;
        int minPri   = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (!p[i].completed && p[i].at <= currentTime) {
                if (p[i].priority < minPri ||
                   (p[i].priority == minPri && selected != -1 && p[i].at < p[selected].at)) {
                    minPri   = p[i].priority;
                    selected = i;
                }
            }
        }

        if (selected == -1) { currentTime++; continue; }

        /* Run 1 unit */
        p[selected].rem--;
        currentTime++;

        if (p[selected].rem == 0) {
            p[selected].ct  = currentTime;
            p[selected].tat = p[selected].ct  - p[selected].at;
            p[selected].wt  = p[selected].tat - p[selected].bt;
            p[selected].completed = 1;
            done++;
        }
    }

    printTable(p, n, "Priority Scheduling — Preemptive");
}

/* ─── main ─── */
int main() {
    int n, choice;
    Process p[MAX];

    printf("╔══════════════════════════════════════════╗\n");
    printf("║      Priority Scheduling Simulator       ║\n");
    printf("╚══════════════════════════════════════════╝\n");
    printf("1. Non-Preemptive\n2. Preemptive\n3. Both\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    printf("Enter number of processes: ");
    scanf("%d", &n);

    inputProcesses(p, n);

    if (choice == 1 || choice == 3) priorityNonPreemptive(p, n);
    if (choice == 2 || choice == 3) priorityPreemptive(p, n);

    return 0;
}
