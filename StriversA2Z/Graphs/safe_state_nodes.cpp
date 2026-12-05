#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

vector<vector<int>> Reverse_Adjancency_List(vector<vector<int>>& adjacencyList){
    vector<vector<int>> ans(adjacencyList.size());
    int i = 0;
    for(auto adjacency : adjacencyList){
        for(auto node : adjacency){
            ans[node].push_back(i);
        }
        i++;
    }
    return ans;
}

vector<int> find_safe_state_nodes(vector<vector<int>>& reverseAdjacencyList){
    vector<int> safe_nodes;
    queue<int> que;
    int n = reverseAdjacencyList.size();
    vector<int> indegree(n, 0);
    for(auto adjacency : reverseAdjacencyList){
        for(auto node : adjacency){
            indegree[node]++;
        }
    }
    for(int node = 0 ; node < n ; node++){
        if(indegree[node] == 0){
            que.push(node);
        }
    }
    while(!que.empty()){
        int poppedNode = que.front();
        safe_nodes.push_back(poppedNode);
        que.pop();
        for(int neighbour : reverseAdjacencyList[poppedNode]){
            indegree[neighbour]--;
            if(indegree[neighbour] == 0){
                que.push(neighbour);
            }
        }
    }
    sort(safe_nodes.begin(), safe_nodes.end());
    return safe_nodes;
}

int main(){
    vector<vector<int>> adjacencyList = {{1,2},{2,3},{5},{0},{5},{},{}};
    vector<vector<int>> reverseAdjacencyList = Reverse_Adjancency_List(adjacencyList);
    vector<int> safeNodes = find_safe_state_nodes(reverseAdjacencyList);
    for(int node : safeNodes){
        cout<<node<<" ";
    }
    return 0;
}