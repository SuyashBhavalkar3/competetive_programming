#include <iostream>
#include <ostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

string dummyFn(string path){
    path+='e';
    return path;
}

void dfs(vector<vector<int>>& grid, string& path,
         int r, int c, int n, int m) {

    grid[r][c] = -1;

    if(c-1 >= 0 && grid[r][c-1] == 1) {
        path.push_back('L');
        dfs(grid, path, r, c-1, n, m);
        path.push_back('l');
    } 

    if(c+1 < m && grid[r][c+1] == 1) {
        path.push_back('R');
        dfs(grid, path, r, c+1, n, m);
        path.push_back('r');
    }

    if(r-1 >= 0 && grid[r-1][c] == 1) {
        path.push_back('U');
        dfs(grid, path, r-1, c, n, m);
        path.push_back('u');
    }

    if(r+1 < n && grid[r+1][c] == 1) {
        path.push_back('D');
        dfs(grid, path, r+1, c, n, m);
        path.push_back('d');
    }
}

int Find_Distinct_Islands(vector<vector<int>>& grid){
    set<string> stStr;
    int n = grid.size();
    int m = grid[0].size();
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(grid[i][j] == 1 && grid[i][j]!=-1){
                string path = "";
                dfs(grid, path, i, j, n, m);
                stStr.insert(path);
            }
        }
    }
    for(auto str : stStr){
        cout<<str<<endl;
    }
    return stStr.size();
}

int main(){
    vector<vector<int>> grid = {{1, 1, 0, 0, 0},
                                {1, 1, 0, 0, 0}, 
                                {0, 0, 0, 1, 1},
                                {0, 0, 0, 1, 1}};
    int distinctIslands = Find_Distinct_Islands(grid);
    cout<<"The number of distinct islands are : "<<distinctIslands<<endl;
    return 0;
}