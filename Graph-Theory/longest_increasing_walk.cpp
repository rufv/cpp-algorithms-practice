#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

int n;
vector<vector<int>> matrix;
vector<vector<int>> dp;

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

bool isValid(int x, int y) {
    return x >= 0 && x < n && y >= 0 && y < n;
}

int dfs(int x, int y) {
    if (dp[x][y] != -1)
        return dp[x][y];

    int maxLen = 1; 

    for (int dir = 0; dir < 4; dir++) {
        int nx = x + dx[dir];
        int ny = y + dy[dir];

        if (isValid(nx, ny) && matrix[nx][ny] > matrix[x][y]) {
            maxLen = max(maxLen, 1 + dfs(nx, ny));
        }
    }

    dp[x][y] = maxLen;
    return maxLen;
}

int main() {
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    fin >> n;

    matrix.resize(n, vector<int>(n));
    dp.resize(n, vector<int>(n, -1)); 

    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            fin >> matrix[i][j];

    int result = 0;

    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            result = max(result, dfs(i, j));

    fout << result << endl;

    return 0;
}
