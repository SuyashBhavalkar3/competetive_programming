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
    set<pair<int, vector<int>>> setST;
    setST.insert({0, {1}});
    vector<int> path;
    vector<int> distArr(vertices+1, INT_MAX);
    distArr[1] = 0;
    int shortestDistance = INT_MAX;
    while(!setST.empty()){
        auto poppedPairSet = *setST.begin();
        vector<int> pathTillNow = poppedPairSet.second;
        int distanceTillPath = poppedPairSet.first;
        setST.erase(poppedPairSet);
        int node = pathTillNow.back();
        if(distanceTillPath > distArr[node]){
            continue;
        }
        if(node == vertices){
            if(distanceTillPath<shortestDistance){
                shortestDistance = distanceTillPath;
                path = pathTillNow;
                break;
            }
        }
        for(auto it : adjacencyList[node]){
            int neighbourNode = it.first;
            int distNeededToNode = it.second;
            if(distanceTillPath + distNeededToNode < distArr[neighbourNode]){
                distArr[neighbourNode] = distanceTillPath + distNeededToNode;
                pathTillNow.push_back(neighbourNode);
                setST.insert({distArr[neighbourNode], pathTillNow});
                pathTillNow.pop_back();
            }
        }
    }
    if(shortestDistance==INT_MAX){
        return {-1};
    }
    path.insert(path.begin(), shortestDistance);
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