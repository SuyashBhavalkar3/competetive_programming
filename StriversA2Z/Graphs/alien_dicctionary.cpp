#include <algorithm>
#include <iostream>
#include <stack>
#include <string>
#include <vector>

using namespace std;

void dfs(int node, stack<int>& st, vector<bool>& visited, vector<vector<int>>& adjacencyList){
    visited[node] = true;
    for(int neighbour : adjacencyList[node]){
        if(!visited[neighbour]){
            dfs(neighbour, st, visited, adjacencyList);
        }
    }
    st.push(node);
}

string alien_dictionary(vector<string>& dict, int N, int K){
    vector<vector<int>> adjacencyList(K);
    for(int word = 0 ; word < N-1 ; word++){
        string word1 = dict[word];
        string word2 = dict[word+1];
        int len = min(word1.size(), word2.size());
        for(int idx = 0 ; idx < len ; idx++){
            if(word1[idx]!=word2[idx]){
                adjacencyList[word1[idx] - 'a'].push_back(word2[idx]-'a');
                break;
            }
        }
    }
    stack<int> st;
    vector<bool> visited(K);
    for(int node = 0 ; node < K ; node++){
        if(!visited[node]){
            dfs(node, st, visited, adjacencyList);
        }
    }
    string ansStr = "";
    while(!st.empty()){
        ansStr = ansStr + char(st.top() + 'a');
        st.pop();
    }
    return ansStr;
}

int main(){
    vector<string> dict = {"baa","abcd","abca","cab","cad"};
    int N = 5;
    int K = 4;
    string dictionary = alien_dictionary(dict, N, K);
    cout<<"The Sequence Of Alien Dictionary Is : "<<dictionary<<endl;
    return 0;
}