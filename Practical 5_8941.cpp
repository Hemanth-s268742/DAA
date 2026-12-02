
#include <iostream>
#include <algorithm>
using namespace std;

// Main Function
int main()
{
    int n, W;

    // Get the number of items
    cout << "Enter number of items: ";
    cin >> n;

    // Declare arrays for weights and values
    int weight[n], value[n];

    // Get the weight of each item
    cout << "Enter weights: ";

    for (int i = 0; i < n; i++)
        cin >> weight[i];

    // Get the value of each item
    cout << "Enter values: ";

    for (int i = 0; i < n; i++)
        cin >> value[i];

    // Get the maximum capacity of the knapsack
    cout << "Enter capacity: ";
    cin >> W;

    // Create DP table to store maximum profit
    int dp[n + 1][W + 1];

    // -------- KNAPSACK DYNAMIC PROGRAMMING --------

    // Check all items and capacities
    for (int i = 0; i <= n; i++)
    {
        for (int w = 0; w <= W; w++)
        {
            // Base condition: no items or zero capacity
            if (i == 0 || w == 0)
                dp[i][w] = 0;

            // Check if current item can fit in the knapsack
            else if (weight[i - 1] <= w)
            {
                // Choose maximum profit between including
                // and excluding the current item
                dp[i][w] = max(
                    value[i - 1] + dp[i - 1][w - weight[i - 1]],
                    dp[i - 1][w]
                );
            }

            // If item cannot fit, exclude it
            else
                dp[i][w] = dp[i - 1][w];
        }
    }

    // -------- DISPLAY MAXIMUM PROFIT --------

    // Display the maximum profit obtained
    cout << "\nMaximum Profit = " << dp[n][W] << endl;

    // -------- FIND SELECTED ITEMS --------

    cout << "Selected Items: ";

    int w = W;

    // Trace the DP table to find selected items
    for (int i = n; i > 0; i--)
    {
        // If value changes, current item is selected
        if (dp[i][w] != dp[i - 1][w])
        {
            cout << "Item " << i << " ";

            // Reduce remaining capacity
            w = w - weight[i - 1];
        }
    }

    // -------- DISPLAY SELECTED WEIGHTS --------

    cout << "\nSelected Weights: ";

    // Reset capacity
    w = W;

    // Find weights of selected items
    for (int i = n; i > 0; i--)
    {
        // Check whether current item was selected
        if (dp[i][w] != dp[i - 1][w])
        {
            // Display selected item's weight
            cout << weight[i - 1] << " ";

            // Update remaining capacity
            w = w - weight[i - 1];
        }
    }

    cout << endl;

    // End the program
    return 0;
}
