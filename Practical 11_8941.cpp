
#include <iostream>
using namespace std;

// Define infinity value
#define INF 99999

// Main Function
int main()
{
    int n, dist[10][10];

    // Get the number of vertices
    cout << "Enter number of vertices: ";
    cin >> n;

    // Get the adjacency matrix
    cout << "Enter adjacency matrix:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> dist[i][j];

            // Replace 99999 with infinity
            if (dist[i][j] == 99999)
                dist[i][j] = INF;
        }
    }

    // Floyd-Warshall Algorithm
    // Check every vertex as an intermediate vertex
    for (int k = 0; k < n; k++)
    {
        // Select source vertex
        for (int i = 0; i < n; i++)
        {
            // Select destination vertex
            for (int j = 0; j < n; j++)
            {
                // Check if a shorter path is available
                if (dist[i][k] != INF && dist[k][j] != INF &&
                    dist[i][k] + dist[k][j] < dist[i][j])
                {
                    // Update the shortest distance
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }

    // Display the shortest distance matrix
    cout << "\nShortest distance matrix:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            // Display INF if no path exists
            if (dist[i][j] == INF)
                cout << "INF ";
            else
                cout << dist[i][j] << " ";
        }

        cout << endl;
    }

    // End the program
    return 0;
}
