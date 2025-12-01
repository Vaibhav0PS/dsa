/**
 *    author:  vaibhav  
 *    created: 2025-11-17 22:40:27
**/

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int INF = 1e9;

   
    struct MinHeap {
        int distHeap[1000];  
        int nodeHeap[1000];  
        int size;

        MinHeap() { size = 0; }

        void swapNodes(int a, int b) {
            swap(distHeap[a], distHeap[b]);
            swap(nodeHeap[a], nodeHeap[b]);
        }

        void push(int dist, int node) {
            size++;
            distHeap[size] = dist;
            nodeHeap[size] = node;

            int i = size;
            while (i > 1 && distHeap[i] < distHeap[i/2]) {
                swapNodes(i, i/2);
                i /= 2;
            }
        }

        int topNode() { return nodeHeap[1]; }
        int topDist() { return distHeap[1]; }

        void pop() {
            distHeap[1] = distHeap[size];
            nodeHeap[1] = nodeHeap[size];
            size--;

            int i = 1;
            while (true) {
                int left = 2*i;
                int right = 2*i + 1;
                int smallest = i;

                if (left <= size && distHeap[left] < distHeap[smallest])
                    smallest = left;

                if (right <= size && distHeap[right] < distHeap[smallest])
                    smallest = right;

                if (smallest != i) {
                    swapNodes(i, smallest);
                    i = smallest;
                } else break;
            }
        }

        bool empty() { return size == 0; }
    };

    int n, m;
    cout << "Enter number of nodes and edges: ";
    cin >> n >> m;

    vector<vector<pair<int,int>>> graph(n);

    cout << "Enter edges (u v w):\n";
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
    }

    int src;
    cout << "Enter source: ";
    cin >> src;

    vector<int> dist(n, INF);
    vector<int> visited(n, 0);

    dist[src] = 0;

    MinHeap pq;
    pq.push(0, src); 

    
    while (!pq.empty()) {
        int u = pq.topNode();
        int d = pq.topDist();
        pq.pop();

        if (visited[u]) continue;
        visited[u] = 1;

        for (auto edge : graph[u]) {
            int v = edge.first;
            int w = edge.second;

            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push(dist[v], v); 
        }
    }

    cout << "\nShortest distances from " << src << ":\n";
    for (int i = 0; i < n; i++) {
        if (dist[i] == INF) cout << "Node " << i << " : INF\n";
        else cout << "Node " << i << " : " << dist[i] << "\n";
    }

  }
  return 0;
}