#include <climits>
#include <iostream>
#include <stack>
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

void dfs(int node, vector<vector<pair<int, int>>>& adjacencyList, stack<int>& st, vector<bool>& visited){
    visited[node] = true;
    for(auto neighbourPair : adjacencyList[node]){
        int newNode = neighbourPair.first;
        int distToAdd = neighbourPair.second;
        if(!visited[newNode]){
            dfs(newNode, adjacencyList, st, visited);
        }
    }
    st.push(node);
}

vector<int> Find_Shortest_Path_DAG(vector<vector<pair<int, int>>>& adjacencyList, int N){
    stack<int> st;
    vector<bool> visited(N, false);
    for(int i = 0 ; i < N ; i++){
        if(!visited[i]){
            dfs(i, adjacencyList, st, visited);
        }
    }
    vector<int> dist(N, INT_MAX);
    dist[0] = 0;
    while(!st.empty()){
        int nodePopped = st.top();
        st.pop();
        for(auto neighbourPair : adjacencyList[nodePopped]){
            int newNode = neighbourPair.first;
            int weight = neighbourPair.second;
            if(dist[nodePopped] + weight < dist[newNode]){
                dist[newNode] = dist[nodePopped] + weight;
            }
        }
    }
    vector<int> ans(N);
    for(int i = 0 ; i < N ; i++){
        if(dist[i]!=INT_MAX){
            ans[i] = dist[i];
        }
        else{
            ans[i] = -1;
        }
    }
    return ans;
}

int main(){
    int N = 6;
    int M = 7;
    vector<vector<int>> edges = {
                                    {0, 1, 4},
                                    {0, 2, 2},
                                    {1, 3, 3},
                                    {2, 3, 1},
                                    {3, 4, 5}
                                };
    vector<vector<pair<int, int>>> adjacencyList = Build_Graph_Adjacency(N, edges);
    vector<int> shortestPath = Find_Shortest_Path_DAG(adjacencyList, N);
    cout<<"The Shortest Path To Each Vertex From Source Vertex Is : "<<endl;
    for(int num : shortestPath){
        cout<<num<<" ";
    }
    return 0;
}