
#include <iostream>
using namespace std;

int main()
{
    int n;

    // Read the number of vertices
    cout << "Enter number of vertices: ";
    cin >> n;

    // Create an adjacency matrix
    int graph[10][10];

    // Read the adjacency matrix
    cout << "Enter the adjacency matrix:\n";
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> graph[i][j];
        }
    }

    // Array to track selected vertices
    int selected[10] = {0};

    // Start from vertex 0
    selected[0] = 1;

    int edges = 0;       // Number of MST edges
    int totalCost = 0;   // Total MST cost

    cout << "\nEdges in Minimum Spanning Tree:\n";

    // MST contains exactly n-1 edges
    while (edges < n - 1)
    {
        int min = 9999;  // Initialize minimum weight
        int x = 0, y = 0;

        // Find the minimum edge connecting
        // a selected vertex to an unselected vertex
        for (int i = 0; i < n; i++)
        {
            if (selected[i] == 1)
            {
                for (int j = 0; j < n; j++)
                {
                    if (selected[j] == 0 && graph[i][j] != 0)
                    {
                        if (graph[i][j] < min)
                        {
                            min = graph[i][j];
                            x = i;
                            y = j;
                        }
                    }
                }
            }
        }

        // Display the selected edge and its weight
        cout << x << " - " << y << " : " << min << endl;

        // Add edge weight to total cost
        totalCost += min;

        // Mark the new vertex as selected
        selected[y] = 1;

        // Increase the edge count
        edges++;
    }

    // Display the total minimum cost
    cout << "Minimum Cost = " << totalCost << endl;

    return 0;
}
