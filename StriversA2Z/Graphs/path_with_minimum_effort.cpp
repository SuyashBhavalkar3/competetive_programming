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
    cout<<"n and m are : "<<n <<" , "<<m<<endl;
    if(n==1 && m==1){
        return 0;
    }
    if(n==1){
        int maxV = -1;
        for(int num = 1 ; num < heights[0].size(); num++){
            maxV = max(maxV, abs(heights[0][num] - heights[0][num-1]));
            cout<<"MaxV is : "<<maxV<<endl;
        }
        return maxV;
    }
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
                if(abs(heights[newRow][newCol] - heights[row][col])<minEfforts[newRow][newCol]){
                    minEfforts[newRow][newCol] = abs(heights[newRow][newCol] - heights[row][col]);
                    cout<<"minEfforts[newRow][newCol] is : "<<minEfforts[newRow][newCol]<<endl;
                    setST.insert({abs(heights[newRow][newCol] - heights[row][col]), {newRow, newCol}});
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