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
        adjacencyMatrix[v][u] = cost;
    }
    return adjacencyMatrix;
}

int Floyd_Warshell_Algorithm(int V, vector<vector<int>>& adjacencyMatrix, int threshold){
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
            return -1;
        }
    }
    int min = V;
    int ans = V;
    int i = 0;
    for(auto eachRow : adjacencyMatrix){
        int cnt = -1;
        for(int dis : eachRow){
            if(dis <= threshold){
                cnt++;
            }
        }
        cout<<"Cnt is : "<<cnt<<endl;
        if(cnt <= min){
            min = cnt;
            ans = i;
            cout<<"when min is : "<<min<<" , i is : "<<i<<endl;
            // cout<<"min is : "<<min<<endl;
        }
        i++;
    }
    return ans;
}

int main(){
    int V = 4;
    vector<vector<int>> edges = {{0,1,3}, {1,2,1}, {1,3,4}, {2,3,1}};
    vector<vector<int>> adjacencyMatrix = Build_Adjacency_Martix(V, edges);
    int adjacencyMatrix22 = Floyd_Warshell_Algorithm(V, adjacencyMatrix, 4);
    cout<<"The city with minimum neighbours with threshold distance is city : "<<adjacencyMatrix22<<endl;
    return 0;
}