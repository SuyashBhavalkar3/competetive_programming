#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

int Rotten_Oranges(vector<vector<int>>& grid){
    int n = grid.size();
    int m = grid[0].size();
    int fresh = 0;
    queue<pair<int, int>> que;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(grid[i][j] == 1){
                fresh++;
            }
            else if (grid[i][j] == 2) {
                que.push({i, j});
            }
        }
    }
    int timeTaken = 0;
    vector<int> delRow = {1, -1, 0, 0};
    vector<int> delCol = {0, 0, -1, 1};
    while(!que.empty() && fresh>0){
        int size = que.size();
        for(int i = 0; i<size ; i++){
            auto poppedPair = que.front();
            que.pop();
            int r = poppedPair.first;
            int c = poppedPair.second;
            for(int j = 0; j<4 ; j++){
                int nRow = r + delRow[j];
                int nCol = c + delCol[j];
                if(nRow>=0 && nRow<n && nCol>=0 && nCol<m && grid[nRow][nCol] != 2 && grid[nRow][nCol] == 1){
                    grid[nRow][nCol] = 2;
                    que.push({nRow, nCol});
                    cout<<"Pushed i, j as : ["<<nRow<<", "<<nCol<<"]"<<endl;
                    fresh--;
                }
            }
        }
        cout<<"Done The Round And Time Taken Increased by 1 Second."<<endl;
        timeTaken++;
    }
    if(fresh>0){
        return -1;
    }
    return timeTaken;
}

int main(){
    vector<vector<int>> grid = {{2,1,1},
                                {1,1,0},
                                {0,1,1}};
    int timeToROtAllOranges = Rotten_Oranges(grid);
    cout<<"The Total Time Needed To Rotten All The Oranges Are : " << timeToROtAllOranges<<endl;
    return 0;
}