#pragma once
#include "head.h"

class Maximum_Subarray_53 {
public:
    int maxSubArray(vector<int>& nums) {
        int cur_max = 0;
        int max_value = *max_element(nums.begin(),nums.end()); //a little bit tricky here.
        int right = 0;
        while(right < nums.size())
        {
            if(cur_max + nums[right] >= 0)
            {
                cur_max = cur_max + nums[right];
                max_value = max(max_value,cur_max);
            }
            else
                cur_max = 0;
            right++;    
        }
        return max_value;
    }
    // DP method;
    int maxSubArray(vector<int>& nums) {    
        int n = nums.size();
        int* dp = new int[n];//dp[i] means the maximum subarray ending with A[i];
        dp[0] = nums[0];
        int max_num = dp[0];
        
        for(int i = 1; i < n; i++){
            dp[i] = nums[i] + (dp[i - 1] > 0 ? dp[i - 1] : 0);
           max_num = max(max_num, dp[i]);
        }
        
        return max_num;
    }
};

//https://leetcode.com/problems/maximum-sum-circular-subarray/solutions/178422/one-pass/?envType=study-plan-v2&envId=top-interview-150
class Maximum_Sum_Circular_Subarray_918 {   //difficult problem
public:
    int maxSubarraySumCircular(vector<int>& A) {
        int total = 0, maxSum = A[0], curMax = 0, minSum = A[0], curMin = 0;
        for (int& a : A) {
            curMax = max(curMax + a, a);   //if cur > cur+prefix than we can discard prefix value.
            maxSum = max(maxSum, curMax);
            curMin = min(curMin + a, a);
            minSum = min(minSum, curMin);
            total += a;
        }
        return maxSum > 0 ? max(maxSum, total - minSum) : maxSum;
    }
    // int maxSubarraySumCircular(vector<int>& nums) {
    //     int max_value = INT_MIN;
    //     int min_value = INT_MAX;
    //     int cur_max = 0;
    //     int cur_min = 0;
    //     int total_value = 0;
    //     bool all_negative = true;
    //     for(auto &a: nums)
    //     {
    //         if(a>=0)
    //             all_negative = false;
    //         if(a > max_value)
    //             max_value = a;
    //         if(a < min_value)
    //             min_value = a;
    //     }
    //     if(all_negative)
    //         return max_value;
    //     for(int i = 0;i<nums.size();i++)
    //     {
    //         total_value += nums[i];
    //         if(cur_max+nums[i] >= 0)
    //         {
    //             cur_max = cur_max+nums[i];
    //             max_value = max(cur_max,max_value);
    //         }
    //         else
    //             cur_max = 0;
            
    //         if(cur_min+nums[i] <= 0)
    //         {
    //             cur_min = cur_min+nums[i];
    //             min_value = min(cur_min,min_value);
    //         }
    //         else
    //             cur_min = 0;
    //     }
    //     if(total_value - min_value > max_value)
    //         return total_value - min_value;
    //     return max_value;
    // }
};