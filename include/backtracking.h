#pragma once
#include "head.h"

class Letter_Combinations_of_a_Phone_Number_17 {
public:
// void dfs(string digits,unordered_map<char,vector<char>>& mapping, int index ,string& temp,vector<string>& result) //backtracking method
// {
//     if(digits.size()<=index)
//     {
//         result.push_back(temp);
//         return;
//     }
//     vector<char> letter = mapping[digits[index]];
//     for(int i = 0;i<letter.size();i++)
//     {
//         temp.push_back(letter[i]);
//         dfs(digits, mapping, index+1, temp,result);
//         temp.pop_back();
//     }
    
// }

//     vector<string> letterCombinations(string digits) {
//         if(digits.empty())
//         return {};
//         unordered_map<char,vector<char>> mapping;
//         mapping['2'] = {'a','b','c'};
//         mapping['3'] = {'d','e','f'};
//         mapping['4'] = {'g','h','i'};
//         mapping['5'] = {'j','k','l'};
//         mapping['6'] = {'m','n','o'};
//         mapping['7'] = {'p','q','r','s'};
//         mapping['8'] = {'t','u','v'};
//         mapping['9'] = {'w','x','y','z'};
//         vector<string> result;
//         string temp;
//         dfs(digits, mapping, 0, temp, result);
//         return result;
//     }

public:
    const vector<string> pad = {
        "", "", "abc", "def", "ghi", "jkl",
        "mno", "pqrs", "tuv", "wxyz"
    };
    
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};
		vector<string> result;
        result.push_back("");
        
        for(auto digit: digits) {
            vector<string> tmp;
            for(auto candidate: pad[digit - '0']) {
                for(auto s: result) {
                    tmp.push_back(s + candidate);
                }
            }
            result.swap(tmp);
        }
        return result;
    }
};


class Combinations_77 {
public:
void dfs(int n, int front, int k, vector<int>& temp, vector<vector<int>>& result)
{
    if(k == 0)
    {
        result.push_back(temp);
        return;
    }
    for(int i = front;i<=n;i++)
    {
        temp.push_back(i);
        dfs(n,i+1, k-1,temp,result);
        temp.pop_back();
    }
    return;
}
    vector<vector<int>> combine(int n, int k) {
            if(k == 0 || n == 0)
            return {};
            vector<vector<int>> result;
            vector<int> temp;
            dfs(n, 1, k, temp, result);
            return result;
    }
// void dfs(int n, int k, vector<int>& temp, vector<vector<int>>& result)
// {
//     if(k == 0)
//     {
//         result.push_back(temp);
//         return;
//     }
//     for(int i = 1;i<=n;i++)
//     {
//         if(temp.empty() || temp.back() > i)
//         {
//             temp.push_back(i);
//             dfs(n, k-1,temp,result);
//             temp.pop_back();
//         }
//     }
//     return;
// }
//     vector<vector<int>> combine(int n, int k) {
//             if(k == 0 || n == 0)
//             return {};
//             vector<vector<int>> result;
//             vector<int> temp;
//             dfs(n, k, temp, result);
//             return result;
//     }
};


class Permutations_46 {
public:
void dfs(vector<int>& nums,int front,int rear,vector<vector<int>>& result)
{
    if(front >= rear)
    {
        result.push_back(nums);
        return;
    }
    for(int i = front;i < rear;i++)
    {
           swap(nums[front],nums[i]);
            dfs(nums, front + 1,rear, result);
           swap(nums[front],nums[i]); 
    }
    return;
}
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> result;
        dfs(nums, 0, nums.size(), result);
        return result;
    }
};


class Combination_Sum_39 {
public:
void dfs(vector<int>& candidates,vector<int>& temp, vector<vector<int>>& result, int target, int first)
{
    if(target == 0)
    {
        result.push_back(temp);
        return;
    }
    for(int i = first;i<candidates.size();i++)
    {
        int candi = candidates[i];
        if(target - candi >= 0)
        {
            temp.push_back(candi);
            dfs(candidates,temp,result,target-candi,i);
            temp.pop_back();
        }
    }
    return;
}
    vector<vector<int>> combinationSum(vector<int>& candidates, int target, int first = 0) {
        //sort(candidates.begin(),candidates.end());
        vector<vector<int>> result;
        vector<int> temp;
        dfs(candidates,temp,result,target,0);
        return result;
    }
};

class N_Queens_II_52 {   //calculate diagonals index is difficult
public:
    int dfs(vector<bool>& col, vector<bool>& diag_l, vector<bool>& diag_r, int row)
    {
        int count = 0;
        if(row ==col.size())
        {
            return 1;
        }
        int n = col.size();
        for(int i = 0; i < n;i++)
        {
            if(col[i] == false && diag_l[n-1+row-i] == false && diag_r[row+i]==false)
            {
                col[i] = true;
                diag_l[n-1+row-i] = true;
                diag_r[row+i] = true;
                count += dfs(col,diag_l,diag_r,row+1);
                col[i] = false;
                diag_l[n-1+row-i] = false;
                diag_r[row+i] = false;
            }
        }
        return count;
    }

    int totalNQueens(int n) 
    {
    vector<bool> col(n,false), diag_l(n*2-1,false),diag_r(n*2-1,false);
    int result = 0;
    result = dfs(col,diag_l,diag_r,0);
    return result;
    }
};


class Generate_Parentheses_22 {
public:
void dfs(int left, int right, string &temp, vector<string> &result, int const n)
{
    if(right > left || left > n || right > n)
        return ;
    if(left == n && right == n)
    {
        result.push_back(temp);
        return;
    }
    temp.push_back('(');
    dfs(left+1,right,temp,result,n);
    temp.pop_back();
    temp.push_back(')');
    dfs(left,right+1,temp,result,n);
    temp.pop_back();
    return;
}
    vector<string> generateParenthesis(int n) {
        vector<string> result;
        string temp;
        int left = 0,right = 0; 
        dfs(left,right,temp,result,n);
        return result;
    }
};


class Word_Search_79 {
public:
bool dfs(vector<vector<char>>& board,vector<vector<bool>>& mark,int i, int j, string word)
{
    if(word[0] != board[i][j])
        return false;
    if(word.size() == 1)
        return true;
    mark[i][j] = true;
    if(i>0 && mark[i-1][j] == false)
    {
        if(dfs(board,mark,i - 1,j, word.substr(1)))
            return true;
    }

    if(i<board.size()-1 && mark[i+ 1][j] == false)
    {
        if(dfs(board,mark,i+1 , j, word.substr(1)))
            return true;
    }
    if(j>0 && mark[i][j-1] == false)
    {
        if(dfs(board,mark,i , j-1, word.substr(1)))
            return true;
    }
    if(j<board[i].size()-1 && mark[i][j+1] == false)
    {
        if(dfs(board,mark,i , j+1, word.substr(1)))
            return true;
    }
    mark[i][j] = false;
    return false;
}
    bool exist(vector<vector<char>>& board, string word) {
        vector<vector<bool>> mark(board.size(),vector<bool>(board[0].size(), false));
        for(int i = 0;i<board.size();i++)
            for(int j = 0;j<board[i].size();j++)
            {
                if(dfs(board,mark,i,j, word))
                    return true;
            }
        return false;
    }
};