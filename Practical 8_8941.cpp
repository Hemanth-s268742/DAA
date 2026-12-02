
#include <iostream>
#include <vector>
#include <queue>
#include <chrono>

using namespace std;
using namespace std::chrono;

class Graph
{
    int V;                       // Number of vertices
    vector<vector<int>> adj;     // Adjacency list

public:

    // Constructor to initialize the graph
    Graph(int vertices)
    {
        V = vertices;
        adj.resize(V);
    }

    // Add an undirected edge between two vertices
    void addEdge(int u, int v)
    {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Recursive function for DFS traversal
    void DFSUtil(int v, vector<bool> &visited)
    {
        visited[v] = true;       // Mark vertex as visited
        cout << v << " ";        // Print the vertex

        // Visit all unvisited neighboring vertices
        for (int neighbor : adj[v])
        {
            if (!visited[neighbor])
            {
                DFSUtil(neighbor, visited);
            }
        }
    }

    // Start DFS traversal from a given vertex
    void DFS(int start)
    {
        vector<bool> visited(V, false);

        DFSUtil(start, visited);
    }

    // BFS traversal using a queue
    void BFS(int start)
    {
        vector<bool> visited(V, false);
        queue<int> q;            // Create a queue

        visited[start] = true;
        q.push(start);           // Insert starting vertex

        // Continue until the queue becomes empty
        while (!q.empty())
        {
            int node = q.front(); // Get front vertex
            q.pop();              // Remove it from queue

            cout << node << " ";

            // Visit all unvisited neighboring vertices
            for (int neighbor : adj[node])
            {
                if (!visited[neighbor])
                {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
    }
};

int main()
{
    int V, E;

    // Read number of vertices
    cout << "Enter number of vertices: ";
    cin >> V;

    Graph g(V);

    // Read number of edges
    cout << "Enter number of edges: ";
    cin >> E;

    // Read edges and add them to the graph
    cout << "Enter edges (u v): ";

    for (int i = 0; i < E; i++)
    {
        int u, v;
        cin >> u >> v;

        g.addEdge(u, v);
    }

    int start;

    // Read starting vertex
    cout << "Enter starting vertex: ";
    cin >> start;

    // Start measuring DFS execution time
    auto startDFS = high_resolution_clock::now();

    cout << "\nDFS Traversal: ";
    g.DFS(start);

    // Stop measuring DFS execution time
    auto endDFS = high_resolution_clock::now();

    auto dfsTime =
        duration_cast<nanoseconds>(endDFS - startDFS);

    // Start measuring BFS execution time
    auto startBFS = high_resolution_clock::now();

    cout << "\nBFS Traversal: ";
    g.BFS(start);

    // Stop measuring BFS execution time
    auto endBFS = high_resolution_clock::now();

    auto bfsTime =
        duration_cast<nanoseconds>(endBFS - startBFS);

    // Display execution times
    cout << "\n\nExecution Time:";
    cout << "\nDFS: " << dfsTime.count() << " ns";
    cout << "\nBFS: " << bfsTime.count() << " ns";

    return 0;
}
