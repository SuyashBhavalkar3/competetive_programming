#include <algorithm>
#include <climits>
#include <iostream>
#include <set>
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
    if(src == dst) return 0;
    set<pair<int, pair<int, int>>> setST;
    setST.insert({0, {0, src}});
    int minCost = INT_MAX;
    while(!setST.empty()){
        auto poppedPair = *setST.begin();
        setST.erase(poppedPair);
        int stops = poppedPair.first;
        if(stops > k){
            break;
        }
        int cost = poppedPair.second.first;
        int node = poppedPair.second.second;
        for(auto neighCostNode : flights[node]){
            int neighNode = neighCostNode.first;
            int costNeeded = neighCostNode.second;
            if(neighNode == dst){
                minCost = min(minCost, cost + costNeeded);
                continue;
            }
            setST.insert({stops+1, {cost + costNeeded, neighNode}});
        }
    }
    if(minCost!=INT_MAX){
        return minCost;
    }
    return -1;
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