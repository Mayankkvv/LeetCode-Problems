class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);
        for(int i =0; i < n; i++){
            int v = lights[i];
            if(v > 0){
                int l = max(0, i - v);
                int r = min(n-1, i + v);
                diff[l]++;
                diff[r + 1]--;
            }
        }
        vector<bool> covered(n, false);
        int run = 0;
        for(int i = 0; i < n; i++){
            run += diff[i];
            covered[i] = run > 0;
        }
        int count = 0, i = 0;
        while(i < n){
            if(covered[i]){
                i++;
            }else{
                count++;
                i+= 3;
            }
        }
        return count;
    }
};