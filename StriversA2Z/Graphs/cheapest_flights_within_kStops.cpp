#include <climits>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

vector<vector<pair<int, int>>> Build_Adjacency(int n, vector<vector<int>>& flights){
    vector<vector<pair<int, int>>> ans(n);
    for(auto nodeCost : flights){
        ans[nodeCost[0]].push_back({nodeCost[1], nodeCost[2]});
    }
    return ans;
}

int Find_Cheapest_Price(vector<vector<pair<int, int>>>& flights, int src, int dst, int k){
    int n = flights.size();
    vector<int> dist(n, INT_MAX);
    queue<pair<int, pair<int, int>>> que;
    que.push({0, {src, 0}});
    dist[src] = 0;
    while(!que.empty()){
        auto pairPopped = que.front();
        int stops = pairPopped.first;
        int node = pairPopped.second.first;
        int cost = pairPopped.second.second;
        que.pop();
        if(stops>k){
            continue;
        }
        for(auto it : flights[node]){
            int neighNode = it.first;
            int neighNodeCost = it.second;
            int newCost = cost + neighNodeCost;
            if(newCost < dist[neighNode]){
                dist[neighNode] = newCost;
                que.push({stops+1, {neighNode, newCost}});
            }
        }
    }
    if(dist[dst]==INT_MAX){
        return -1;
    }
    return dist[dst];
}

int main(){
    int n = 3;
    vector<vector<int>> flights = {{0,1,100},{1,2,100},{0,2,500}};
    int src = 0;
    int dst = 2;
    int k = 0;
    vector<vector<pair<int, int>>> adjacency = Build_Adjacency(n, flights);
    int cheapestFlight = Find_Cheapest_Price(adjacency, src, dst, k);
    cout<<"The Cheapest Flight Price Within K Stops Is : "<<cheapestFlight<<endl;
    return 0;
}