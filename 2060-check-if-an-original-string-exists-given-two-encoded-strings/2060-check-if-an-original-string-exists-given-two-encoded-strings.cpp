class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n = s1.size(), m = s2.size();
        vector dp(n+1, vector<vector<int>>(m+1, vector<int>(5000, -1)));

        function<bool(int, int, int)> dfs = [&](int i, int j, int d) ->bool {
            if(i == n && j == m) return dp[i][j][d+2000] = (d == 0);
            if(dp[i][j][d+2000] != -1) return dp[i][j][d+2000];

            if(i < n && isdigit(s1[i])) {
                int num = 0;
                for(int k=i; k<min(n, i+3); k++) {
                    if(!isdigit(s1[k])) break;
                    num = num*10 + (s1[k] - '0');
                    if(dfs(k+1, j, d+num)) {
                        return dp[i][j][d+2000] = 1;
                    }
                }
            }
            if(j < m && isdigit(s2[j])) {
                int num = 0;
                for(int k=j; k<min(m, j+3); k++) {
                    if(!isdigit(s2[k])) break;
                    num = num*10 + (s2[k] - '0');
                    if(dfs(i, k+1, d-num)) {
                        return dp[i][j][d+2000] = 1;
                    }
                }
            }

            if(d > 0 && j < m && isalpha(s2[j])) {
                if(dfs(i, j+1, d-1)) return dp[i][j][d+2000] = 1;
            }
            if(d < 0 && i < n && isalpha(s1[i])) {
                if(dfs(i+1, j, d+1)) return dp[i][j][d+2000] = 1;
            }
            if(d == 0 && i < n && j < m && isalpha(s1[i]) && isalpha(s2[j])) {
                if(s1[i] == s2[j]) {
                    if(dfs(i+1, j+1, d)) return dp[i][j][d+2000] = 1;
                }
            }

            return dp[i][j][d+2000] = 0;
        };

        return dfs(0, 0, 0);
    }
};