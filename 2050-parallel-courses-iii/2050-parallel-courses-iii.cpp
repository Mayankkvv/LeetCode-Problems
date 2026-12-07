
class Solution {
public:
    int minimumTime(int n, vector<vector<int>>& relations, vector<int>& time) {
        vector<int> indegree(n+1,0), adj[n+1], finish(n+1,0);
        for(auto it : relations){
            adj[it[0]].push_back(it[1]);
            indegree[it[1]]++;
        }
        queue<int> q;
        for(int i = 1; i <= n; i++){
            finish[i] = time[i-1];
            if(indegree[i] == 0){
                q.push(i);
            }
        }
        int ans = 0;
        while(!q.empty()){
            int node = q.front();
            q.pop();
            ans = max(ans,finish[node]);
            for(auto it : adj[node]){
                finish[it] = max(finish[it], finish[node] + time[it-1]);
                indegree[it]--;
                if(indegree[it] == 0){
                    q.push(it);
                }
            }
        }
        return ans;
    }
};
