class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {

        int n = nums.size();

        vector<long long> preSum(n);

        long long sum = 0;

        for (int i = 0; i < n; i++) {
            sum += nums[i];
            preSum[i] = sum;
        }

        long long minAvg = LLONG_MAX;
        int minAvgIdx = -1;

        for (int i = 0; i < n; i++) {

            long long leftSum = preSum[i];
            long long rightSum = sum - leftSum;

            long long leftAvg = leftSum / (i + 1);

            long long rightAvg = 0;
            if (i != n - 1) {
                rightAvg = rightSum / (n - i - 1);
            }

            long long avg = abs(leftAvg - rightAvg);

            if (avg < minAvg) {
                minAvg = avg;
                minAvgIdx = i;
            }
        }

        return minAvgIdx;
    }
};