#include <ios>
#include <iostream>
#include <vector>

using namespace std;

bool dfs(int node, vector<vector<int>>& adjacency, int col, vector<int>& color){
    color[node] = col;
    for(auto neighbour : adjacency[node]){
        if(color[neighbour] == -1){
            if(dfs(neighbour, adjacency, !col, color) == false){
                return false;
            }
        }
        else if(color[neighbour] == col){
            return false;
        }
    }
    return true;
}

bool Is_Bipartite_Graph(vector<vector<int>>& graph){
    int n = graph.size();
    vector<int> color(n, -1);
    for(int node = 0 ; node < n ; n++){
        if(color[node] == -1){
            if(dfs(node, graph, 0, color) == false){
                return false;
            }
        }
    }
    return true;
}

int main(){
    vector<vector<int>> adjacencyList = {{1,3},{0,2},{1,3},{0,2}};
    bool isBipartiteGraph = Is_Bipartite_Graph(adjacencyList);
    cout<<"The Given Graph Is A Bipartite Graph : "<<boolalpha<<isBipartiteGraph<<endl;
    return 0;
}