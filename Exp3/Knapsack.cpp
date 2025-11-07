#include <iostream>
#include <algorithm>
using namespace std;

// Structure to store weight and profit
struct Item {
    float weight, profit;
};

// Function to compare items by profit/weight ratio
bool compare(Item a, Item b) {
    float r1 = a.profit / a.weight;
    float r2 = b.profit / b.weight;
    return r1 > r2; // Sort in descending order of ratio
}

int main() {
    int n;
    float capacity;

    cout << "Enter number of items: ";
    cin >> n;

    Item items[n];

    cout << "Enter profit and weight of each item:\n";
    for (int i = 0; i < n; i++) {
        cin >> items[i].profit >> items[i].weight;
    }

    cout << "Enter knapsack capacity: ";
    cin >> capacity;

    // Sort items by profit/weight ratio
    sort(items, items + n, compare);

    float totalProfit = 0.0;

    for (int i = 0; i < n; i++) {
        if (items[i].weight <= capacity) {
            // Take full item
            totalProfit += items[i].profit;
            capacity -= items[i].weight;
        } else {
            // Take fractional part
            float fraction = capacity / items[i].weight;
            totalProfit += items[i].profit * fraction;
            break; // Knapsack is full
        }
    }

    cout << "Maximum Profit = " << totalProfit;

    return 0;
}
