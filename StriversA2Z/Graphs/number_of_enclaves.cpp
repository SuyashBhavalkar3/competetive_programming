#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

int Find_Enclaves(vector<vector<int>>& grid){
    int n = grid.size();
    int m = grid[0].size();
    queue<pair<int, int>> que;
    vector<vector<bool>> visited(n, vector<bool>(m, false));
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if((i==0 || j== 0 ||i==n-1 ||j==m-1) && grid[i][j]==1){
                que.push({i, j});
                visited[i][j] = true;
            }
        }
    }
    vector<int> rowSam = {1, -1, 0, 0};
    vector<int> colSum = {0, 0, 1, -1};
    while(!que.empty()){
        auto& poppedPair = que.front();
        que.pop();
        int firstIdx = poppedPair.first;
        int secondIdx = poppedPair.second;
        for(int i =0 ; i<4; i++){
            int nRow = firstIdx + rowSam[i];
            int nCol = secondIdx + colSum[i];
            if(visited[nRow][nCol]==false && nRow>=0 && nCol>=0 && nRow<n && nCol<m && grid[nRow][nCol]==1){
                que.push({nRow, nCol});
                visited[nRow][nCol] = true;
            }
        }
    }
    int cnt = 0;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(grid[i][j]==1 && visited[i][j]==false){
                cnt++;
            }
        }
    }
    return cnt;
}

int main()
{
    vector<vector<int>> grid = {{0,0,0,0},
                                {0,1,1,0},
                                {0,1,1,0},
                                {0,0,0,0}};
    int numberOfEnclaves = Find_Enclaves(grid);
    cout<<"The Number Of Enclaves That Can Be Formed In Following Grids Are : "<< numberOfEnclaves<<endl;
    return 0;
}