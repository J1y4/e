#include <stdio.h>
#include <stdbool.h>

#define MAX 20

int graph[MAX][MAX]; // Adjacency matrix for RAG
bool visited[MAX];
bool recStack[MAX];
int totalNodes;

// Function to detect cycle using DFS
bool detectCycle(int v)
{
    if (!visited[v])
    {
        visited[v] = true;
        recStack[v] = true;

        for (int i = 0; i < totalNodes; i++)
        {
            if (graph[v][i])
            {
                if (!visited[i] && detectCycle(i))
                    return true;
                else if (recStack[i])
                    return true;
            }
        }
        recStack[v] = false;
    }

    return false;
}

int main()
{
    int p, r;
    int alloc, req;

    printf("Enter number of processes: ");
    scanf("%d", &p);

    printf("Enter number of resources: ");
    scanf("%d", &r);

    totalNodes = p + r;

    // Initialize graph
    for (int i = 0; i < totalNodes; i++)
        for (int j = 0; j < totalNodes; j++)
            graph[i][j] = 0;

    // Allocation edges (Resource -> Process)
    printf("\nEnter Allocation Matrix (P x R):\n");
    for (int i = 0; i < p; i++)
    {
        for (int j = 0; j < r; j++)
        {
            scanf("%d", &alloc);
            if (alloc == 1)
            {
                graph[p + j][i] = 1; // Resource -> Process
            }
        }
    }

    // Request edges (Process -> Resource)
    printf("\nEnter Request Matrix (P x R):\n");
    for (int i = 0; i < p; i++)
    {
        for (int j = 0; j < r; j++)
        {
            scanf("%d", &req);
            if (req == 1)
            {
                graph[i][p + j] = 1; // Process -> Resource
            }
        }
    }

    // Initialize visited arrays
    for (int i = 0; i < totalNodes; i++)
    {
        visited[i] = false;
        recStack[i] = false;
    }

    // Check for cycles
    bool deadlock = false;

    for (int i = 0; i < totalNodes; i++)
    {
        if (detectCycle(i))
        {
            deadlock = true;
            break;
        }
    }

    if (deadlock)
        printf("\nDeadlock detected in the system.\n");
    else
        printf("\nSystem is in Deadlock-Free State.\n");

    return 0;
}