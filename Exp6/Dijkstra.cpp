#include <iostream>
#include <climits>
using namespace std;

// Function to find the vertex with minimum distance
int minDistance(int dist[], bool visited[], int n) {
    int minVal = INT_MAX, minIndex = -1;

    for (int i = 0; i < n; i++) {
        if (!visited[i] && dist[i] < minVal) {
            minVal = dist[i];
            minIndex = i;
        }
    }
    return minIndex;
}

void dijkstra(int graph[20][20], int n, int src) {
    int dist[n];       // Stores shortest distance from src
    bool visited[n];   // Tracks visited vertices

    // Initialization
    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
        visited[i] = false;
    }

    dist[src] = 0;     // Distance to source is 0

    // Find shortest path for all vertices
    for (int i = 0; i < n - 1; i++) {
        int u = minDistance(dist, visited, n);
        visited[u] = true;

        // Update neighbors
        for (int v = 0; v < n; v++) {
            if (graph[u][v] != 0 && !visited[v] &&
                dist[u] != INT_MAX &&
                dist[u] + graph[u][v] < dist[v]) {

                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    // Print the result
    cout << "\nShortest distances from vertex " << src << ":\n";
    for (int i = 0; i < n; i++) {
        cout << "To vertex " << i << " = " << dist[i] << endl;
    }
}

int main() {
    int n, src;
    int graph[20][20];

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter adjacency matrix (0 for no edge):\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> graph[i][j];

    cout << "Enter source vertex: ";
    cin >> src;

    dijkstra(graph, n, src);

    return 0;
}
