#include <iostream>
#include <queue>
#include <vector>

using namespace std;

vector<vector<int>> Find_adjacencyList_from_edgeList(vector<vector<int>> adges, int Vertices){
    vector<vector<int>> ans(Vertices);
    for(auto edge : adges){
        ans[edge[0]].push_back(edge[1]);
    }
    return ans;
}

vector<int> Topological_Sort(vector<vector<int>>& adjacencyList, int Vertices){
    vector<int> topoSort;
    vector<int> indegree(Vertices);
    queue<int> que;
    for(auto adjacency : adjacencyList){
        for(auto node : adjacency){
            indegree[node]++;
        }
    }
    for(int node = 0 ; node < Vertices ; node++){
        if(indegree[node] == 0){
            que.push(node);
        }
    }
    while(!que.empty()){
        int poppedNode = que.front();
        topoSort.push_back(poppedNode);
        que.pop();
        for(auto neighbour : adjacencyList[poppedNode]){
            indegree[neighbour]--;
            if(indegree[neighbour] == 0){
                que.push(neighbour);
            }
        }
    }
    
    return topoSort;
}

int main(){
    vector<vector<int>> edgeList = {{2,3},{3,1},{4,0},{4,1},{5,0},{5,2}};
    int Vertices = 6;
    vector<vector<int>> adjacencyList = Find_adjacencyList_from_edgeList(edgeList, Vertices);
    vector<int> sortedOrder = Topological_Sort(adjacencyList, Vertices);
    for(int num : sortedOrder){
        cout<<num<<" ";
    }
    return 0;
}