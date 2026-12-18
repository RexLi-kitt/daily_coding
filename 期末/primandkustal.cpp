#include<iostream>
#include<vector>

using namespace std;
vector<vector<pair<int,int>>> g;//(weight,dot)
vector<int> vis;
void prim(){
    int len = 0;
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<>> q;
    for(pair<int,int> u : g[0]){
        q.push(u);
    }
    vis[0] = 1;
    while(!q.empty()){
        auto[u,v] = q.top();
        q.pop();
        if(!vis[v]){
            vis[v] = 1;
            len += u;
            for(pair<int,int> k : g[v]){
                if(!vis[k.second]){
                    q.push(k);
                }
            }
        }
    }
} 
struct edge{
    int u,v,w;
};
vector<int> parent;
int findRoot(int x){
    return parent[x] == x ? x : parent[x] = findRoot(parent[x]);
}
void krustal(int n, vector<edge> &g){
    parent.resize(n);
    for(int i = 0;i < n;i ++){
        parent[i] = i;
    }
    sort(g.begin(),g.end(),[](const edge& a,edge& b){});
    int total = 0, cnt = 0;
    for(const auto& e: g){
        int ru = findRoot(e.u);
        int rv = findRoot(e.v);
        if(ru != rv){
            parent[ru] = rv;
            total += e.w;
            if(++cnt == n - 1) break;
        }
    }
    
}   