
#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

struct Edge {
    int u, v, w;
};

int main() {
    int V, E;
    cin >> V >> E;

    vector<Edge> edges(E);

    for (int i = 0; i < E; i++)
        cin >> edges[i].u >> edges[i].v >> edges[i].w;

    int src;
    cin >> src;

    vector<int> dist(V, INF);
    dist[src] = 0;

    // Relax V-1 times
    for (int i = 1; i < V; i++) {
        for (auto e : edges) {
            if (dist[e.u] != INF &&
                dist[e.u] + e.w < dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
            }
        }
    }

    // Negative cycle check
    for (auto e : edges) {
        if (dist[e.u] != INF &&
            dist[e.u] + e.w < dist[e.v]) {
            cout << "Negative Cycle";
            return 0;
        }
    }

    for (int i = 0; i < V; i++)
        cout << i << " : " << dist[i] << endl;

    return 0;
}
