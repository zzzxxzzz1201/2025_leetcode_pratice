#pragma once
#include "head.h"

class Palindrome_Number_9 {
public:
    bool isPalindrome(int x) {
        if(x<0)
            return false;
        stack<int> test;
        int copy_x = x;
        int digit = 0;
        while(copy_x != 0)
        {
            test.push(copy_x % 10);
            copy_x /= 10;
            digit++;
        } 
        for(int i = 0; i< digit/2; i++)
        {
            if(test.top() != x%10)
                return false;
            x /= 10;
            test.pop();
        }
        return true;
    }
};


class Plus_One_66 {
public:
    vector<int> plusOne(vector<int>& digits) {

        int carry = 1;
        for(int i = digits.size() -1;i >=0;i--)
        {
            if(digits[i] + carry > 9)
                digits[i] = 0;
            else
            {
                digits[i]++;
                return digits;
            }
        }
    digits.insert(digits.begin(),1);
    return digits;
    }
};


class Factorial_Trailing_Zeroes_172 {
public:
    int trailingZeroes(int n) {
        int five = 5;
        int result = 0;
        while(n >= five)
        {
            result += n/five;
            five *= 5;
        }
        return result;
    }
};


class Sqrtx69 {
public:
    int mySqrt(int x) {
        for(long long i = 0;i<=x;i++)
        {
            if(i * i == x)
                return i;
            if(i * i > x)
                return i - 1;
        }
        return 0;
    }
};


class Solution { // binary tree faster
public:
    int mySqrt(int x) {
        if(x == 0 || x == 1)
            return x;
        int right = x;
        int left = 1;
        int mid = -1;

        while(right >= left)
        {
            mid = left + (right - left)/2;
            long long square = static_cast<long long>(mid) * mid;
            if(square > x)
                right = mid - 1;
            else if(square < x)
                left = mid + 1;
            else
                return mid;
        }
        return static_cast<int>(std::round(right));
        // if(square < x)
        //     return mid;
        // return mid -1;
    }
};

class Pow_xn_50 {
   double recursive(double x, long n)
    {
        double f = 1;
        if(n%2 == 1)
        f = x;
        if(n == 0)
            return 1;
        return recursive(x*x, n/2)*f;        
    }
public:
    double myPow(double x, int n) {
    if(n < 0)
    x = 1/x;
    double result = recursive(x,abs(n));
    return result;
    }
};



class Max_Points_on_a_Line_149 {
public:
    double slope(double x1,double y1,double x2,double y2){
        if(x2==x1)return INT_MAX;
        double m=(y2-y1)/(x2-x1);
        return m;
    }
    int maxPoints(vector<vector<int>>& points) {
        if(points.size()==1)return 1;
        int ans=0;
        int n=points.size();
        for(int i=0;i<n;i++){
            map<double,int> mp;
            for(auto it:points){
                if(it==points[i])continue;
                mp[slope(points[i][0],points[i][1],it[0],it[1])]++;
            }
            for(auto it:mp)
                ans=max(ans,it.second+1);
        }
        return ans;
    }
// double func_x(double slop,double x, double y)
// {
    
//     int b = y-slop*x;
//     cout <<b <<" , "<<slop<< " , "<<(-b)/slop <<endl;
//     return (-b)/slop;

// }

// struct pair_hash {
//     std::size_t operator()(const std::pair<double, double>& p) const {
//         auto hash1 = std::hash<double>{}(p.first);
//         auto hash2 = std::hash<double>{}(p.second);
//         return hash1 ^ (hash2 << 1); // combine the two hashes
//     }
// };

// unordered_map<pair<double,double>, set<vector<int>>, pair_hash> mapping;
// unordered_map<int, set<vector<int>>> mapping_x_is_zero; //front is x value;
// unordered_map<int, set<vector<int>>> mapping_y_is_zero;
//     int maxPoints(vector<vector<int>>& points) {
//     if(points.size() <= 2)
//         return points.size();
//     int result = 0;
//         for(int i = 0;i<points.size();i++)
//             for(int j = i+1;j<points.size();j++)
//             {
//                 double slop = 0;
//                 if(static_cast<double>(points[i][0] - points[j][0]) == 0)
//                 {
//                     mapping_x_is_zero[points[i][0]].insert(points[i]);
//                     mapping_x_is_zero[points[i][0]].insert(points[j]); 
//                 }
//                 else if(static_cast<double>(points[i][1] - points[j][1]) == 0)
//                 {
//                     mapping_y_is_zero[points[i][0]].insert(points[i]);
//                     mapping_y_is_zero[points[i][0]].insert(points[j]);                     
//                 }
//                 else
//                 {
//                         slop = static_cast<double>(points[i][1] - points[j][1])/static_cast<double>(points[i][0] - points[j][0]);
//                         mapping[{func_x(slop,points[i][0],points[i][1]),slop}].insert(points[i]);
//                         mapping[{func_x(slop,points[i][0],points[i][1]),slop}].insert(points[j]);      
//                 }          
//             }
//         for(auto i = mapping.begin();i != mapping.end();i++)
//         {
//             //cout <<i->first.first<< " , " << i->second.size() << endl;
//             result = max(result,(int)i->second.size());
//         }

//         for(auto i = mapping_y_is_zero.begin();i != mapping_y_is_zero.end();i++)
//         {
//             //cout <<i->first<< " , " << i->second.size() << endl;
//             result = max(result,(int)i->second.size());
//         }

//         for(auto i = mapping_x_is_zero.begin();i != mapping_x_is_zero.end();i++)
//         {
//             //cout <<i->first<< " , " << i->second.size() << endl;
//             result = max(result,(int)i->second.size());
//         }
//         return result;   
//     }
};