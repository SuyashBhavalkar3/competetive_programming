#include<iostream>
#include<vector>

using namespace std;

vector<vector<int>> Build_Adjacency_Martix(int V, vector<vector<int>>& edges){
    vector<vector<int>> adjacencyMatrix(V, vector<int>(V, INT_MAX));
    for(int i = 0 ; i < V ; i ++){
        adjacencyMatrix[i][i] = 0;
    }
    for(auto pairEdges : edges){
        int u = pairEdges[0];
        int v = pairEdges[1];
        int cost = pairEdges[2];
        adjacencyMatrix[u][v] = cost;
    }
    return adjacencyMatrix;
}

vector<vector<int>> Floyd_Warshell_Algorithm(int V, vector<vector<int>>& adjacencyMatrix){
    int n = adjacencyMatrix.size();
    int m = n;
    for(int via = 0 ; via < n ; via++){
        for(int i = 0 ; i < n ; i++){
            for(int j = 0 ; j < n ; j++){
                if(adjacencyMatrix[i][via]!=INT_MAX && adjacencyMatrix[via][j]!=INT_MAX){
                    adjacencyMatrix[i][j] = min(adjacencyMatrix[i][j], adjacencyMatrix[i][via] + adjacencyMatrix[via][j]);
                }
            }
        }
    }
    for(int i = 0 ; i < n ; i++){
        if(adjacencyMatrix[i][i]<0){
            return {{-1}};
        }
    }
    return adjacencyMatrix;
}

int main(){
    int V = 5;
    vector<vector<int>> edges = {{1, 3, 2}, {4, 3, -1}, {2, 4, 1}, {1, 2, 1}, {0, 1, 5}};
    vector<vector<int>> adjacencyMatrix = Build_Adjacency_Martix(V, edges);
    for(auto row : adjacencyMatrix){
        for(int num : row){
            if(num!=INT_MAX){
                cout<<num<<"    ";
            }
            else{
                cout<<1e9+7<<"    ";
            }
        }
        cout<<endl;
    }
    vector<vector<int>> matrix = Floyd_Warshell_Algorithm(V, adjacencyMatrix);
    return 0;
}