#pragma once
#include "head.h"

class Solution {
public:
    string addBinary(string a, string b) {
       int a_size = a.size() - 1;
       int b_size = b.size() - 1;
       string result(max(a_size,b_size)+1,' ');
       int carry = 0;
       int i = 0, j = 0;
       int a_v = 0;
       int b_v = 0;
       while(-1 < a_size || -1 < b_size)
       {
        if(-1 < a_size)
             a_v = a[a_size] - 48;
        else
             a_v = 0;

        if(-1 < b_size)
             b_v = b[b_size] - 48;
        else
             b_v = 0;

        int temp =  a_v + b_v + carry;
        if(temp >= 2)
             carry = 1;
        else
             carry = 0;
        result[max(a_size,b_size)] = (temp%2) + '0';
        a_size--;
        b_size--;
       }
       if(carry == 1)
            result.insert(result.begin(),'1');
        return result;

    }
};



class Reverse_Bits_190 {
public:

    uint32_t reverseBits(uint32_t n) {
        int result;
        for(int i=0; i<32; i++){
            result <<= 1;
            result += n&1;
            n >>= 1;
        }
        // if(n == 0)
        //     return 0;
        // uint32_t result = 0;
        // long i = 1;
        // int remain_time = 32;
        // while(n%2 == 0 && remain_time > 0)
        // {
        //     i = i * 2;
        //     n = n/2;
        //     remain_time--;
        // }
        // result = 1;
        // n = n/2;
        // remain_time--;
        // while(remain_time > 0)
        // {
        //    result = result * 2 + n%2;
        //    n = n/2; 
        //    remain_time--;
        //    print(result);
        // }
        // return result;
    }
};


class Number_of_1_Bits_191 {
public:
    int hammingWeight(int n) {
        int result = 0;
        while(n)
        {
            result += n&1;
            n >>= 1; 
        }
        return result;
    }
};


class Single_Number_136 {   //xor method
public:
unordered_set<int> keeping;
    int singleNumber(vector<int>& nums) { 
       int ans=0;
	   for(auto x:nums)
	   ans^=x;
	   return ans;
    }
    // int singleNumber(vector<int>& nums) {
    //     for(auto &a:nums)
    //     {
    //         if(keeping.count(a) == 0)
    //              keeping.insert(a);
    //         else
    //             keeping.erase(a);
    //     }
    //     return *keeping.begin();
    // }
};

class Single_Number_II_137 {
public:
    unordered_map<int,int> mapping;
    int singleNumber(vector<int>& nums) {
        for(auto &a:nums)
        {
            mapping[a]++;
        }
        for(auto i = mapping.begin();i!= mapping.end();i++)
        {
            if(i->second == 1)
                return i->first;
        }
        return -1;
        
    }
};


class Bitwise_AND_of_Numbers_Range_201 {           
public:
    int rangeBitwiseAnd(int left, int right) {
       while(right > left)
       {
            right &= (right - 1);
       }
       return right;
    }
};

