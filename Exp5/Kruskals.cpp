#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, weight;
};

// Sorting edges based on weight
bool compare(Edge a, Edge b) {
    return a.weight < b.weight;
}

// Find parent (DSU)
int findParent(int v, vector<int> &parent) {
    if (parent[v] == v) return v;
    return parent[v] = findParent(parent[v], parent);
}

// Union
void unionSet(int a, int b, vector<int> &parent, vector<int> &rank) {
    a = findParent(a, parent);
    b = findParent(b, parent);

    if (rank[a] < rank[b]) parent[a] = b;
    else if (rank[b] < rank[a]) parent[b] = a;
    else {
        parent[b] = a;
        rank[a]++;
    }
}

int main() {
    int n, e;
    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> e;

    vector<Edge> edges(e);

    cout << "Enter u v weight for each edge:\n";
    for (int i = 0; i < e; i++)
        cin >> edges[i].u >> edges[i].v >> edges[i].weight;

    sort(edges.begin(), edges.end(), compare);

    vector<int> parent(n), rank(n, 0);
    for (int i = 0; i < n; i++)
        parent[i] = i;

    int totalCost = 0;

    cout << "\nEdges in MST (Kruskal’s):\n";

    for (auto &edge : edges) {
        int pu = findParent(edge.u, parent);
        int pv = findParent(edge.v, parent);

        if (pu != pv) {  
            cout << edge.u << " - " << edge.v << " : " << edge.weight << endl;
            totalCost += edge.weight;
            unionSet(pu, pv, parent, rank);
        }
    }

    cout << "Total Minimum Cost = " << totalCost;

    return 0;
}
