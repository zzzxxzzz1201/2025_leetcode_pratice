#pragma once
#include "head.h"


class Climbing_Stairs_70 {
public:
    int climbStairs(int n) {
        if(n<=2)
            return n;
        vector<int> dp(n + 1,0);
        dp[1] = 1;
        dp[2] = 2; 
        for(int i = 3;i<dp.size();i++)
        {
            dp[i] += dp[i - 2];
            dp[i] += dp[i - 1];
        }
        return dp[n];
    }
};


class House_Robber_198 {
public:
    int rob(vector<int>& nums) {
        int nums_size = nums.size();
        if(nums_size == 0)
            return 0;
        if(nums_size == 1)
            return nums[0];
        if(nums_size == 2)
            return max(nums[0],nums[1]);
        
        int now_max = max(nums[0],nums[1]);
        if(nums_size >= 3)
            nums[2] += nums[0];
            now_max = max(now_max, nums[2]);
        for(int i = 3;i<nums_size;i++)
        {
            nums[i] += max(nums[i-2],nums[i-3]);
            now_max = max(now_max,nums[i]);
        }
        return now_max;
    }
};


class Word_Break_139 {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        unordered_set mapping(wordDict.begin(),wordDict.end());
        vector<bool> dp(s.size() + 1, false);
        dp[0] = true;
        for(int i = 0;i<=dp.size();i++)
        {
            if(dp[i] == true)
            {
                for(int j = 1;j<dp.size() -i;j++)
                {
                    int start = 0;
                    if(i == 0)
                        start = 0;
                    else
                        start = i+1; 
                    if(mapping.count(s.substr(i,j)) != 0)
                    {
                        dp[i + j] = true;
                    }
                }
            }
            if(dp[s.size()] == true)
                return true;
        }
        return false;
    }
};

class Coin_Change_322 {
public:
    int coinChange(vector<int>& coins, int n) {
    vector<int> dp(n+1,INT_MAX);
    sort(coins.begin(),coins.end());
    dp[0] = 0;//need to be 1;
    for(auto &a : coins)
    {
        if(a >= dp.size())
            break;
        dp[a] = 1;
    }
    for(int i = 1;i< n+1;i++)
    {
        for(auto &a :coins)
        {
            if(i - a < 0)
            {   
                break; 
            }
            else
            {
               if(dp[i - a] != INT_MAX) 
                    dp[i] = min(dp[i], 1 + dp[i - a]); 
            }
        }
    }
    return dp[n] == INT_MAX ? -1 : dp[n];

for(int i = 0; i < size; i++);
{
}

};


