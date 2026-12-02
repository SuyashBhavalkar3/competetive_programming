#include <ios>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

bool Detect_Cycle(int numCourses, vector<vector<int>>& preRequisite){
    vector<vector<int>> adjacency(numCourses);
    queue<pair<int, int>> quePair;
    for(auto arrPair : preRequisite){
        adjacency[arrPair[1]].push_back(arrPair[0]);
    }
    vector<bool> visited(numCourses, false);
    for(int i=0;i<numCourses;i++){
        if(visited[i] == false){
            quePair.push({i, -1});
            while(!quePair.empty()){
                auto pairPopped = quePair.front();
                quePair.pop();
                int node = pairPopped.first;
                int parent = pairPopped.second;
                for(auto neighbour : adjacency[node]){
                    if(visited[neighbour] == false){
                        visited[neighbour] = true;
                        quePair.push({neighbour, node});
                    }
                    else if(neighbour!=parent){
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

int main(){
    int numCourses = 2;
    vector<vector<int>> preRequisite = {{1,0},
                                        {0,1}};
    bool cycle = Detect_Cycle(numCourses, preRequisite);
    cout<<"There is a cycle in undirected graph : "<<boolalpha<<cycle<<endl;
    return 0;
}