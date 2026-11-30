#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

void Capture_Surrounded_Regions(vector<vector<char>> &board) {
  queue<pair<int, int>> que;
  int n = board.size();
  int m = board[0].size();
  vector<vector<bool>> visited(n, vector<bool>(m, false));
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      if ((i == 0 || j == 0 || i == n - 1 || j == m - 1) &&
          board[i][j] == 'O') {
        que.push({i, j});
        visited[i][j] = true;
      }
    }
  }
  int size = que.size();
  vector<int> rowDir = {-1, 1, 0, 0};
  vector<int> colDir = {0, 0, -1, 1};
  while (!que.empty()) {
    auto pairPopped = que.front();
    que.pop();
    int r = pairPopped.first;
    int c = pairPopped.second;
    for (int i = 0; i < 4; i++) {
      int nRow = r + rowDir[i];
      int nCol = c + colDir[i];
      if (nRow >= 0 && nCol >= 0 && nRow < n && nCol < m &&
          visited[nRow][nCol] == false && board[nRow][nCol] == 'O') {
        visited[nRow][nCol] = true;
        que.push({nRow, nCol});
        cout << "Indexes Are : " << nRow << " and " << nCol
         << endl;
      }
    }
  }
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      if (visited[i][j] == false && board[i][j] == 'O') {
        board[i][j] = 'X';
      }
    }
  }
  return;
}

int main() {
  vector<vector<char>> board = {{'O','O','O'},{'O','O','O'},{'O','O','O'}};
  cout << "Region Before Capturing Surrounded Regions....." << endl;
  for (auto row : board) {
    for (auto chara : row) {
      cout << chara << " ";
    }
    cout << endl;
  }
  Capture_Surrounded_Regions(board);
  cout << "Region After Capturing Surrounded Regions....." << endl;
  for (auto row : board) {
    for (auto chara : row) {
      cout << chara << " ";
    }
    cout << endl;
  }
  return 0;
}