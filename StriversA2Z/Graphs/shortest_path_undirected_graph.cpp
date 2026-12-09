#include <climits>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

vector<vector<int>> Build_Adjacency(int N, vector<vector<int>>& edges){
    vector<vector<int>> ans(N);
    for(auto edgePair : edges){
        ans[edgePair[0]].push_back(edgePair[1]);
        ans[edgePair[1]].push_back(edgePair[0]);
    }
    return ans;
}

vector<int> Shortest_Distance(vector<vector<int>>& adjacencyList, int N){
    queue<int> que;
    vector<int> dist(N, INT_MAX);
    dist[0] = 0;
    que.push(0);
    while(!que.empty()){
        int poppedNode = que.front();
        que.pop();
        for(auto neighbour : adjacencyList[poppedNode]){
            if( dist[poppedNode] + 1 < dist[neighbour]){
                dist[neighbour] = dist[poppedNode] + 1;
                que.push(neighbour);
            }
        }
    }
    return dist;
}

int main(){
    int N = 9;
    int edgeCnt = 10;
    vector<vector<int>> edges = {{0,1},{0,3},{3,4},{4,5},{5, 6},{1,2},{2,6},{6,7},{7,8},{6,8}};
    vector<vector<int>> adjacencyList = Build_Adjacency(N, edges);
    vector<int> distance = Shortest_Distance(adjacencyList, N);
    cout<<"The Shortest Path To Each Vertex From Source Vertex Is As Follows : "<<endl;
    for(int num : distance){
        if(num!=INT_MAX){
            cout<<num<<" ";
        }
        else{
            cout<<-1<<" ";
        }
    }
    return 0;
}