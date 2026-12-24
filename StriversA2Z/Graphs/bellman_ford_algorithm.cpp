#include<iostream>
#include<vector>

using namespace std;

vector<int> Bellman_Ford(int V, vector<vector<int>>& edges, int src){
    vector<int> dist(V, INT_MAX);
    dist[src] = 0;
    for(int i = 0; i < V-1 ; i++){
        for(auto it : edges){
            int u = it[0];
            int v = it[1];
            int cost = it[2];
            if(dist[u]!=INT_MAX && dist[u] + cost < dist[v]){
                dist[v] = dist[u] + cost;
            }
        }
    }
     for(auto it : edges){
            int u = it[0];
            int v = it[1];
            int cost = it[2];
            if(dist[u]!=INT_MAX && dist[u] + cost < dist[v]){
                return {-1};
            }
        }
    return dist;
}

int main(){
    int V = 5;
    vector<vector<int>> edges = {{1, 3, 2}, {4, 3, -1}, {2, 4, 1}, {1, 2, 1}, {0, 1, 5}};
    int src = 0;
    vector<int> distArr = Bellman_Ford(V, edges, src);
    for(int num : distArr){
        cout<<num<<" ";
    }
    return 0;
}