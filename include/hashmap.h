#pragma once
#include "head.h"


class Ransom_Note_383
 {
public:
    bool canConstruct(string ransomNote, string magazine) {
        vector<int> mapping(26,0);
        for(int i = 0;i<magazine.size();i++)
        {
           mapping[magazine[i]-97] += 1;
        }

        for(int i = 0;i<ransomNote.size();i++)
        {
            if(mapping[ransomNote[i]-97]-- == 0)
                return false;
        }
        return true;
    }
};


class Isomorphic_Strings_205 {
public:
    bool isIsomorphic(string s, string t) {
        unordered_map<char,char> mapping;
        unordered_set<char> already_mapping;
        for(int i = 0;i<s.size();i++)
        {
            if(!mapping.count(s[i]))
            {
                if(!already_mapping.count(t[i]))
                {
                    mapping.insert({s[i],t[i]});
                    already_mapping.insert(t[i]);
                }
                else
                    return false;
            }
            else
                {
                    if(mapping[s[i]] != t[i])
                        return false; 
                }
        }
        return true;
    }
};




class Word_Pattern_290 {
public:
    bool wordPattern(string s, string t) {
        unordered_map<char,string> mapping;
        unordered_set<string> already_mapping;
        int front = 0;
        for(int i = 0;i<s.size();i++)
        {
            if(front == -1)
                return false;
            int last = t.find(' ',front);
            string temp;
            if(last == string::npos)
            {
                temp = t.substr(front);
                front = -1;
            }
            else
            {
                temp = t.substr(front, last-front);
                front = last+1;
            }
            if(!mapping.count(s[i]))
            {
                if(!already_mapping.count(temp))
                {
                    mapping.insert({s[i],temp});
                    already_mapping.insert(temp);
                }
                else
                    return false;
            }
            else
                {
                    if(mapping[s[i]] != temp)
                        return false; 
                }
        }
        if(front != -1)
        {
            cout << "final_front:" <<front << endl;
            return false;
        }
        return true;
    }
};


class Valid_Anagram_242 {
public:
    bool isAnagram(string s, string t) {
        int mapping[26] = {0};
        int s_size = s.size();
        int t_size = t.size();
        if(s_size != t_size)
            return false;
        for(int i = 0; i<t_size;i++)
        {
            mapping[t[i]-97]++;
        }

        for(int j = 0;j< s_size;j++)
        {
            if(mapping[s[j]-97]-- <= 0)
                return false;
        }
        return true;
    }
};


class Group_Anagrams_49 {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string,vector<string>>mapping;
        for(int i = 0;i<strs.size();i++)
        {
            string save_str = strs[i];
            sort(strs[i].begin(),strs[i].end());
            mapping[strs[i]].push_back(save_str);
        }
        vector<vector<string>> result;
        for(auto j = mapping.begin(); j != mapping.end();j++)
            result.push_back(j->second); 
        return result;
    }
};


class Two_Sum_1 {
public:
   vector<int> twoSum(vector<int>& nums, int target) {
        int nums_size = nums.size();
        unordered_map<int,int> mapping;
        for(int i = 0;i< nums_size; i++)
        {
           if(mapping.count(target-nums[i]))
                return {mapping[target-nums[i]],i};
            mapping.insert({nums[i],i});
        }
        return {};
    }
};

class Happy_Number_202 {
public:
    bool isHappy(int n) {
        unordered_set<int> mapping;
        while(n != 1)
        {
            int sum = 0;
            while(n != 0)
            {
                sum += (n%10)*(n%10);
                n /= 10;
            }
            if(mapping.count(sum))
                return false;
            mapping.insert(sum);
            n = sum;
        }
        return true;
    }
};



class Contains_Duplicate_II_219 {
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        unordered_map<int,int> mapping;
        int nums_size = nums.size();
        for(int i = 0;i<nums_size;i++)
        {
            if(mapping.count(nums[i]))
            {
                if(i - mapping[nums[i]] <= k)
                    return true; 
            }
            mapping[nums[i]] = i;
        } 
        return false;
    }
};



class Longest_Consecutive_Sequence_128 {
public:
    int longestConsecutive(vector<int>& nums) {  //I do not know why sort method is better than hash method
        sort(nums.begin(),nums.end());
        int nums_size = nums.size();
        if(nums.size()==0)
            return 0;
        int result = 1;
        int temp_result = 1;
        for(int i = 1;i<nums_size;i++)
        {
            if(nums[i] - 1 == nums[i-1])
            {
                temp_result++;
                result = max(temp_result,result);
            }
            else if(nums[i] == nums[i-1])
            {
                continue;
            }
            else
                temp_result = 1;
        }
        return result;
    }
    // int longestConsecutive(vector<int>& nums) {
    //    unordered_set<int> mapping(nums.begin(),nums.end());
    //    int smallest = INT_MAX;
    //    int longest = 0;
    //    for(auto i = mapping.begin();i != mapping.end();i++)
    //    {

    //         if(mapping.count((*i)-1) == 0)
    //         {
    //             int temp_long = 1;
    //             int consecutive_value = (*i) + 1;
    //             while(mapping.count(consecutive_value))
    //             {
    //                 temp_long++;
    //                 consecutive_value++;
    //             }
    //             if(temp_long > longest)
    //                 longest = temp_long;
    //         }
    //    }
    //    return longest;
    // }
};