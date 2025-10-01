#pragma once
#include "head.h"

class Valid_Palindrome_125
{
public:
    bool isPalindrome(string s)
    {
        int left = 0, right = s.size() - 1;
        while (left < right)
        {
            while (left < s.size() && !isalnum(s.at(left)))
            {
                left++;
            }
            while (right > -1 && !isalnum(s.at(right)))
            {
                right--;
            }
            if (left < right && toupper(s.at(left)) != toupper(s.at(right)))
                return false;
            left++;
            right--;
        }
        return true;
    }
};

class Is_Subsequence_392
{
public:
    bool isSubsequence(string s, string t)
    {
        int first = 0;
        for (int i = 0; i < s.size(); i++)
        {
            first = t.find(s.at(i), first);
            if (first != string::npos)
            {
                first++;
            }
            else
                return false;
        }
        return true;
    }
};

class Two_Sum_II_Input_Array_Is_Sorted
{
public:
    vector<int> twoSum(vector<int> &numbers, int target)
    {
        int left = 0;
        int right = numbers.size() - 1;
        while (left < right)
        {
            int compare_val = numbers.at(left) + numbers.at(right);
            if (compare_val == target)
                return {left + 1, right + 1};
            else if (compare_val < target)
            {
                left++;
            }
            else
                right--;
        }
        return {0, 0};
    }
};

class three_Sum_15
{
public:
    vector<vector<int>> threeSum(vector<int> &nums)
    {
        sort(nums.begin(), nums.end());
        vector<vector<int>> result;
        for (int i = 0; i < nums.size() - 2; i++)
        {
            if (i != 0 && nums.at(i) == nums.at(i - 1)) // prevent duplicate result; EX: -1, -1 , 0 , 1 if first -1 is searched. We do not need to search from the second -1;
                continue;
            int pivot = nums.at(i);
            int left = i + 1;
            int right = nums.size() - 1;
            while (left < right)
            {
                int compare_val = nums.at(left) + nums.at(right) + pivot;
                if (compare_val == 0)
                {
                    result.push_back({pivot, nums.at(left), nums.at(right)});
                    left++;
                    while (nums.at(left) == nums.at(left - 1) && left < right)
                    {
                        left++;
                    }
                    right--;
                    while (nums.at(right) == nums.at(right + 1) && right > left)
                    {
                        right--;
                    }
                }
                else if (compare_val < 0)
                {
                    left++;
                }
                else
                    right--;
            }
        }
        return result;
    }
};