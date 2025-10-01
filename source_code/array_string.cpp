using namespace std;
#include "head.h"
#include "array_string.h"


void merge_sorted_array_88::merge(vector<int>& nums1, int m, vector<int>& nums2, int n)
{

    vector<int> temp(nums1);
    int i = 0, j = 0;
    int total = 0;
    while(total < m+n)
    {
        if(i == m)
            nums1.at(total) = nums2.at(j++);
        else if(j == n)
            nums1.at(total) = temp.at(i++);
        else
        {
            if(less<int>()(temp.at(i),nums2.at(j)))
                nums1.at(total) = temp.at(i++);
            else
                nums1.at(total) = nums2.at(j++);
        }
        total++;
    }
}

int remove_element_27::removeElement(vector<int>& nums, int val) {
        int total = 0;
        int first = 0;
        int rear = nums.size()-1;
        while(first <= rear)
        {
            if(nums.at(first) == val)
            {
                swap(nums.at(first),nums.at(rear--)); 
            }
            else
            {
                total++;
                first++;
            }
        }
        return total;   
    }

// Remove_Duplicates_from_Sorted_Array_26::removeDuplicates(vector<int>& nums)
// {

// }

