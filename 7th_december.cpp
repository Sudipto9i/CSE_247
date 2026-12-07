
/// Prim's Algorithm(MST)
/// Start at any node ,
/// always take the cheapest edge that reaches an unvisited node.
#include<bits/stdc++.h>
using namespace std;

struct Edge{
    int from, to, weight;
    bool operator<(const Edge& other) const{
        return weight > other.weight;
    }
};

void prim(int N , vector<vector<pair<int,int>>>&adj){
    vector<bool> visited(N+1, false);
    priority_queue<Edge> pq;
    vector<Edge> mst;
    int totalCost = 0;
    visited[1]=true;
    for(auto p : adj[1]){
        pq.push({1,p.first,p.second});
    }
    while(!pq.empty()&&(int)mst.size()<N-1){
        Edge cur = pq.top();
        pq.pop();
        if(visited[cur.to])
            continue;
        visited[cur.to]=true;
        mst.push_back(cur);
        totalCost += cur. weight;
        for(auto p : adj[cur.to]){
            if(!visited[p.first]){
                pq.push({cur.to,p.first,p.second});
            }
        }
    }
    cout<< "Prim's Edges: "<<endl;
    for(auto p : mst){
        cout<<p.from<<" - "
            <<p.to
            <<" ( Cost "<<p.weight<<")"<<endl;
    }
    cout<<"Total Cost : "<<totalCost<<endl;
}
int main(){
    int N , E;
    cin>> N >> E;
    vector<vector<pair<int,int>>>adj(N+1);
    for(int i=0 ; i< E ; i++){
        int u,v,w;
        cin>>u>>v>>w;
        adj[u].push_back({v,w});
        adj[v].push_back({u,w});
    }
    prim(N,adj);
    return 0;
}

#include<bits/stdc++.h>
using namespace std;

const int INF = 10000000000000000;

struct Edge{
    int u, v, w;
};

///----------------- Bellman-Ford--------------------------
void bellmanFord(int n, int src, vector<Edge>& edges){
    vector<int> dist(n+1,INF);
    dist[src] = 0;

    for(int pass =1 ; pass<= n-1; pass++){
        for(auto e: edges ){
            if(dist[e.u]!=INF&&dist[e.u]+e.w<dist[e.v]){
                dist[e.v] = dist[e.u]+e.w;
            }
        }
    }
    for(auto e: edges){
        if(dist[e.u]!=INF&&dist[e.u]+e.w<dist[e.v]){
            cout<<"Negative cycle detected\n";
            return;
        }
    }
    cout<<"Bellman-Ford from "<<src<<" :\n";
    for(int i=1;i<=n;i++){
        if(dist[i]==INF) cout<<i<<" : unreachable\n";
        else cout<<i<<" : "<<dist[i]<<"\n";
    }
}

void floydWarshall(int n , vector<vector<int>>&d){
    for(int k=1 ; k<=n;k++)
        for(int i=1 ; i<=n ; i++)
           for(int j=1 ; j<=n ;j++)
             if(d[i][k]!=INF&&d[k][j]!=INF)
                d[i][j] = min(d[i][j],d[i][k]+d[k][j]);
    for(int i=1; i<=n ;i++){
        if(d[i][i]<0){
            cout<<"Negative cycle detected\n";
            return;
        }
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            if(d[i][j]==INF)cout<<"INF ";
            else cout<<d[i][j]<<" ";
        }
        cout<<"\n";
    }
}
int main(){
    int n,m;
    cin>>n>>m;
    vector<Edge> edges(m);
    vector<vector<int>>d(n+1,vector<int>(n+1,INF));
    for(int i=1 ; i<=n ;i++) d[i][i]=0;
    for(int i=0;i<m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        edges.push_back({u,v,w});
        d[u][v] = w;
    }
    int src;
    cin>> src;
    bellmanFord(n,src,edges);
    floydWarshall(n,d);
    return 0;
}


#include <bits/stdc++.h>
using namespace std;

// ---------- Naive ----------
void naive(string t, string p) {
    int n = t.size(), m = p.size();
    for (int i = 0; i + m <= n; i++) {
        int j = 0;
        while (j < m && t[i + j] == p[j]) j++;
        if (j == m) cout << "Naive: found at " << i << "\n";
    }
}

// ---------- KMP ----------
void kmp(string t, string p) {
    int n = t.size(), m = p.size();

    vector<int> lps(m, 0);                 // Step 1: build LPS
    for (int i = 1, len = 0; i < m; ) {
        if (p[i] == p[len]) lps[i++] = ++len;
        else if (len) len = lps[len - 1];
        else lps[i++] = 0;
    }

    for (int i = 0, j = 0; i < n; ) {      // Step 2: search
        if (t[i] == p[j]) { i++; j++; }
        if (j == m) {
            cout << "KMP: found at " << i - j << "\n";
            j = lps[j - 1];
        }
        else if (i < n && t[i] != p[j]) {
            if (j) j = lps[j - 1];
            else i++;
        }
    }
}

int main() {
    string t, p;
    cin >> t >> p;
    naive(t, p);
    kmp(t, p);
}
