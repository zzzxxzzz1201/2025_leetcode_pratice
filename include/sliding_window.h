#pragma once
#include "head.h"
//best sliding windows solution
//https://leetcode.com/problems/minimum-window-substring/solutions/26808/here-is-a-10-line-template-that-can-solve-most-substring-problems/?envType=study-plan-v2&envId=top-interview-150
class Shortest_Subarray_With_OR_at_Least_K_I_3095
{
public:
    int minimumSubarrayLength(vector<int> &nums, int k)
    {
        int n = nums.size(), minn = INT_MAX;
        int left = 0;
        int right = 0;
        int pre = 0;
        while (right < n)
        {
            int temp = 0;
            pre |= nums[right];
            if (pre >= k)
            {
                minn = min(right - left + 1, minn);
                left++;
                while (left <= right)
                {
                    pre = 0;
                    for (int i = left; i <= right; i++)
                    {
                        pre |= nums[i];
                    }
                    if (pre >= k)
                    {
                        minn = min(right - left + 1, minn);
                        left++;
                    }
                    else
                    {
                        break;
                    }
                }
            }
            right++;
        }
        if (minn == INT_MAX)
            return -1;
        return minn;
    }
};

class Minimum_Size_Subarray_Sum
{
public:
    int minSubArrayLen(int target, vector<int> &nums)
    {
        int minn = INT_MAX;
        int left = 0;
        int right = 0;
        int sum = 0;
        int nums_size = nums.size();
        while (right < nums_size)
        {
            sum += nums[right];
            if (sum >= target)
            {
                minn = min(right - left + 1, minn);
                while (left <= right)
                {
                    sum -= nums[left];
                    left++;
                    if (sum >= target)
                    {
                        minn = min(right - left + 1, minn);
                    }
                    else
                    {
                        break;
                    }
                }
            }
            right++;
        }
        if (minn == INT_MAX)
            return 0;
        return minn;
    }
};

class Longest_Substring_Without_Repeating_Characters_3
{
public:
    int lengthOfLongestSubstring(string s)
    {
        int n = s.length();
        int maxLength = 0;
        vector<int> charIndex(128, -1); // Thiw method is without push item into the hash map;
        int left = 0;

        for (int right = 0; right < n; right++)
        {
            if (charIndex[s[right]] >= left)
            {
                left = charIndex[s[right]] + 1;
            }
            charIndex[s[right]] = right;
            maxLength = max(maxLength, right - left + 1);
        }

        return maxLength;
    }
    // int lengthOfLongestSubstring(string s) {
    //     int result = 0;
    //     int max_result = 0;
    //     int first = 0;
    //     unordered_map<char,int> duplicate_num;

    //     for(int i = 0;i<s.size();i++)
    //     {
    //         if(duplicate_num.find(s[i]) == duplicate_num.end() || duplicate_num[s[i]] == -1)
    //         {
    //             duplicate_num[s[i]] = i;
    //             result++;
    //             max_result =  max(max_result,result);
    //         }
    //         else
    //         {
    //             result++;
    //             result = result-(duplicate_num[s[i]]-first)-1;
    //             for(int j = first; j < duplicate_num[s[i]]; j++)
    //             {
    //                 duplicate_num[s[j]] = -1;
    //             }
    //             first = duplicate_num[s[i]] + 1;
    //             duplicate_num[s[i]] = i;
    //         }
    //     }
    //     return max_result;
    // }
};

class Substring_with_Concatenation_of_All_Words_30
{
public:
    // vector<int> findSubstring(string s, vector<string> &words)
    //     {
    //         if (s.size() < words.size())
    //             return {};
    //         vector<int> result;
    //         unordered_map<string, int> mapping;
    //         unordered_map<string, int> test;
    //         string last = words[0];
    //         for (int i = 0; i < words.size(); i++)
    //         {
    //             mapping[words[i]]++;
    //             test.insert({words[i], 0});
    //         }

