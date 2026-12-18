#include<iostream>
#include<vector>
#include<queue>
using namespace std;
vector<vector<pair<int,int>>> g;//weight, dot
int n = 114514;
int inf = 1e9;
int dijkstra(int in){
    int len = 0;
    vector<int> dist;
    dist.resize(n);
    for(int i = 0;i < n;i ++){
        dist[i] = inf;
    }
    dist[in] = 0;
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<>> q;
    q.push({0,in});
    while(!q.empty()){
        pair<int,int> cur = q.top();
        q.pop();
        if (cur.first > dist[cur.second]) continue;
        for(auto [w,v] : g[cur.second]){
            if(w +  dist[cur.second] < dist[v]){
                dist[v] = w + dist[cur.second];
                q.push({dist[v],v});
            }
            else{
                continue;
            }
        }
    }
}