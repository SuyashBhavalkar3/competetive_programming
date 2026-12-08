#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

vector<vector<pair<int, int>>> Build_Graph_Adjacency(int N, vector<vector<int>>& edges){
    vector<vector<pair<int, int>>> ans(N);
    for(auto adjacency : edges){
        ans[adjacency[0]].push_back({adjacency[1], adjacency[2]});
    }
    return ans;
}

void dfs(int node, int dist, vector<vector<pair<int, int>>>& adjacencyList, unordered_map<int, int>& mpp){
    mpp[node] = dist;
    // cout<<node<<" la map made takla with distance : "<<dist<<endl;
    for(auto neighbourPair : adjacencyList[node]){
        int newNode = neighbourPair.first;
        int distToAdd = neighbourPair.second;
        if(mpp.find(newNode)!=mpp.end()){
            // cout<<newNode<<" adhich map made present node hoti.. titha aloy from node : "<<node<<", and "<<node<<" ,paryantch distance is : "<<mpp[node]<<endl;
            // cout<<"Here Dist is : "<<dist<<endl;
            // cout<<"Here DistTOAdd is : "<<distToAdd<<endl;
            // cout<<"New "<<newNode<<" distance is : "<<dist+distToAdd<<endl;
            // cout<<"Distnace Before : "<<mpp[newNode]<<endl;
            mpp[newNode] = min(mpp[newNode], dist+distToAdd);
            // cout<<"Distnace Ater : "<<mpp[newNode]<<endl;
        }
        else{
            dfs(newNode, dist+distToAdd, adjacencyList, mpp);
        }
    }
}

vector<int> Find_Shortest_Path_DAG(vector<vector<pair<int, int>>>& adjacencyList, int N){
    vector<int> ans; 
    unordered_map<int, int> mpp;
    dfs(0, 0, adjacencyList, mpp);
    for(int i = 0; i < N ; i++){
        if(mpp.find(i)!=mpp.end()){
            ans.push_back(mpp[i]);
        }
        else{
            ans.push_back(-1);
        }
    }
    return ans;
}

int main(){
    int N = 6;
    int M = 7;
    vector<vector<int>> edges = {{0,1,2},{0,4,1},{4,5,4},{4,2,2},{1,2,3},{2,3,6},{5,3,1}};
    vector<vector<pair<int, int>>> adjacencyList = Build_Graph_Adjacency(N, edges);
    vector<int> shortestPath = Find_Shortest_Path_DAG(adjacencyList, N);
    cout<<"The Shortest Path To Each Vertex From Source Vertex Is : "<<endl;
    for(int num : shortestPath){
        cout<<num<<", ";
    }
    return 0;
}