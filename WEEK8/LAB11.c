#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int adj[MAX][MAX];   // Adjacency matrix to represent the graph
int visited[MAX];    // Array to track visited vertices
int queue[MAX];      // Queue for BFS traversal
int front = -1, rear = -1;

// Function to add an element to the queue
void enqueue(int vertex) {
    if (rear == MAX - 1) {
        printf("Queue Overflow\n");
        return;
    }
    if (front == -1) {
        front = 0;
    }
    queue[++rear] = vertex;
}

// Function to remove an element from the queue
int dequeue() {
    if (front == -1 || front > rear) {
        return -1;
    }
    return queue[front++];
}

// Breadth-First Search (BFS) function
void bfs(int startVertex, int n) {
    // Initialize visited array to 0 (unvisited)
    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }

    // Mark starting vertex as visited and enqueue it
    visited[startVertex] = 1;
    enqueue(startVertex);

    printf("BFS Traversal starting from vertex %d: ", startVertex);

    while (front != -1 && front <= rear) {
        int currentVertex = dequeue();
        printf("%d ", currentVertex);

        // Explore all adjacent vertices of currentVertex
        for (int i = 0; i < n; i++) {
            if (adj[currentVertex][i] == 1 && visited[i] == 0) {
                visited[i] = 1;
                enqueue(i);
            }
        }
    }
    printf("\n");
}

int main() {
    int n, edges, u, v, startVertex;

    printf("Enter the number of vertices (max %d): ", MAX);
    scanf("%d", &n);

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
            adj[v][u] = 1; // Remove this line if the graph is directed
        } else {
            printf("Invalid edge! Vertices must be between 0 and %d.\n", n - 1);
            i--;
        }
    }

    printf("Enter the starting vertex for BFS (0 to %d): ", n - 1);
    scanf("%d", &startVertex);

    if (startVertex >= 0 && startVertex < n) {
        bfs(startVertex, n);
    } else {
        printf("Invalid starting vertex.\n");
    }

    return 0;
}
