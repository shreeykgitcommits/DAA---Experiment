#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
    int n;
    cout << "Enter number of files: ";
    cin >> n;

    priority_queue<int, vector<int>, greater<int>> minHeap;

    cout << "Enter the size of each file:\n";
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        minHeap.push(x);
    }

    int totalCost = 0;

    // Keep merging until one file remains
    while (minHeap.size() > 1) {
        int file1 = minHeap.top();
        minHeap.pop();

        int file2 = minHeap.top();
        minHeap.pop();

        int mergeCost = file1 + file2;
        totalCost += mergeCost;

        minHeap.push(mergeCost); // Add merged file back
    }

    cout << "Minimum total cost of merging = " << totalCost;

    return 0;
}
