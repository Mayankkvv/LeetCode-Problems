class Solution {
private:
    int minRow, minCol, maxRow, maxCol;

    void solve(int row, int col,
               vector<vector<int>>& land,
               vector<vector<int>>& visited) {
        int n = land.size();
        int m = land[0].size();

        if (row < 0 || row >= n || col < 0 || col >= m ||
            land[row][col] == 0 || visited[row][col] == 1) {
            return;
        }

        visited[row][col] = 1;

        minRow = min(minRow, row);
        minCol = min(minCol, col);
        maxRow = max(maxRow, row);
        maxCol = max(maxCol, col);

        int delX[4] = {-1, 0, 1, 0};
        int delY[4] = {0, 1, 0, -1};

        for (int i = 0; i < 4; i++) {
            int newX = row + delX[i];
            int newY = col + delY[i];

            if (newX >= 0 && newX < n &&
                newY >= 0 && newY < m &&
                land[newX][newY] == 1 &&
                visited[newX][newY] == 0) {
                solve(newX, newY, land, visited);
            }
        }
    }

public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int n = land.size();
        int m = land[0].size();

        vector<vector<int>> visited(n, vector<int>(m, 0));
        vector<vector<int>> ans;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (land[i][j] == 1 && visited[i][j] == 0) {
                    minRow = maxRow = i;
                    minCol = maxCol = j;

                    solve(i, j, land, visited);

                    ans.push_back({
                        minRow, minCol, maxRow, maxCol
                    });
                }
            }
        }

        return ans;
    }
};