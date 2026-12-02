
#include <iostream>
using namespace std;

// Main Function
int main()
{
    // Declare cost matrix and visited array
    int n, cost[10][10], visited[10] = {0};

    // Start from city 0 and initialize total cost
    int current = 0, totalCost = 0;

    // Get the number of cities
    cout << "Enter number of cities: ";
    cin >> n;

    // Get the cost matrix
    cout << "Enter cost matrix:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> cost[i][j];
        }
    }

    // Mark the starting city as visited
    visited[current] = 1;

    // Display the starting city
    cout << "Path: " << current + 1;

    // Visit all remaining cities
    for (int count = 1; count < n; count++)
    {
        // Initialize next city and minimum cost
        int next = -1, minCost = 99999;

        // Find the nearest unvisited city
        for (int j = 0; j < n; j++)
        {
            // Check whether city is unvisited and has minimum cost
            if (!visited[j] && cost[current][j] < minCost)
            {
                minCost = cost[current][j];
                next = j;
            }
        }

        // Check if a valid next city exists
        if (next == -1)
        {
            cout << "\nNo complete tour exists.\n";
            return 0;
        }

        // Mark the selected city as visited
        visited[next] = 1;

        // Add travel cost to total cost
        totalCost += minCost;

        // Update current city
        current = next;

        // Display the selected city
        cout << " -> " << current + 1;
    }

    // Check whether return path to starting city exists
    if (cost[current][0] == 0)
    {
        cout << "\nNo return path to starting city.\n";
        return 0;
    }

    // Add the cost of returning to the starting city
    totalCost += cost[current][0];

    // Display the complete tour
    cout << " -> 1";

    // Display the total travelling cost
    cout << "\nMinimum cost (greedy tour): " << totalCost;

    // End the program
    return 0;
}
