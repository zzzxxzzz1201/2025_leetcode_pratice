#pragma once
#include "head.h"

class Summary_Ranges_228 {
public:
    vector<string> summaryRanges(vector<int>& nums) {
        if(nums.size() == 0)
            return {};
        vector<string> result;
        int left = 0;
        int right = 0;
        while(left < nums.size())
        {
            string temp_string;
            while(right + 1 < nums.size() && nums[right] + 1 == nums[right+1])
            {
                right++;
            }
            if(right == left)
            {
                temp_string = to_string(nums[left]);
            }
            else
            {
                temp_string += to_string(nums[left]);
                temp_string += "->";
                temp_string += to_string(nums[right]);
            }
            result.push_back(temp_string);
            left = right + 1;
            right = right + 1;
        }
        return result;
    }
};

class Merge_Intervals_56{

public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end());
        int left = intervals[0][0];
        int right = intervals[0][1];
        vector<vector<int>> result;
        for(int i = 1;i< intervals.size();i++)
        {
            if(intervals[i][0] > right)
            {
                result.push_back({left,right});
                left = intervals[i][0];
                right = intervals[i][1];
            }
            else 
                right = max(intervals[i][1], right);
        }
        result.push_back({left,right});
        return result;
    }
};



class Insert_Interval_57 {
public:

   vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) { //more clear answer.
        int n = intervals.size(), i = 0;
        vector<vector<int>> res;
        //case 1: no overlapping case before the merge intervals
		//compare ending point of intervals to starting point of newInterval
        while(i < n && intervals[i][1] < newInterval[0]){
            res.push_back(intervals[i]);
            i++;
        }                           
		//case 2: overlapping case and merging of intervals
        while(i < n && newInterval[1] >= intervals[i][0]){
            newInterval[0] = min(newInterval[0], intervals[i][0]);
            newInterval[1] = max(newInterval[1], intervals[i][1]);
            i++;
        }
        res.push_back(newInterval);
        // case 3: no overlapping of intervals after newinterval being merged
        while(i < n){
            res.push_back(intervals[i]);
            i++;
        }
        return res;
    }
    // vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
    //     int left = 0;
    //     int left_value = 0;
    //     vector<vector<int>> result;
    //     while(left < intervals.size())
    //     {
    //         if(newInterval[1] < intervals[left][0])
    //         {
    //             result.push_back(newInterval);
    //             break;
    //         }
    //         else if(newInterval[0] > intervals[left][1])
    //         {
    //             result.push_back(intervals[left]);
    //             left++;
    //         }
    //         else if(newInterval[0] > intervals[left][0])
    //         {
    //             newInterval[0] = intervals[left][0];
    //                                     cout << left <<endl;
    //         }
    //         else if(newInterval[1] < intervals[left][1])
    //         {
    //             newInterval[1] = intervals[left][1];
    //             left++;
    //         }
    //         else
    //         {
    //              left++;
    //         } 
    //     }


    //     if(left == intervals.size())
    //         result.push_back(newInterval);
    //     while(left < intervals.size())
    //     {
    //         result.push_back(intervals[left]);
    //         left++;
    //     }
    //     return result;
    // }
};



class Minimum_Number_of_Arrows_to_Burst_Balloons_452 {
public:
    int findMinArrowShots(vector<vector<int>>& points) {
        sort(points.begin(),points.end());
        int left = points[0][0];
        int right = points[0][1];
        int interval = 0;
        for(int i = 0;i<points.size();i++)
        {
            if(right < points[i][0])
            {
                left = points[i][0];
                right = points[i][1];
                interval++;
            }
            else
            {
                left = max(points[i][0],left);
                right = min(points[i][1],right);
            }
        }
        return ++interval;

    }
};