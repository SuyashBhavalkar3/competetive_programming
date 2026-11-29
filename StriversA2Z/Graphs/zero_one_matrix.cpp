#include <iostream>
#include <ostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

vector<vector<int>> Zero_One_Matrix(vector<vector<int>>& grid){
    int n = grid.size();
    int m = grid[0].size();
    vector<vector<int>> output_matrix = grid;
    vector<vector<bool>> visited(n, vector<bool>(m, false));
    queue<pair<pair<int, int>, int>> que;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(grid[i][j]==0){
                que.push({{i, j}, 0});
                visited[i][j] = true;
                output_matrix[i][j] = 0;
            }
        }
    }
    vector<int> rowDir = {1, -1, 0, 0};
    vector<int> colDir = {0, 0, -1, 1};
    while(!que.empty()){
        int size = que.size();
        for(int i=0;i<size;i++){
            auto poppedPair = que.front();
            que.pop();
            int r = poppedPair.first.first;
            int c = poppedPair.first.second;
            int time = poppedPair.second;
            for(int j=0;j<4;j++){
                int nRow = r + rowDir[j];
                int nCol = c + colDir[j];
                if(nRow>=0 && nCol>=0 && nRow<n && nCol<m && visited[nRow][nCol]==false && grid[nRow][nCol]==1){
                    visited[nRow][nCol] = true;
                    output_matrix[nRow][nCol] = time+1;
                    que.push({{nRow, nCol}, time+1});
                }
            }
        }
    }
    return output_matrix;
}

int main(){
    vector<vector<int>> grid = {{0,0,0},
                                {0,1,0},
                                {1,1,1}};
    vector<vector<int>> outputMatrix = Zero_One_Matrix(grid);
    for(vector<int>& row : outputMatrix){
        cout<<"[";
        for(int num : row){
            cout<<num<<" ";
        }
        cout<<"]";
        cout<<endl;
    }
    return 0;
}