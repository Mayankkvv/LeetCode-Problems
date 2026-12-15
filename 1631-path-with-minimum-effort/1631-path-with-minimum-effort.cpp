class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int n = heights.size();
        int m = heights[0].size();
        vector<vector<int>> dist(n, vector<int>(m,1e9));
        priority_queue<pair<int,pair<int,int>>, vector<pair<int,pair<int,int>>>, greater<pair<int,pair<int,int>>>> q;
        q.push({0,{0,0}});
        dist[0][0] = 0;
        int drow[4] = {-1,0,1,0};
        int dcol[4] = {0,1,0,-1};
        while(!q.empty()){
            auto it = q.top();
            q.pop();
            int dis = it.first;
            int row = it.second.first;
            int col = it.second.second;
            if(dis > dist[row][col]) continue;
            if(row == n-1 && col == m-1) return dis;
            for(int i = 0; i < 4; i++){
                int nrow = row + drow[i];
                int ncol = col + dcol[i];
                if(nrow >= 0 && nrow < n && ncol >= 0 && ncol < m){
                    int diff = abs(heights[nrow][ncol] - heights[row][col]);
                    int newEffort = max(dis, diff);
                    if(newEffort < dist[nrow][ncol]){
                        dist[nrow][ncol] = newEffort;
                        q.push({newEffort, {nrow,ncol}});
                    }
                }
            }
        }
        return 0;
    }
};