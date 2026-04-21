#include <stdio.h>
#define MAX 50

void printFrames(int frames[], int f) {
    for (int i = 0; i < f; i++) {
        if (frames[i] == -1) printf("- ");
        else printf("%d ", frames[i]);
    }
    printf("\n");
}

//////////////// FIFO //////////////////
int FIFO(int pages[], int n, int f) {
    int frames[MAX], index = 0, faults = 0;

    for (int i = 0; i < f; i++) frames[i] = -1;

    for (int i = 0; i < n; i++) {
        int found = 0;

        for (int j = 0; j < f; j++)
            if (frames[j] == pages[i]) found = 1;

        if (!found) {
            frames[index] = pages[i];
            index = (index + 1) % f;
            faults++;
        }
    }
    return faults;
}

//////////////// LRU //////////////////
int LRU(int pages[], int n, int f) {
    int frames[MAX], time[MAX], faults = 0, counter = 0;

    for (int i = 0; i < f; i++) {
        frames[i] = -1;
        time[i] = 0;
    }

    for (int i = 0; i < n; i++) {
        int found = 0, pos = -1;

        for (int j = 0; j < f; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                time[j] = ++counter;
            }
        }

        if (!found) {
            for (int j = 0; j < f; j++)
                if (frames[j] == -1) { pos = j; break; }

            if (pos == -1) {
                pos = 0;
                for (int j = 1; j < f; j++)
                    if (time[j] < time[pos]) pos = j;
            }

            frames[pos] = pages[i];
            time[pos] = ++counter;
            faults++;
        }
    }
    return faults;
}

//////////////// OPTIMAL //////////////////
int Optimal(int pages[], int n, int f) {
    int frames[MAX], faults = 0;

    for (int i = 0; i < f; i++) frames[i] = -1;

    for (int i = 0; i < n; i++) {
        int found = 0;

        for (int j = 0; j < f; j++)
            if (frames[j] == pages[i]) found = 1;

        if (!found) {
            int pos = -1, farthest = i;

            for (int j = 0; j < f; j++) {
                int k;
                for (k = i + 1; k < n; k++)
                    if (frames[j] == pages[k]) break;

                if (k > farthest) {
                    farthest = k;
                    pos = j;
                }

                if (k == n) { pos = j; break; }
            }

            if (pos == -1) pos = 0;

            frames[pos] = pages[i];
            faults++;
        }
    }
    return faults;
}

//////////////// LFU //////////////////
int LFU(int pages[], int n, int f) {
    int frames[MAX], freq[100] = {0}, age[MAX];
    int faults = 0, time = 0;

    for (int i = 0; i < f; i++) {
        frames[i] = -1;
        age[i] = 0;
    }

    for (int i = 0; i < n; i++) {
        int page = pages[i];
        freq[page]++;
        int found = 0;

        for (int j = 0; j < f; j++)
            if (frames[j] == page) found = 1;

        if (!found) {
            int pos = -1;

            for (int j = 0; j < f; j++)
                if (frames[j] == -1) { pos = j; break; }

            if (pos == -1) {
                pos = 0;
                for (int j = 1; j < f; j++) {
                    if (freq[frames[j]] < freq[frames[pos]] ||
                       (freq[frames[j]] == freq[frames[pos]] && age[j] < age[pos]))
                        pos = j;
                }
            }

            frames[pos] = page;
            age[pos] = time++;
            faults++;
        }
    }
    return faults;
}

//////////////// MAIN //////////////////
int main() {
    int pages[MAX], n, f;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter pages: ");
    for (int i = 0; i < n; i++) scanf("%d", &pages[i]);

    printf("\nFIFO (Belady Test):\n");
    printf("3 Frames = %d\n", FIFO(pages, n, 3));
    printf("4 Frames = %d\n", FIFO(pages, n, 4));
    printf("5 Frames = %d\n", FIFO(pages, n, 5));

    printf("\nEnter frames for LRU: ");
    scanf("%d", &f);
    printf("LRU Faults = %d\n", LRU(pages, n, f));

    printf("\nEnter frames for Optimal: ");
    scanf("%d", &f);
    printf("Optimal Faults = %d\n", Optimal(pages, n, f));

    printf("\nEnter frames for LFU: ");
    scanf("%d", &f);
    printf("LFU Faults = %d\n", LFU(pages, n, f));

    return 0;
}