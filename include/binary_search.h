#pragma once
#include "head.h"

class Search_Insert_Position_35
{
public:
    int searchInsert(vector<int> &nums, int target)
    {
        int left = 0;
        int right = nums.size() - 1;
        int mid = 0;
        while (left <= right)
        {
            mid = (left + right) / 2;
            if (nums[mid] > target)
                right = mid - 1;
            else if (nums[mid] < target)
                left = mid + 1;
            else
                return mid;
        }
        if (nums[mid] > target)
            return mid;
        return mid + 1;
    }
};

class Search_a_2D_Matrix_74
{
public:
    bool searchMatrix(vector<vector<int>> &matrix, int target)
    {
        int row_size = matrix.size();
        int col_size = matrix[0].size();
        int left = 0;
        int right = row_size * col_size - 1;
        int mid = 0;
        int row = 0;
        int col = 0;
        while (right >= left)
        {
            mid = left + (right - left) / 2;
            row = mid / col_size; // should be col_size
            col = mid % col_size;
            if (matrix[row][col] > target)
                right = mid - 1;
            else if (matrix[row][col] < target)
                left = mid + 1;
            else
                return true;
        }
        return false;
    }
};

class Find_Peak_Element_162
{
public: // O(log n) solution.
    int findPeakElement(vector<int> &nums)
    {
        if (nums.size() == 1)
            return 0; // single element

        int n = nums.size();

        // check if 0th/n-1th index is the peak element
        if (nums[0] > nums[1])
            return 0;
        if (nums[n - 1] > nums[n - 2])
            return n - 1;

        // search in the remaining array
        int start = 1;
        int end = n - 2;

        while (start <= end)
        {
            int mid = start + (end - start) / 2;
            if (nums[mid] > nums[mid - 1] && nums[mid] > nums[mid + 1])
                return mid;
            else if (nums[mid] < nums[mid - 1])
                end = mid - 1;
            else if (nums[mid] < nums[mid + 1])
                start = mid + 1;
        }
        return -1; // dummy return statement
    }

    // O(n) solution
    //  int findPeakElement(vector<int>& nums) {
    //      int left = 0, right = nums.size() -1;
    //      if(nums.size() == 1)
    //          return 0;
    //      for(int i = 0;i<nums.size()-1;i++)
    //      {
    //          if(nums[i] > nums[i+1])
    //              return i;
    //      }
    //      return nums.size()-1;
    //  }
};

class Search_in_Rotated_Sorted_Array_33
{
public:
    int search(vector<int> &nums, int target)
    {
        int left = 0;
        int right = nums.size() - 1;
        int mid;
        while (right >= left)
        {
            mid = left + (right - left) / 2;
            int middle_value = nums[mid];
            int left_value = nums[left];
            int right_value = nums[right];
            if (middle_value == target)
                return mid;
            else if (middle_value >= left_value)
            {
                if (middle_value > target && target >= left_value)
                    right = mid - 1;
                else
                    left = mid + 1;
            }
            else if (middle_value <= right_value)
            {
                if (middle_value < target && target <= right_value)
                    left = mid + 1;
                else
                    right = mid - 1;
            }
        }
        return -1;
    }
};

class Find_First_and_Last_Position_of_Element_in_Sorted_Array_34
{
public:
    vector<int> searchRange(vector<int> &nums, int target)
    {
        int left = 0;
        int right = nums.size() - 1;
        int mid = 0;
        bool find = false;
        while (right >= left)
        {
            mid = left + (right - left) / 2;
            if (nums[mid] == target)
            {
                find = true;
                break;
            }
            else if (nums[mid] > target)
                right = mid - 1;
            else
                left = mid + 1;
        }
        if (!find)
            return {-1, -1};
        int last_left = mid;
        while (left <= mid)
        {
            if (nums[left] != target)
            {
                last_left = left;
                left = left + (mid - left + 1) / 2;
            }
            else
            {
                if (left == 0 || (nums[left - 1] != target))
                    break;
                else
                    left = last_left + (left - last_left + 1) / 2;
            }
        }
        int last_right = mid;
        while (right >= mid)
        {
            if (nums[right] != target)
            {
                last_right = right;
                right = right - (right - mid + 1) / 2;
            }
            else
            {
                if (right == nums.size() - 1 || (nums[right + 1] != target))
                    break;
                else
                    right = last_right - (last_right - right + 1) / 2;
            }
        }
        return {left, right};
    }
};

class Find_Minimum_in_Rotated_Sorted_Array_153
{
public:
    int findMin(vector<int> &nums)
    {
        int left = 0, right = nums.size() - 1;
        int mid = 0;
        while (right > left)
        {
            mid = left + (right - left) / 2; // can not use (right - left + 1) in [6,5] here.
            // cout << left << " , " << mid << " , " << right << endl;
            if (nums[mid] > nums[right])
                left = mid + 1;
            else
                right = mid;
        }
        return nums[left];
    }
};

class Median_of_Two_Sorted_Arrays_4
{
public:
    double findMedianSortedArrays(vector<int> &nums1, vector<int> &nums2)
    {
        int n1 = nums1.size();
        int n2 = nums2.size();
        int total_num = (n1 + n2) / 2;
        if ((n1 + n2) % 2 == 0)
            total_num--;
        int i = 0, j = 0;
        while (total_num > 0)
        {
            if (i == n1)
            {
                j += total_num;
                total_num = 0;
            }
            else if (j == n2)
            {
                i += total_num;
                total_num = 0;
            }
            else
            {
                if (nums1[i] <= nums2[j])
                    i++;
                else
                    j++;
            }
            total_num--;
        }
        int sum = 0;
        if ((n1 + n2) % 2 == 1)
        {
            if (i == n1)
            {
                return nums2[j];
            }
            else if (j == n2)
            {
                return nums1[i];
            }
            else
            {
                if (nums1[i] <= nums2[j])
                    return nums1[i];
                else
                    return nums2[j];
            }
        }
        else
        {
            double sum = 0;
            int two = 2;
            while (two > 0)
            {
                two--;
                if (i == n1)
                {
                    sum += nums2[j++];
                }
                else if (j == n2)
                {
                    sum += nums1[i++];
                }
                else
                {
                    if (nums1[i] <= nums2[j])
                        sum += nums1[i++];
                    else
                        sum += nums2[j++];
                }
            }
            return sum / 2;
        }
    }
};

class name
{
public:
    name() = default;
    name(const name &) = default;
    name(name &&) = default;
    name &operator=(const name &) = default;
    name &operator=(name &&) = default;
    virtual ~name() = default;
};