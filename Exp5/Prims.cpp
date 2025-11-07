#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int findMinVertex(vector<int> &key, vector<bool> &mstSet, int n) {
    int minVal = INT_MAX, minIndex = -1;

    for (int i = 0; i < n; i++) {
        if (!mstSet[i] && key[i] < minVal) {
            minVal = key[i];
            minIndex = i;
        }
    }
    return minIndex;
}

int main() {
    int n;
    cout << "Enter number of vertices: ";
    cin >> n;

    int graph[20][20];
    cout << "Enter adjacency matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> graph[i][j];

    vector<int> parent(n);
    vector<int> key(n, INT_MAX);
    vector<bool> mstSet(n, false);

    key[0] = 0;      // Start from vertex 0
    parent[0] = -1;  // First node has no parent

    for (int i = 0; i < n - 1; i++) {
        int u = findMinVertex(key, mstSet, n);
        mstSet[u] = true;

        // Update keys of adjacent vertices
        for (int v = 0; v < n; v++) {
            if (graph[u][v] != 0 && !mstSet[v] && graph[u][v] < key[v]) {
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }

    int cost = 0;
    cout << "\nEdges in MST (Prim’s):\n";
    for (int i = 1; i < n; i++) {
        cout << parent[i] << " - " << i << " : " << graph[i][parent[i]] << endl;
        cost += graph[i][parent[i]];
    }

    cout << "Total Minimum Cost = " << cost;

    return 0;
}
