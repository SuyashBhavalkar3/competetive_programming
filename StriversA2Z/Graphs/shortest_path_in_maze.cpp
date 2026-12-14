#include <climits>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

int Find_Min_PathLength(vector<vector<int>>& maze){
    if(maze[0][0]!=0){
        return -1;
    }
    int n = maze.size();
    int m = maze[0].size();
    queue<pair<int, pair<int, int>>> stepPairQue;
    stepPairQue.push({1, {0, 0}});
    vector<vector<int>> dist(n, vector<int>(m, INT_MAX));
    dist[0][0] = 1;
    vector<int> nRow = {0, 0, 1, -1, -1, 1, 1, -1};
    vector<int> nCol = {-1, 1, 0, 0, 1, -1, 1, -1};
    while(!stepPairQue.empty()){
        auto pairPopped = stepPairQue.front();
        stepPairQue.pop();
        int currDist = pairPopped.first;
        int pairCurrRow = pairPopped.second.first;
        int pairCurrCol = pairPopped.second.second;
        for(int i = 0 ; i < 8 ; i++){
            int newRow = pairCurrRow + nRow[i];
            int newCol = pairCurrCol + nCol[i];
            if(newRow>=0 && newRow < n && 
                newCol >=0 && newCol < m &&
                maze[newRow][newCol] == 0){
                if(1 + currDist < dist[newRow][newCol]){
                    dist[newRow][newCol] = 1 + currDist;
                    stepPairQue.push({1 + currDist, {newRow, newCol}});
                    if(newRow == n-1 && newCol == m-1){
                        return 1 + currDist;
                    }
                }
            }
        }
    }
    return -1;
}

int main(){
    vector<vector<int>> maze = {{0,0,0},{1,1,0},{1,1,0}};
    int MinPathLength = Find_Min_PathLength(maze);
    cout<<"The Minimum Path Length For Clear Path Is : "<< MinPathLength<<endl;
    return 0;
}