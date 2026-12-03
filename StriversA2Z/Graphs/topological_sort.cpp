#include <iostream>
#include <stack>
#include <vector>

using namespace std;

vector<vector<int>> Find_adjacencyList_from_edgeList(vector<vector<int>>& edges, int Vertices){
    vector<vector<int>> lelebhai(Vertices);
    for(auto pairEdge : edges){
        lelebhai[pairEdge[0]].push_back(pairEdge[1]);
    }
    return lelebhai;
}

void dfs(int node, vector<bool>& visited, vector<vector<int>>& adjacency, stack<int>& st){
    visited[node] = true;
    for(auto neighbour : adjacency[node]){
        if(visited[neighbour] == false){
            dfs(neighbour, visited, adjacency, st);
        }
    }
    st.push(node);
}

vector<int> Topological_Sort(vector<vector<int>>& adjacency, int Vertices){
    vector<int> ans;
    stack<int> st;
    vector<bool> visited(Vertices, false);
    for(int node = 0;node < Vertices ;node++){
        if(visited[node] == false){
            dfs(node, visited, adjacency, st);
        }
    }
    while(!st.empty()){
        ans.push_back(st.top());
        st.pop();
    }
    return ans;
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