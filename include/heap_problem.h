#pragma once
#include "head.h"

class Kth_Largest_Element_in_an_Array_215 {
public:
    int findKthLargest(vector<int>& nums, int k) {
        // make_heap(nums.begin(),nums.end());
        // int i = 1;
        // while(i != k)
        // {
        //     pop_heap(nums.begin(),nums.end()-(i-1));
        //     i++;
        //     //nums.pop_back();
        // }
        // return nums[0];
        if (nums.size() ==1)
            return nums[0];
        k = k -1;
        int left = 0;
        int right = nums.size()-1;
        int l = left;
        int r = right + 1;
        while(right > left)
        {
            int pivot = nums[left];
            while(pivot > nums[--r])
            {
                if(r == left)
                    break;
            }

            while(pivot < nums[++l])
            {
                if(l == right)
                    break;
            }
            if(r <= l)
            {
                swap(nums[r], nums[left]);
                if(r == k)
                    return nums[r];
                else if(r < k)
                {
                    left = r + 1;
                }
                else
                    right = r -1;
                r = right + 1; //need to remember to recover r and i;
                l = left;
            }
            else
            {
                swap(nums[l],nums[r]);
            }
        }
        return nums[right];
    }
};


class IPO_502 {
public:
    int findMaximizedCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
        vector<pair<int, int>> p;
        for(int i = 0;i<profits.size();i++)
        {
            p.push_back({capital[i],profits[i]});
        }
        sort(p.begin(),p.end());
         priority_queue<int> biggest;
         int total;
        for(int i = 0;i<p.size() && k > 0;i++)
        {
            if(p[i].first <= w)
            {
                biggest.push(p[i].second);
                cout << "get in" <<endl;
            }
            else
            {
                if(biggest.empty())
                    break;
                i--;
                k--;
                w += biggest.top();
                cout << k <<endl;
                biggest.pop();
            }
        }
        while(k>0)
        {
            if(biggest.empty())
                    break;
                k--;
                w += biggest.top();
                biggest.pop();
        }
        return w;
    }
};

//https://leetcode.com/problems/find-k-pairs-with-smallest-sums/solutions/84551/simple-java-o-klogk-solution-with-explanation/?envType=study-plan-v2&envId=top-interview-150
// It is actually the same as how we merge k sorted list, in this question, the following are the k sorted list(each number in nums1[] full-mesh with the numbers in nums2[].

// (1,2) -> (1,9) -> (1,10) -> (1,15)
// (7,2) -> (7,9) -> (7,10) -> (7,15)
// (11,2) -> (11,9) -> (11,10) -> (11,15)
// (16,2) -> (16,9) -> (16,10) -> (16,15)

// Remember how we do in "merge k sorted list"? We simply add the head of the list into the heap and when a node is poll(), we just add the node.next.

class Find_K_Pairs_with_Smallest_Sums_373 {
public:
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        
        priority_queue<pair<int,pair<int,int>>,vector<pair<int,pair<int,int>>>,greater<pair<int,pair<int,int>>>> pq;
        vector<vector<int>> ans;

        for(int i = 0;i<nums1.size() && i <= k; i++)
        {
            pq.push({nums1[i] + nums2[0],{i,0}});
        }

        while(k > 0)
        {
            int i = pq.top().second.first;
            int j = pq.top().second.second;
            ans.push_back({nums1[pq.top().second.first],nums2[pq.top().second.second]});
            pq.pop();
            if(j + 1< nums2.size())
                pq.push({nums1[i] + nums2[j+1],{i,j+1}});
            k--;
        }
        return ans;
    }
};

class Find_Median_from_Data_Stream_295 {
public:
    priority_queue<double, vector<double>, greater<double>> bigger;
    priority_queue<double> smaller;
    int num_element;
    Find_Median_from_Data_Stream_295():num_element(0) {
        
    }
    
    void addNum(int num) {
        if(num_element%2 == 0)
        {
            if(smaller.empty())
            {
                bigger.push(static_cast<double>(num));
                num_element++;
                return;
            }
            double biggest_small = smaller.top();
            smaller.pop();
            bigger.push(max(biggest_small,static_cast<double>(num)));
            smaller.push(min(biggest_small,static_cast<double>(num)));
        }
        else
        {
            double smallest_big = bigger.top();
            bigger.pop();
            bigger.push(max( smallest_big,static_cast<double>(num)));
            smaller.push(min( smallest_big,static_cast<double>(num)));            
        }
        num_element++;
        return;
    }
    
    double findMedian() {
        if(num_element%2 == 0)
        {
            return (bigger.top() + smaller.top())/2;
        }
        else
        {
            return bigger.top();
        }
    }
};