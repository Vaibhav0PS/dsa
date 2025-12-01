/**
 *    author:  vaibhav 
 *    created: 05.11.2025 10:44:13 
**/

#include <bits/stdc++.h>
using namespace std;

// ---------- BFS Function ----------
void BFS(int start, vector<vector<int>> &adj, int n) {
    vector<bool> visited(n, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "BFS Traversal starting from vertex " << start << ": ";

    while (!q.empty()) {
        int node = q.front();
        q.pop();
        cout << node << " ";

        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
    cout << "\n";
}

// ---------- DFS Helper ----------
void DFSUtil(int node, vector<vector<int>> &adj, vector<bool> &visited) {
    visited[node] = true;
    cout << node << " ";

    for (int neighbor : adj[node]) {
        if (!visited[neighbor])
            DFSUtil(neighbor, adj, visited);
    }
}

// ---------- DFS Function ----------
void DFS(int start, vector<vector<int>> &adj, int n) {
    vector<bool> visited(n, false);
    cout << "DFS Traversal starting from vertex " << start << ": ";
    DFSUtil(start, adj, visited);
    cout << "\n";
}

// ---------- Main Function ----------
int main() {
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);

    int n, e;
    cout << "Enter number of vertices: ";
    cin >> n;
    cout << "Enter number of edges: ";
    cin >> e;

    vector<vector<int>> adj(n);

    cout << "Enter edges (u v):\n";
    for (int i = 0; i < e; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u); 
    }

    int start;
    cout << "Enter starting vertex: ";
    cin >> start;

    BFS(start, adj, n);
    DFS(start, adj, n);

    return 0;
}
