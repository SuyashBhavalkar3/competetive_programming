#include <algorithm>
#include <climits>
#include <iostream>
#include <set>
#include <utility>
#include <vector>

using namespace std;

vector<vector<pair<int, int>>> Build_Adjacency(vector<vector<int>>& edgesWithWeights, int vertices){
    vector<vector<pair<int, int>>> ans(vertices+1);
    for(auto pairWeigt : edgesWithWeights){
        ans[pairWeigt[0]].push_back({pairWeigt[1], pairWeigt[2]});        
        ans[pairWeigt[1]].push_back({pairWeigt[0], pairWeigt[2]});
    }
    return ans;
}

vector<int> find_shortest_path(vector<vector<pair<int, int>>>& adjacencyList, int vertices){
    vector<int> parent(vertices+1);
    for(int node=1 ; node <=vertices ; node++){
        parent[node] = node;
    }
    vector<int> distArr(vertices+1, INT_MAX);
    distArr[1] = 0;
    set<pair<int, int>> setSt;
    setSt.insert({0, 1});
    while(!setSt.empty()){
        auto pairPopped = *setSt.begin();
        auto distTillNow = pairPopped.first;
        auto TillNode = pairPopped.second;
        setSt.erase(pairPopped);
        if(distTillNow > distArr[TillNode]){
            continue;
        }
        for(auto it : adjacencyList[TillNode]){
            int neighbourNode = it.first;
            int distNeeded = it.second;
            if(distTillNow + distNeeded < distArr[neighbourNode]){
                distArr[neighbourNode] = distTillNow + distNeeded;
                setSt.insert({distArr[neighbourNode], neighbourNode});
                parent[neighbourNode] = TillNode;
            }
        }
    }
    if(distArr[vertices] == INT_MAX){
        return {-1};
    }
    vector<int> path;
    int node = vertices;
    while(parent[node]!=node){
        path.push_back(node);
        node = parent[node];
    }
    path.push_back(1);
    reverse(path.begin(), path.end());
    path.insert(path.begin(), distArr[vertices]);
    return path;
}

int main(){
    int vertices = 5;
    int edges = 6;
    vector<vector<int>> edgesWithWeights = {{1,2,2}, {2,5,5}, {2,3,4}, {1,4,1},{4,3,3},{3,5,1}};
    vector<vector<pair<int, int>>> adjacencyList = Build_Adjacency(edgesWithWeights, vertices);
    vector<int> shortestPath = find_shortest_path(adjacencyList, vertices);
    for(int num : shortestPath){
        cout<<num<<" ";
    }
    return 0;
}