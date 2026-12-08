#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int adj[MAX][MAX];   // Adjacency matrix
int visited[MAX];    // Visited array

// Recursive Depth-First Search (DFS) function
void dfs(int vertex, int n) {
    visited[vertex] = 1;

    for (int i = 0; i < n; i++) {
        if (adj[vertex][i] == 1 && visited[i] == 0) {
            dfs(i, n);
        }
    }
}

// Function to check if the graph is connected
int isConnected(int n) {
    // Initialize all vertices as unvisited
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }

    // Perform DFS starting from vertex 0
    dfs(0, n);

    // Check if any vertex remains unvisited
    for (int i = 0; i < n; i++) {
        if (visited[i] == 0) {
            return 0; // Not connected
        }
    }
    return 1; // Connected
}

int main() {
    int n, edges, u, v;

    printf("Enter the number of vertices (max %d): ", MAX);
    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid number of vertices.\n");
        return 1;
    }

    // Initialize adjacency matrix to 0
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            adj[i][j] = 0;
        }
    }

    printf("Enter the number of edges: ");
    scanf("%d", &edges);

    printf("Enter %d edges (format: source destination, 0-indexed):\n", edges);
    for (int i = 0; i < edges; i++) {
        scanf("%d %d", &u, &v);
        if (u >= 0 && u < n && v >= 0 && v < n) {
            adj[u][v] = 1;
            adj[v][u] = 1; // Undirected graph
        } else {
            printf("Invalid edge! Vertices must be between 0 and %d.\n", n - 1);
            i--;
        }
    }

    if (isConnected(n)) {
        printf("\nResult: The given graph is CONNECTED.\n");
    } else {
        printf("\nResult: The given graph is NOT CONNECTED.\n");
    }

    return 0;
}
