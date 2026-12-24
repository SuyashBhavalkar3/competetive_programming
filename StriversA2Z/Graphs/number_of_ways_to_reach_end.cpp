#include<iostream>
#include<vector>
#include <queue>

using namespace std;

vector<vector<pair<int, int>>> build_adjacency(int n, vector<vector<int>>& roads){
    vector<vector<pair<int, int>>> ans(n);
    for(auto pairP : roads){
        ans[pairP[0]].push_back({pairP[1], pairP[2]});
        ans[pairP[1]].push_back({pairP[0], pairP[2]});
    }
    return ans;
}

int Number_ways_Reach_End(int n, vector<vector<pair<int, int>>>& adjacency){
    int mod = 1e9 + 7;
    vector<long long> distance(n ,LLONG_MAX);
    vector<int> ways(n, 0);
    priority_queue<pair<long long, int>,
                    vector<pair<long long, int>>,
                    greater<pair<long long, int>>> que;
    que.push({0, 0});
    distance[0] = 0;
    ways[0] = 1;
    while(!que.empty()){
        auto pairpoppedTop = que.top();
        que.pop();
        long long currDist = pairpoppedTop.first;
        int currNode = pairpoppedTop.second;
        if(currDist > distance[currNode]){
            continue;
        }
        for(auto it : adjacency[currNode]){
            int neighNode = it.first;
            int neighDist = it.second;
            long long newDist = currDist + neighDist;
            if(newDist < distance[neighNode]){
                distance[neighNode] = newDist;
                que.push({newDist, neighNode});
                ways[neighNode] = ways[currNode];
            }
            else if(newDist == distance[neighNode]){
                ways[neighNode] = (ways[currNode] + ways[neighNode]) % mod;
            }
        }
    }
    return ways[n-1] % mod;
}

int main(){
    int n = 7;
    vector<vector<int>> roads = {{0,6,7},{0,1,2},{1,2,3},{1,3,3},{6,3,3},{3,5,1},{6,5,1},{2,5,1},{0,4,5},{4,6,2}};
    vector<vector<pair<int, int>>> adjacency = build_adjacency(n, roads);
    int numWaysToReachEnd = Number_ways_Reach_End(n, adjacency);
    cout<<"The Number Of Ways To Reach End Are : "<<numWaysToReachEnd<<endl;
    return 0;
}