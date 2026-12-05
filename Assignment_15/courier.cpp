#include <iostream>
using namespace std;

#define V 5

// BFS Traversal
void BFS(int graph[V][V], int start)
{
    int visited[V] = {0};
    int queue[V];
    int front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;

    cout << "Reachable Locations (BFS): ";

    while (front < rear)
    {
        int current = queue[front++];
        cout << current << " ";

        for (int i = 0; i < V; i++)
        {
            if (graph[current][i] != 0 && !visited[i])
            {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
    cout << endl;
}

// DFS Traversal
void DFS(int graph[V][V], int visited[], int start)
{
    cout << start << " ";
    visited[start] = 1;

    for (int i = 0; i < V; i++)
    {
        if (graph[start][i] != 0 && !visited[i])
        {
            DFS(graph, visited, i);
        }
    }
}

// Dijkstra's Algorithm
void dijkstra(int graph[V][V], int start)
{
    int dist[V], visited[V] = {0};

    for (int i = 0; i < V; i++)
        dist[i] = 9999;

    dist[start] = 0;

    for (int count = 0; count < V - 1; count++)
    {
        int min = 9999, u = -1;

        for (int i = 0; i < V; i++)
        {
            if (!visited[i] && dist[i] < min)
            {
                min = dist[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        visited[u] = 1;

        for (int i = 0; i < V; i++)
        {
            if (!visited[i] && graph[u][i] != 0 &&
                dist[u] + graph[u][i] < dist[i])
            {
                dist[i] = dist[u] + graph[u][i];
            }
        }
    }

    cout << "\nShortest Delivery Distances from Location "
         << start << ":\n";

    for (int i = 0; i < V; i++)
    {
        cout << "Location " << i << " = ";

        if (dist[i] == 9999)
            cout << "Not Reachable";
        else
            cout << dist[i];

        cout << endl;
    }
}

// Prim's Algorithm
void prim(int graph[V][V])
{
    int parent[V];
    int key[V];
    int mst[V] = {0};

    for (int i = 0; i < V; i++)
        key[i] = 9999;

    key[0] = 0;
    parent[0] = -1;

    for (int count = 0; count < V - 1; count++)
    {
        int min = 9999, u = -1;

        for (int i = 0; i < V; i++)
        {
            if (!mst[i] && key[i] < min)
            {
                min = key[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        mst[u] = 1;

        for (int i = 0; i < V; i++)
        {
            if (graph[u][i] != 0 && !mst[i] &&
                graph[u][i] < key[i])
            {
                parent[i] = u;
                key[i] = graph[u][i];
            }
        }
    }

    int cost = 0;

    cout << "\nMinimum Cost Transportation Network:\n";

    for (int i = 1; i < V; i++)
    {
        if (mst[i])
        {
            cout << "Location " << parent[i]
                 << " - Location " << i
                 << " = " << key[i] << endl;

            cost += key[i];
        }
    }

    cout << "Total Minimum Cost = " << cost << endl;
}

int main()
{
    // Delivery distance between locations
    int graph[V][V] = {
        {0, 2, 0, 6, 0},
        {2, 0, 3, 8, 5},
        {0, 3, 0, 0, 7},
        {6, 8, 0, 0, 9},
        {0, 5, 7, 9, 0}
    };

    cout << "COURIER DELIVERY ROUTE OPTIMIZATION\n";

    BFS(graph, 0);

    int visited[V] = {0};

    cout << "DFS Traversal: ";
    DFS(graph, visited, 0);
    cout << endl;

    dijkstra(graph, 0);

    prim(graph);

    return 0;
}