    //         for (int j = 0; j < s.size(); j++)
    //         {
    //             bool if_sub = true;
    //             for (int k = j; k < j + words[0].size() * words.size(); k += words[0].size()) //need to recaluculate each sliding window, so it is slower than the below method;
    //             {
    //                 string temp_str = s.substr(k, words[0].size());
    //                 //cout <<  "k: " << k << temp_str <<endl;
    //                 if (mapping.count(temp_str) != 0)
    //                 {
    //                     if (test[temp_str] < mapping[temp_str])
    //                         test[temp_str]++;
    //                     else
    //                     {
    //                         if_sub = false;
    //                         break;
    //                     }
    //                 }
    //                 else
    //                 {
    //                     if_sub = false;
    //                     break;
    //                 }
    //             }
    //             if(if_sub)
    //                 result.push_back(j);
    //             for(auto m = test.begin(); m != test.end(); m++)
    //             {
    //                 m->second = 0;
    //             }
    //         }
    //         return result;
    //     }
    std::unordered_map<std::string, unsigned int> map;
    vector<int> findSubstring(string s, vector<string> &words)
    {
        std::vector<int> result;

        // Length of each word in words.
        unsigned int length = words[0].size();

        // Initializing the reference map.
        map.clear();
        for (const std::string &word : words)
            map[word]++;

        // Iterate for each offset
        // As many times as the number of characters in each word.
        for (unsigned int offset = 0; offset < length; ++offset)
        {
            // Sliding window size.
            unsigned int size = 0;
            // Sliding window memory.
            std::unordered_map<std::string, unsigned int> seen;

            // Iterate over the string, with the step equals to length.
            for (unsigned int i = offset; i + length <= s.size(); i += length)
            { // need to be equal here
                // This is the word we're going to check.
                std::string sub = s.substr(i, length);

                // If the word is absent in the reference map,
                // we clear the sliding window and move on.
                auto itr = map.find(sub);
                if (itr == map.end())
                {
                    seen.clear();
                    size = 0;
                    continue;
                }

                // Increase the number of occurrences
                // of the word in seen map.
                ++seen[sub];
                ++size;

                // To make sure the sliding window is valid,
                // we need to check only the recent occurrence
                // against the reference,
                // because previous occurrences
                // were checked on previous iterations.
                while (seen[sub] > itr->second)
                { // most difficult part
                    // If the occurrences amount exceeds
                    // the reference amount,
                    // we shrink the window from the left until
                    // the window becomes valid again.

                    // A word at the beginning of the current sliding window.
                    std::string first = s.substr(i - (size - 1) * length, length); // Now, "i" is on the (size - 1) * length of postion not size * length

                    // Remove the occurrence from the window,
                    // shrinking it from the left.
                    --seen[first];
                    --size;
                }

                // If we used all words from the words array,
                // we have found the correct spot
                // and we need to calculate the beginning
                // index of the current sliding window.
                if (size == words.size())
                    result.push_back(i - (size - 1) * length); // Now, "i" is on the (size - 1) * length of postion not size * length
            }
        }

        return result;
    }
};

class Minimum_Window_Substring_76
{
public:
    string minWindow(string s, string t)
    {
        int string_size = s.size();
        int map_str_size = t.size();
        unordered_map<char, int> mapping;

        for (int i = 0; i < map_str_size; i++)
        {
            mapping[t[i]]++;
        }

        int sub_map = 0;
        int now_size = 0;
        int max_size = INT_MAX;
        string result;
        unordered_map<char, int> seen;
        for (int j = 0; j < string_size; j++)
        {
            now_size++;
            char target_char = s[j];
            if (mapping.count(target_char) != 0)
            {
                seen[target_char]++;
                if(seen[target_char] <= mapping[target_char])
                {
                    sub_map++;
                }
            }
            if (sub_map == map_str_size)
            {
                while (now_size > 0)
                {
                    now_size--;
                    //int last = j - now_size; // it might be right;
                    char front_char = s[j - now_size];
                    if (mapping.count(front_char))
                    {
                        seen[front_char]--;
                        if (seen[front_char] < mapping[front_char])
                        {
                            if (now_size < max_size)
                            {
                                result = s.substr(j - now_size, now_size+1);
                                max_size = now_size;
                            }
                            sub_map--;
                            break;
                        }
                    }
                }
            }
        }
        return result;
    }
};


class Sliding_Window_Maximum_239 {
public:
    // vector<int> maxSlidingWindow(vector<int>& nums, int k) { //This method will run out of time
    //     int nums_size = nums.size();
    //     int left_max = INT_MIN;
    //     int left = 0;
    //     for(int i = 0;i< k; i++)
    //     {
    //         if(left_max < nums[i])
    //         {
    //             left_max = nums[i];
    //             left = i;
    //         }
    //     }
    //     vector<int> result;
    //     result.push_back(left_max);
    //     for(int i = k;i<nums_size; i++)
    //     {
    //         if(nums[i] > left_max)
    //         {
    //             left_max = nums[i];
    //             left = i;
    //         }
    //         else
    //         {
    //             if(left == i-k)   //biggest value at the final
    //             {
    //                 left_max = INT_MIN;
    //                 for(int j = i-k+1; j<= i; j++)
    //                 {
    //                     //cout << "有近來" <<endl;
    //                     if(left_max < nums[j])
    //                     {
    //                         left_max = nums[j];
    //                         left = j;
    //                     }
    //                 }
    //             }
    //         }
    //         result.push_back(left_max);
    //     }
    //     return result;
    // }
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        vector<int> res;
        deque<int> deque;

        for (int idx = 0; idx < nums.size(); idx++) {
            int num = nums[idx];

            while (!deque.empty() && deque.back() < num) {
                deque.pop_back();
            }
            deque.push_back(num);

            if (idx >= k && nums[idx - k] == deque.front()) {
                deque.pop_front();
            }

            if (idx >= k - 1) {
                res.push_back(deque.front());
            }
        }

        return res;        
    }
};
