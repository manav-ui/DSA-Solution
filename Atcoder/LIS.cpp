#include<bits/stdc++.h>
using namespace std;
int lengthOfLIS(vector<int>& nums) {
        unordered_map<int, bool> map;
        vector<int> ans;
        for (int i = 0; i < nums.size(); i++) {
            int x = nums[i];
            auto it = lower_bound(ans.begin(), ans.end(), x);

            if (it == ans.end()) {
                ans.push_back(nums[i]);
            } else if (ans[it - ans.begin()] != nums[i]) {
                ans[it - ans.begin()] = nums[i];
            }
        }
        return ans.size();
    }
int main(){
    int n ;
    cin >> n;
    vector<int> nums(n);
    for(auto &it : nums){
        cin >> it;
    }
    int ans = lengthOfLIS(nums);
    cout << ans << endl;
}