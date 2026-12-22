#include<iostream>
#include<vector>
#include<queue>
#include<climits>

using namespace std;

int Find_Min_Steps(vector<int>& nums, int start, int end){
    if(start==end){
        return 0;
    }
    int mod = 100000;
    queue<pair<int, int>> que;
    que.push({0, start});
    vector<int> distance(100000, INT_MAX);
    distance[start] = 0;
    while(!que.empty()){
        auto pairPopped = que.front();
        int steps = pairPopped.first;
        int multiplyNum = pairPopped.second;
        que.pop();
        for(int num : nums){
            int newNum = (multiplyNum * num) % mod;
            if(newNum == end){
                return steps+1;
            }
            if(steps+1 < distance[newNum]){
                distance[newNum] = steps+1;
                que.push({steps+1, newNum});
            }
        }
    }
    return -1;
};

int main()
{
    vector<int> arr = {3, 4, 65};
    int start = 7;
    int end = 66175;
    int minSteps = Find_Min_Steps(arr, start, end);
    cout<<"The minimum steps required to go from start to end are : "<<minSteps<<endl;
    return 0;
}