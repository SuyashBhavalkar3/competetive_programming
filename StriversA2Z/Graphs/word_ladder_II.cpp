#include <iostream>
#include <queue>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

vector<vector<string>> Find_Shortest_Path(string beginWord, string endWord, vector<string>& wordsList){
    unordered_set<string> wordSet(wordsList.begin(), wordsList.end());
    queue<vector<string>> allPathQue;
    vector<string> usedOnLevel;
    usedOnLevel.push_back(beginWord);
    allPathQue.push({beginWord});
    int level = 0;
    vector<vector<string>> distinctShortestPathTranformation;
    while(!allPathQue.empty()){
        vector<string> pathTillNow = allPathQue.front();
        allPathQue.pop();
        string wordToCheckForTranformation = pathTillNow.back();
        if(pathTillNow.size()>level){
            level++;
            for(auto it : usedOnLevel){
                wordSet.erase(it);
            }
            usedOnLevel.clear();
        }
        if(wordToCheckForTranformation == endWord){
            if(distinctShortestPathTranformation.size() == 0){
                distinctShortestPathTranformation.push_back(pathTillNow);
            }
            else{
                if(distinctShortestPathTranformation.back().size() == pathTillNow.size()){
                    distinctShortestPathTranformation.push_back(pathTillNow);
                }
            }
            continue;
        }
        string original = wordToCheckForTranformation;
        for(int i = 0 ; i < wordToCheckForTranformation.size() ; i++){
            for(char charToReplace = 'a' ; charToReplace <= 'z' ; charToReplace++){
                wordToCheckForTranformation[i] = charToReplace;
                if(wordSet.count(wordToCheckForTranformation)){
                    pathTillNow.push_back(wordToCheckForTranformation);
                    allPathQue.push(pathTillNow);
                    usedOnLevel.push_back(wordToCheckForTranformation);
                    pathTillNow.pop_back();
                }
            }
            wordToCheckForTranformation = original;
        }
    }
    return distinctShortestPathTranformation;
}

int main(){
    string beginWord = "hit";
    string endWord = "cog";
    vector<string> wordsList = {"hot", "dot", "dog", "lot", "log", "cog"};
    vector<vector<string>> Shortest_Paths = Find_Shortest_Path(beginWord, endWord, wordsList);
    for(auto path : Shortest_Paths){
        for(auto Transform : path){
            cout<<Transform<<" ";
        }
        cout<<endl;
    }
    return 0;
}