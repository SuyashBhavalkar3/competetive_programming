#include <algorithm>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <set>
#include <utility>
#include <vector>

using namespace std;

int Minium_Path_Effort(vector<vector<int>>& heights){
    int n = heights.size();
    int m = heights[0].size();
    set<pair<int, pair<int, int>>> setST;
    setST.insert({0, {0, 0}});
    vector<vector<int>> minEfforts(n, vector<int>(m, INT_MAX));
    minEfforts[0][0] = 0;
    vector<int> nRow = {1, -1, 0, 0};
    vector<int> nCol = {0, 0, -1, 1};
    while(!setST.empty()){
        auto poppedPair = *setST.begin();
        int effort = poppedPair.first;
        int row = poppedPair.second.first;
        int col = poppedPair.second.second;
        setST.erase(poppedPair);
        if(effort>minEfforts[row][col]){
            continue;
        }
        if(row == n-1 && col == m-1){
            return minEfforts[row][col];
        }
        for(int i= 0 ; i < 4 ; i++){
            int newRow = row + nRow[i];
            int newCol = col + nCol[i];
            if(newRow >=0 && newRow < n && newCol >=0 && newCol < m){
                int newEffort = max(abs(heights[newRow][newCol] - heights[row][col]), effort);
                if(newEffort < minEfforts[newRow][newCol]){
                    minEfforts[newRow][newCol] = newEffort;
                    cout<<"minEfforts[newRow][newCol] is : "<<minEfforts[newRow][newCol]<<endl;
                    setST.insert({newEffort, {newRow, newCol}});
                }
            }
        }
    }
    return -1;
}

int main(){
    vector<vector<int>> heights = {{3}};
    int minEfforts = Minium_Path_Effort(heights);
    cout<<"The Minimum Effort Path Requires Minimum Of : "<<minEfforts<<" Units Efforts.";
    return 0;
}