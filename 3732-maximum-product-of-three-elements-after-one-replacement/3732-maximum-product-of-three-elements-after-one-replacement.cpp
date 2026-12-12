class Solution {
public:
    typedef long long ll ;

    long long maxProduct(vector<int>& nums) {
        ll highest = INT_MIN ;
        ll secHighest = INT_MIN ;

        for(int i = 0 ; i < nums.size() ; i++){
            ll num = abs(nums[i]);

            if(num > highest){
                secHighest = highest ;
                highest = num;
            }
            else if(num > secHighest){
                secHighest = num ;
            }
        }

        return 1LL * 1e5 * highest * secHighest ;
    }
};