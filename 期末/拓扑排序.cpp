#include<iostream>
#include<vector>
#include<queue>
using namespace std;
void topo(vector<vector<int>> &g){
    int n = g.size();
    vector<int> indeg(n + 1);
    for(int i = 0;i < n;i ++){
        for(int u : g[i]){
            indeg[u] ++;
        }
    }
    queue<int> q;
    for(int i = 0;i < n;i ++){
        if(indeg[i] == 0) q.push(i);
    }
    while(!q.empty()){
        int cur = q.front();
        for(int u : g[cur]){
            indeg[u]--;
            if(indeg[u] == 0) q.push(u);
        }
        cout << cur << " ";
        q.pop();
    }
}