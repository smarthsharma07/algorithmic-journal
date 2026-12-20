class Solution {
public:
    int countSubarrays(vector<int>& nums) {
        unordered_set<int> seen;
        int ans = 0;
        for (int x: nums){
            if(seen.count(x)){
                ans++;
            }
            seen.insert(x);
        }
        return ans;
    }
};