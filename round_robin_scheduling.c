/*
 * ROUND ROBIN (RR) SCHEDULING
 *
 * - Preemptive by nature
 * - Each process gets a fixed Time Quantum (TQ)
 * - If a process doesn't finish in TQ, it goes to the back of the ready queue
 * - Ready queue is FIFO; newly arrived processes join at arrival time
 */

#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int pid, at, bt, rem;
    int ct, tat, wt;
    int completed;
    int inQueue;    /* flag: currently in the ready queue */
} Process;

/* ─── Circular queue for ready queue ─── */
int queue[MAX * 10];
int front = 0, rear = 0;

void enqueue(int pid) { queue[rear++] = pid; }
int  dequeue()        { return queue[front++]; }
int  isEmpty()        { return front == rear; }

/* ─── Print Table ─── */
void printTable(Process p[], int n) {
    float totalTAT = 0, totalWT = 0;

    printf("\n══════════════════════════════════════════\n");
    printf("  Round Robin — Results\n");
    printf("══════════════════════════════════════════\n");
    printf("%-6s %-6s %-6s %-6s %-6s %-6s\n",
           "PID", "AT", "BT", "CT", "TAT", "WT");
    printf("──────────────────────────────────────────\n");

    for (int i = 0; i < n; i++) {
        printf("P%-5d %-6d %-6d %-6d %-6d %-6d\n",
               p[i].pid, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
        totalTAT += p[i].tat;
        totalWT  += p[i].wt;
    }

    printf("──────────────────────────────────────────\n");
    printf("Average TAT = %.2f\n", totalTAT / n);
    printf("Average WT  = %.2f\n", totalWT  / n);
}

/* ─── Round Robin Simulation ─── */
void roundRobin(Process p[], int n, int tq) {
    int currentTime = 0, done = 0;

    /* Reset queue pointers */
    front = rear = 0;

    /* Enqueue all processes that arrive at time 0 */
    for (int i = 0; i < n; i++) {
        if (p[i].at == 0) {
            enqueue(i);
            p[i].inQueue = 1;
        }
    }

    /* If nothing at time 0, advance to first arrival */
    if (isEmpty()) {
        int minAT = p[0].at;
        for (int i = 1; i < n; i++) if (p[i].at < minAT) minAT = p[i].at;
        currentTime = minAT;
        for (int i = 0; i < n; i++) {
            if (p[i].at == currentTime) { enqueue(i); p[i].inQueue = 1; }
        }
    }

    while (done < n) {

        if (isEmpty()) {
            /* CPU idle: jump to next arrival */
            int nextAT = -1;
            for (int i = 0; i < n; i++) {
                if (!p[i].completed && !p[i].inQueue) {
                    if (nextAT == -1 || p[i].at < nextAT) nextAT = p[i].at;
                }
            }
            if (nextAT == -1) break;  /* shouldn't happen */
            currentTime = nextAT;
            for (int i = 0; i < n; i++) {
                if (!p[i].completed && !p[i].inQueue && p[i].at <= currentTime) {
                    enqueue(i); p[i].inQueue = 1;
                }
            }
            continue;
        }

        int idx = dequeue();   /* current process index */

        /* Run for min(tq, rem) */
        int runFor = (p[idx].rem < tq) ? p[idx].rem : tq;
        p[idx].rem  -= runFor;
        currentTime += runFor;

        /* Enqueue newly arrived processes BEFORE re-enqueuing current */
        for (int i = 0; i < n; i++) {
            if (!p[i].completed && !p[i].inQueue && p[i].at <= currentTime) {
                enqueue(i); p[i].inQueue = 1;
            }
        }

        if (p[idx].rem == 0) {
            /* Process finished */
            p[idx].ct  = currentTime;
            p[idx].tat = p[idx].ct  - p[idx].at;
            p[idx].wt  = p[idx].tat - p[idx].bt;
            p[idx].completed = 1;
            done++;
        } else {
            /* Not done: put back at rear of queue */
            enqueue(idx);
        }
    }

    printTable(p, n);
}

/* ─── main ─── */
int main() {
    int n, tq;
    Process p[MAX];

    printf("╔══════════════════════════════════════════╗\n");
    printf("║      Round Robin Scheduling Simulator    ║\n");
    printf("╚══════════════════════════════════════════╝\n");

    printf("Enter number of processes : ");
    scanf("%d", &n);
    printf("Enter Time Quantum (TQ)   : ");
    scanf("%d", &tq);

    for (int i = 0; i < n; i++) {
        p[i].pid       = i + 1;
        p[i].completed = 0;
        p[i].inQueue   = 0;
        printf("\nProcess P%d:\n", i+1);
        printf("  Arrival Time : "); scanf("%d", &p[i].at);
        printf("  Burst Time   : "); scanf("%d", &p[i].bt);
        p[i].rem = p[i].bt;
    }

    roundRobin(p, n, tq);

    return 0;
}
