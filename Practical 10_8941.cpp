
#include <iostream>
#include <algorithm>
using namespace std;

// Structure to store edge details
struct Edge
{
    int u, v, weight;
};

// Array to store parent of each vertex
int parent[10];

// Find the parent of a vertex
int find(int x)
{
    // If vertex is its own parent, return it
    if (parent[x] == x)
        return x;

    // Recursively find the root parent
    return find(parent[x]);
}

// Join two sets
void unite(int a, int b)
{
    // Find the roots of both vertices
    int rootA = find(a);
    int rootB = find(b);

    // Join the two sets
    parent[rootB] = rootA;
}

// Main Function
int main()
{
    int n, e;

    // Get the number of vertices
    cout << "Enter number of vertices: ";
    cin >> n;

    // Get the number of edges
    cout << "Enter number of edges: ";
    cin >> e;

    // Array to store all edges
    Edge edges[20];

    // Get source, destination and weight of edges
    cout << "Enter edges (source destination weight):\n";

    for (int i = 0; i < e; i++)
    {
        cin >> edges[i].u >> edges[i].v >> edges[i].weight;
    }

    // Sort edges in ascending order of weight
    sort(edges, edges + e, [](Edge a, Edge b)
    {
        return a.weight < b.weight;
    });

    // Initially every vertex is its own parent
    for (int i = 0; i < n; i++)
    {
        parent[i] = i;
    }

    // Initialize total cost and selected edge count
    int totalCost = 0;
    int count = 0;

    cout << "\nEdges in Minimum Spanning Tree:\n";

    // Select edges until MST contains n-1 edges
    for (int i = 0; i < e && count < n - 1; i++)
    {
        // Find the roots of source and destination
        int rootU = find(edges[i].u);
        int rootV = find(edges[i].v);

        // Check whether the edge forms a cycle
        if (rootU != rootV)
        {
            // Print the selected edge and its weight
            cout << edges[i].u << " - "
                 << edges[i].v << " : "
                 << edges[i].weight << endl;

            // Add edge weight to total cost
            totalCost += edges[i].weight;

            // Join the two sets
            unite(rootU, rootV);

            // Increase selected edge count
            count++;
        }
    }

    // Display the minimum spanning tree cost
    cout << "Minimum Cost = " << totalCost << endl;

    // End the program
    return 0;
}
