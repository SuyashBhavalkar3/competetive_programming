#include <iostream>
#include <stack>
#include <vector>

using namespace std;

vector<vector<int>> Find_Adjacency(vector<vector<int>>& edgeList, int V){
    vector<vector<int>> ans(V);
    for(auto pair : edgeList){
        ans[pair[1]].push_back(pair[0]);
    }
    return ans;
}

bool dfs(int node, stack<int>& st, vector<int>& visited, vector<vector<int>>& adjacencyList){
    visited[node] = 1;
    for(int neighbour : adjacencyList[node]){
        if(visited[neighbour] == 1){
            return true;
        }
        if(visited[neighbour] == 0){
            if(dfs(neighbour, st, visited, adjacencyList)){
                return true;
            }
        }
    }
    visited[node] = 2;
    st.push(node);
    return false;
    // cout<<"Pushed "<<node<<endl; 
}

vector<int> Find_Order_For_Course(vector<vector<int>>& adjacencyList, int V){
    vector<int> visited(V);
    stack<int> st;
    vector<int> topoOrder;
    for(int i = 0 ; i < V ; i++){
        if(visited[i] == 0){
            if(dfs(i, st, visited, adjacencyList)){
                return {};
            }
        }
    }
    while (!st.empty()) {
        topoOrder.push_back(st.top());
        // cout<<"Pushed In Vector : "<<st.top()<<endl;
        st.pop();
    }
    // for(int num : topoOrder){
    //     cout<< "topo : "<<num;
    // }
    return topoOrder;
}

int main(){
    int numCourses = 4;
    vector<vector<int>> preRequisite = {{1,0},{2,0},{3,1},{3,2}};
    vector<vector<int>> adjacencyList = Find_Adjacency(preRequisite, numCourses);
    vector<int> topoOrder = Find_Order_For_Course(adjacencyList, numCourses);
    for(int num : topoOrder){
        cout<<num<<" ";
    }
    return 0;
}