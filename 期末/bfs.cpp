#include<iostream>
#include<queue>
#include<vector>
using namespace std;
vector<int>  vis;
int bfs(vector<vector<int>>& g,int cur,int tar){
    queue<pair<int,int>> q;
    pair<int,int> u = make_pair(cur,0);
    q.push(u);
    while(!q.empty()){
        for(int i = 0;i < g[cur].size();i ++){
            auto [u,dist] = q.front();
            q.pop();
            if(u == tar) return dist;
            for(int v :g[u]){
                if(!vis[v]){
                    vis[v] = 1;
                    q.push({v,dist + 1});
                }
            }
        }
    }
    return -1;
}

int dfs(vector<vector<int>>& g,int cur,int tar){
    if(cur == tar){
        vis[cur] = 1;
        return 0;
    }
    vis[cur] = 1;
    int mini = 10000000;
    for(int u : g[cur]){
        if(!vis[u]){
            vis[u] = 1;
            mini = min(mini,dfs(g,u,tar) + 1);
        }
    }
    vis[cur] = 0;
    return mini;
}