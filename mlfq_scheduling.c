/*
 * Program 3: Multilevel Feedback Queue (MLFQ) Scheduling
 *
 * Queue 1 (Highest) → Round Robin, TQ = 2
 * Queue 2           → Round Robin, TQ = 4
 * Queue 3 (Lowest)  → FCFS
 *
 * Rules:
 *  - All new processes enter Queue 1
 *  - Full TQ in Q1 → demote to Q2
 *  - Full TQ in Q2 → demote to Q3
 *  - Higher-priority queue preempts lower-priority queue
 */

#include <stdio.h>
#include <string.h>
#include <limits.h>

#define MAX      100
#define TQ1      2
#define TQ2      4
#define QUEUES   3

typedef struct {
    int pid;
    int at;          /* Arrival Time    */
    int bt;          /* Burst Time      */
    int rem;         /* Remaining Time  */
    int currentQ;    /* Current queue (1,2,3) */
    int ct;          /* Completion Time */
    int tat;
    int wt;
    int completed;
    int entered;     /* entered the scheduler at least once? */
} Process;

/* ─────────────────────────────────────────────
   Print results
───────────────────────────────────────────── */
void printResults(Process p[], int n) {
    float totalTAT = 0, totalWT = 0;

    printf("\n══════════════════════════════════════════════════════\n");
    printf("  Multilevel Feedback Queue (MLFQ) — Results\n");
    printf("══════════════════════════════════════════════════════\n");
    printf("%-5s %-5s %-5s %-5s %-5s %-5s\n",
           "PID", "AT", "BT", "CT", "TAT", "WT");
    printf("──────────────────────────────────────────────────────\n");

    for (int i = 0; i < n; i++) {
        printf("P%-4d %-5d %-5d %-5d %-5d %-5d\n",
               p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
        totalTAT += p[i].tat;
        totalWT  += p[i].wt;
    }

    printf("──────────────────────────────────────────────────────\n");
    printf("Average TAT = %.2f\n", totalTAT / n);
    printf("Average WT  = %.2f\n", totalWT  / n);
}

/* ─────────────────────────────────────────────
   Check if any process in a higher-priority
   queue has arrived and is ready.
───────────────────────────────────────────── */
int higherQueueReady(Process p[], int n, int currentTime, int currentQueue) {
    for (int q = 1; q < currentQueue; q++) {
        for (int i = 0; i < n; i++) {
            if (!p[i].completed && p[i].currentQ == q && p[i].at <= currentTime)
                return 1;
        }
    }
    return 0;
}

/* ─────────────────────────────────────────────
   MLFQ main simulation
───────────────────────────────────────────── */
void mlfq(Process p[], int n) {
    int currentTime = 0, done = 0;

    while (done < n) {

        /* ── Promote newly arrived processes to Q1 ──
           (processes start in Q1; this handles initial assignment) */
        for (int i = 0; i < n; i++) {
            if (!p[i].completed && !p[i].entered && p[i].at <= currentTime) {
                p[i].currentQ = 1;
                p[i].entered  = 1;
            }
        }

        /* ── Find the best candidate to run ── */
        int selected = -1;

        for (int q = 1; q <= QUEUES && selected == -1; q++) {
            /* Find earliest-arrived ready process in this queue */
            int minAT = INT_MAX;
            for (int i = 0; i < n; i++) {
                if (!p[i].completed && p[i].entered
                        && p[i].currentQ == q
                        && p[i].at <= currentTime
                        && p[i].at < minAT) {
                    minAT    = p[i].at;
                    selected = i;
                }
            }
        }

        if (selected == -1) {
            /* CPU idle */
            currentTime++;

            /* Re-check arrivals */
            for (int i = 0; i < n; i++) {
                if (!p[i].completed && !p[i].entered && p[i].at <= currentTime) {
                    p[i].currentQ = 1;
                    p[i].entered  = 1;
                }
            }
            continue;
        }

        int q  = p[selected].currentQ;
        int tq = (q == 1) ? TQ1 : (q == 2) ? TQ2 : INT_MAX; /* Q3: FCFS = run to end */

        /* ── Run for min(tq, rem) time units, with preemption check ── */
        int ranFor = 0;
        int preempted = 0;

        while (ranFor < tq && p[selected].rem > 0) {
            p[selected].rem--;
            currentTime++;
            ranFor++;

            /* Check if a newly arrived process has higher priority */
            /* Also promote any new arrivals */
            for (int i = 0; i < n; i++) {
                if (!p[i].completed && !p[i].entered && p[i].at <= currentTime) {
                    p[i].currentQ = 1;
                    p[i].entered  = 1;
                }
            }

            if (p[selected].rem == 0) break; /* Finished */

            /* Preempt if higher-priority queue has a ready process */
            if (higherQueueReady(p, n, currentTime, q)) {
                preempted = 1;
                break;
            }
        }

        /* ── Process finished ── */
        if (p[selected].rem == 0) {
            p[selected].ct  = currentTime;
            p[selected].tat = p[selected].ct  - p[selected].at;
            p[selected].wt  = p[selected].tat - p[selected].bt;
            p[selected].completed = 1;
            done++;
        }
        /* ── Preempted before TQ expired: stay in same queue ── */
        else if (preempted) {
            /* Stay in current queue — will be re-scheduled later */
        }
        /* ── Used full TQ: demote ── */
        else if (ranFor == tq && !preempted) {
            if (q < QUEUES) {
                p[selected].currentQ = q + 1;
            }
            /* Q3 FCFS: can't demote further; stays in Q3 */
        }
    }

    printResults(p, n);
}

/* ─────────────────────────────────────────────
   main
───────────────────────────────────────────── */
int main() {
    int n;
    Process p[MAX];

    printf("╔══════════════════════════════════════════╗\n");
    printf("║  Multilevel Feedback Queue (MLFQ)        ║\n");
    printf("║  Q1: RR(TQ=2)  Q2: RR(TQ=4)  Q3: FCFS  ║\n");
    printf("╚══════════════════════════════════════════╝\n");

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        p[i].pid       = i + 1;
        p[i].completed = 0;
        p[i].entered   = 0;
        p[i].currentQ  = 0; /* Not yet entered */

        printf("\nProcess P%d:\n", i + 1);
        printf("  Arrival Time : "); scanf("%d", &p[i].at);
        printf("  Burst Time   : "); scanf("%d", &p[i].bt);
        p[i].rem = p[i].bt;
    }

    mlfq(p, n);

    return 0;
}
