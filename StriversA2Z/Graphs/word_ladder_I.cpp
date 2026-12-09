#include <iostream>
#include <queue>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

int Find_Total_Steps(string beginWord, string endWord, vector<string>& wordsList){
    unordered_set<string> wordSet(wordsList.begin(), wordsList.end());
    queue<pair<string, int>> quePair;
    quePair.push({beginWord, 1});
    wordSet.erase(beginWord);
    while(!quePair.empty()){
        string poppedWord = quePair.front().first;
        int NoOfSteps = quePair.front().second;
        quePair.pop();
        if(poppedWord == endWord){
            return NoOfSteps;
        }
        string original = poppedWord;
        for(int i = 0 ; i < poppedWord.size(); i++){
            for(char charAbc = 'a' ; charAbc <= 'z' ; charAbc++){
                poppedWord[i] = charAbc;
                if(wordSet.count(poppedWord)){
                    // cout<<"Popped Word Is : "<<poppedWord<<endl;
                    quePair.push({poppedWord, NoOfSteps + 1});
                    wordSet.erase(poppedWord);
                    // cout<<"Pushed : "<<poppedWord<<endl;
                }
            }
            // cout<<"Done For : "<<original[i]<<endl;  
            poppedWord = original;
        }
    }
    return 0;
}

int main(){
    string beginWord = "hit";
    string endWord = "cog";
    vector<string> wordsList = {"hot","dot","dog","lot","log","cog"};
    int steps = Find_Total_Steps(beginWord, endWord, wordsList);
    cout<<"The Total Number Of Transformation Needed To Transform "<<endWord<<" From "<<beginWord<<" Is : "<<steps<<endl;
    return 0;
}
