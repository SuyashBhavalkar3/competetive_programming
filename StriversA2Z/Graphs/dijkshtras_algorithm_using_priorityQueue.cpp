#include <climits>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

vector<vector<pair<int, int>>> Build_Adjacency(vector<vector<int>>& edges, int V){
    vector<vector<pair<int, int>>> ans(V);
    for(auto pairEdge : edges){
        ans[pairEdge[0]].push_back({pairEdge[1], pairEdge[2]});
        ans[pairEdge[1]].push_back({pairEdge[0], pairEdge[2]});
    }
    return ans;
}

vector<int> Find_Shortest_Path_Dijkshtra_PQ(int V, vector<vector<pair<int, int>>>& adjacencyList, int source){
    vector<int> Dist(V, INT_MAX);
    priority_queue<pair<int, int>,
                    vector<pair<int, int>>,
                    greater<pair<int, int>>> priorityPQ;
    Dist[source] = 0;
    priorityPQ.push({0, source});
    while(!priorityPQ.empty()){
        int distance = priorityPQ.top().first;
        int node = priorityPQ.top().second;
        priorityPQ.pop();
        for(auto neighbourPair : adjacencyList[node]){
            int neighbourNode = neighbourPair.first;
            int dist = neighbourPair.second;
            if(distance + dist < Dist[neighbourNode]){
                Dist[neighbourNode] = distance + dist;
                priorityPQ.push({Dist[neighbourNode], neighbourNode});
            }
        }
    }
    return Dist;
}

int main(){
    int V = 3;
    int source = 2;
    vector<vector<int>> edges = {{0, 1, 1}, {0, 2, 6}, {1, 2, 3}};
    vector<vector<pair<int , int>>> adjacencyList = Build_Adjacency(edges, V);
    vector<int> dist = Find_Shortest_Path_Dijkshtra_PQ(V, adjacencyList, source);
    for(int num : dist){
        if(num!=INT_MAX){
            cout<<num<<" ";
        }
        else{
            cout<<-1<<" ";
        }
    }
    return 0;
}