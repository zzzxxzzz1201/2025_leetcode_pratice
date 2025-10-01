#pragma once
#include "head.h"
using namespace std;
class merge_sorted_array_88
{
public:
    void merge(vector<int> &nums1, int m, vector<int> &nums2, int n);
};

class remove_element_27
{
public:
    int removeElement(vector<int> &nums, int val);
};

class Remove_Duplicates_from_Sorted_Array_26
{
public:
    int removeDuplicates(vector<int> &nums)
    {
        int j = 1;
        for (int i = 1; i < nums.size(); i++)
        {
            if (nums[i] != nums[i - 1])
            {
                nums[j] = nums[i];
                j++;
            }
        }
        return j;
    }

    // int removeDuplicates(vector<int>& nums) {
    // int total = 0, last_unique = 0, next = 1;
    // int now_key = 0;
    // int nums_size = nums.size();
    // if(nums_size != 0)
    // {
    //     total = 1;
    //     now_key = nums.at(0);
    // }
    // while(next < nums_size)
    // {
    //     if(now_key == nums.at(next))
    //         next++;
    //     else
    //     {
    //         now_key = nums.at(next);
    //         nums.at(last_unique+1) = nums.at(next);
    //         total++;
    //         next++;
    //         last_unique++;
    //     }
    // }
    // return total;
    // }
};

class Remove_Duplicates_from_Sorted_Array_II_80
{
public:
    // int removeDuplicates(vector<int> &nums)
    // {
    //     int total = 1;
    //     int last_not_unique = 1;
    //     bool duplicate = false;
    //     int first = 1;
    //     int nums_size = nums.size();
    //     while (first < nums_size)
    //     {
    //         if (nums.at(first - 1) != nums.at(first))
    //         {
    //             duplicate = false;
    //             nums.at(last_not_unique++) = nums.at(first);
    //             total++;
    //         }
    //         else
    //         {
    //             if (duplicate != true)
    //             {
    //                 duplicate = true;
    //                 nums.at(last_not_unique++) = nums.at(first);
    //                 total++;
    //             }
    //         }
    //         first++;
    //     }
    //     return total;
    // }
    int removeDuplicates(vector<int> &nums)
    {
        int i = 0;
        // int ele= nums[0];
        for (auto ele : nums)
        {
            if (i == 0 || i == 1 || nums[i - 2] != ele)
            {
                nums[i] = ele;
                i++;
            }
        }
        return i;
    }
};

class Majority_Element_169
{
public:
    int majorityElement(vector<int> &nums)
    { // use Moore Voting Algorithm
        int count = 0;
        int candidate = 0;

        for (int num : nums)
        {
            if (count == 0)
            {
                candidate = num;
            }

            if (num == candidate)
            {
                count++;
            }
            else
            {
                count--;
            }
        }

        return candidate;
    }
    // int majorityElement(vector<int>& nums) {
    //     unordered_map<int,int> record;
    //     for(int i = 0;i<nums.size(); i++)
    //     {
    //         record[nums.at(i)]++;
    //     }
    //     int result = -1;
    //     int major_number = 0;
    //     for(auto &a : record)
    //     {
    //         if(a.second>major_number)
    //         {
    //             result = a.first;
    //             major_number = a.second;

    //         }
    //     }
    //     return result;
    // }
};

class Rotate_Array_189
{
public:
    void rotate(vector<int> &nums, int k)
    {
        k = k % nums.size();
        reverse(nums.begin(), nums.end());
        reverse(nums.begin(), nums.begin() + k);
        reverse(nums.begin() + k, nums.end());
    }
    // void rotate(vector<int>& nums, int k) {
    //     vector<int> nums_copy(nums);
    //     for(int i = 0;i<nums.size();i++)
    //     {
    //         nums_copy.at(i) = nums.at((i+(nums.size()-(k%nums.size())))%nums.size());
    //     }
    //     for(int i = 0;i<nums.size();i++)
    //         nums.at(i) = nums_copy.at(i);
    //}
};

class Best_Time_to_Buy_and_Sell_Stock_121
{
public:
    int maxProfit(vector<int> &prices)
    {
        int lowest_price = prices[0];
        int max_profit = 0;
        int prices_size = prices.size();
        for (int i = 1; i < prices_size; i++)
        {
            if (lowest_price > prices[i])
                lowest_price = prices[i];
            else
            {
                if (prices[i] - lowest_price > max_profit)
                    max_profit = prices[i] - lowest_price;
            }
        }
        return max_profit;
    }
};

class Best_Time_to_Buy_and_Sell_Stock_122
{
public:
    int maxProfit(vector<int> &prices)
    {
        int now_lowest_price = prices[0];
        int profit = 0;
        int prices_size = prices.size();
        for (int i = 1; i < prices_size; i++)
        {
            if (now_lowest_price > prices[i])
                now_lowest_price = prices[i];
            else
            {
                if (prices[i] - now_lowest_price > 0)
                {
                    profit += prices[i] - now_lowest_price;
                    now_lowest_price = prices[i];
                }
            }
        }
        return profit;
    }
};

class Jump_Game_55
{
public:
    bool canJump(vector<int> &nums)
    {
        int maxIdx = nums[0];

        for (int i = 0; i < nums.size(); ++i)
        {
            if (maxIdx >= nums.size() - 1)
                return true;

            if (nums[i] == 0 && maxIdx == i)
                return false; // Can end the program earlier, the only way that can not arrive to the end is the current maxidex value(nums[maxidex]) is 0

            if (i + nums[i] > maxIdx)
                maxIdx = i + nums[i];
        }

        return true;
    }
    // bool canJump(vector<int>& nums) {
    //     queue<int> position;
    //     int bigest = 0;
    //     position.push(0);
    //     while(!position.empty())
    //     {
    //         int temp = position.front();
    //         position.pop();
    //         if(temp >= nums.size()-1)
    //             return true;
    //         while(nums[temp]+temp > bigest)
    //         {
    //             bigest++;
    //             position.push(bigest);
    //         }

    //     }
    //     return false;
    // }
};

class Jump_Game_II_45
{
public:
    int jump(vector<int> &nums)
    {
        int goal = nums.size() - 1;
        if (goal <= 0)
            return 0;
        int min_path = 1;
        int now_bigest_position = nums[0];
        int now_min_position = 1;
        while (now_bigest_position < goal)
        {
            int temp_biggest_position = now_bigest_position;
            for (int i = now_min_position; i <= now_bigest_position; i++)
            {
                if (nums.at(i) + i > temp_biggest_position)
                    temp_biggest_position = nums.at(i) + i;
            }
            now_min_position = now_bigest_position + 1;
            now_bigest_position = temp_biggest_position;
            min_path++;
        }
        return min_path;
    }
};

class H_Index_274
{
public:
    int hIndex(vector<int> &v)
    { // O(2n)
        int n = v.size(), ans = 0;
        vector<int> temp(n + 1, 0);

        // Count how many papers have a certain number of citations
        for (int i = 0; i < n; i++)
        {
            if (v[i] >= n)
                temp[n]++;
            else
                temp[v[i]]++;
        }

        // Calculate the h-index
        int totalValue = 0;
        for (int i = n; i >= 0; i--)
        {
            totalValue += temp[i];
            if (totalValue >= i)
                return i;
        }

        return 0;
    }
    // int hIndex(vector<int>& citations) {  //O(nlogn+n)
    //     sort(citations.begin(),citations.end(),[](int i, int j)->int{return greater<int>()(i,j);});
    //     int index = 0;
    //     while(index < citations.size())
    //     {
    //         if(citations.at(index) >= index+1)
    //             index++;
    //         else
    //             break;
    //     }
    //     return index;
    // }
};

class Insert_Delete_GetRandom_380
{

public:
    unordered_map<int, int> s;
    vector<int> idx;
    Insert_Delete_GetRandom_380()
    {
    }

    bool insert(int val)
    {
        if (s.find(val) == s.end())
        {
            idx.push_back(val);
            s.insert({val, idx.size()});
            return true;
        }
        return false;
    }

    bool remove(int val)
    {
        if (s.find(val) == s.end())
            return false;
        int pos = s.at(val);
        int last = idx.back();
        idx.at(pos) = last;
        idx.pop_back();
        s.erase(val);
        return true;
    }

    int getRandom()
    {
        default_random_engine e(time(nullptr));
        uniform_int_distribution<int> rand_index(0, idx.size() - 1);
        return idx.at(rand() % idx.size());
    }
};

class Product_of_Array_Except_Self_238
{
public:
    vector<int> productExceptSelf(vector<int> &nums)
    {
        int production_size = nums.size();
        vector<int> left_production(production_size);
        vector<int> right_production(production_size);
        vector<int> result(production_size);
        left_production.at(0) = 1;
        right_production.at(0) = 1;
        for (int i = 0; i < nums.size() - 1; i++)
        {
            left_production.at(i + 1) = (left_production.at(i) * nums.at(i));
            right_production.at(i + 1) = (right_production.at(i) * nums.at(nums.size() - i - 1));
        }
        for (int j = 0; j < nums.size(); j++)
        {
            result.at(j) = (left_production.at(j) * right_production.at(production_size - j - 1));
        }
        return result;
    }
};

class Gas_Station_134
{
public:
    int canCompleteCircuit(vector<int> &gas, vector<int> &cost)
    {
        int station_size = gas.size();
        int total_surplus = 0;
        int surplus = 0; // Test for current station is avalible to finish the circuit.
        int cur_pos = 0;
        for (int i = 0; i < gas.size(); i++)
        {
            int temp = gas.at(i) - cost.at(i);
            total_surplus += temp;
            surplus += temp;
            if (surplus < 0)
            {
                surplus = 0;
                cur_pos = i + 1; // make sure the cur_pos is the lowest point. so we do not need to worry total_surplus>=0, the previous station might have extreamly low point below this point.
            }
        }
        return (total_surplus >= 0) ? cur_pos : -1;
    }
};

class Candy_135
{
public:
    // int candy(std::vector<int>& ratings) { //two pass method
    //     int n = ratings.size();
    //     std::vector<int> candies(n, 1);

    //     for (int i = 1; i < n; ++i) {
    //         if (ratings[i] > ratings[i - 1]) {
    //             candies[i] = candies[i - 1] + 1;
    //         }
    //     }

    //     for (int i = n - 2; i >= 0; --i) {
    //         if (ratings[i] > ratings[i + 1]) {
    //             candies[i] = std::max(candies[i], candies[i + 1] + 1);
    //         }
    //     }

    //     int totalCandies = 0;
    //     for (int candy : candies) {
    //         totalCandies += candy;
    //     }

    //     return totalCandies;
    // }

    int candy(std::vector<int> &ratings)
    { // one pass method (I think this method is much easy to understand)
        int n = ratings.size();
        int ret = 1;
        int up = 0;
        int down = 0;
        int peak = 0; // record height from the peak(except peak node)
        for (int i = 1; i < n; i++)
        {
            int temp = ratings.at(i) - ratings.at(i - 1);
            if (temp > 0)
            {
                down = 0;
                up += 1;
                peak = up; // This step could not use += 1
                ret += 1 + up;
            }
            else if (temp == 0)
            {
                down = 0;
                up = 0;
                peak = 0;
                ret += 1;
            }
            else
            {
                up = 0;
                down += 1;
                ret += down;
                if (down > peak)
                    ret++; // peak should be higher to maintain the requirements.
            }
        }
        return ret;
    }
};

class Container_With_Most_Water_11
{
public:
    int maxArea(vector<int> &height)
    {
        int rear = height.size() - 1;
        int front = 0;
        int result = 0;
        while (rear > front)
        {
            result = max(result, min(height.at(rear), height.at(front)) * (rear - front));
            if (height.at(rear) - height.at(front) < 0)
            {
                int temp_rear = rear - 1;
                while (temp_rear > front && height.at(temp_rear) < height.at(rear))
                {
                    temp_rear--;
                }
                rear = temp_rear;
            }
            else
            {
                int temp_front = front + 1;
                while (temp_front < rear && height.at(temp_front) < height.at(front))
                {
                    temp_front++;
                }
                front = temp_front;
            }
        }
        return result;
    }
};

class Trapping_Rain_Water_42
{ // a little bit difficult
public:
    int trap(vector<int> &height)
    {
        int height_size = height.size();
        int left_max = height[0];
        int right_max = height[height_size - 1];
        int left = 0;
        int right = height_size - 1;
        int result = 0;
        while (left < right)
        {
            int temp = 0;
            if (left_max > right_max)
            {
                temp = height[right - 1];
                if (temp > right_max)
                    right_max = temp;
                else
                    result += right_max - temp;
                right--;
            }
            else
            {
                temp = height[left + 1];
                if (temp > left_max)
                    left_max = temp;
                else
                    result += left_max - temp;
                left++;
            }
        }
        return result;
    }
};

class Roman_to_Integer_13
{
public:
    unordered_map<char, int> roman_int{{'I', 1}, {'V', 5}, {'X', 10}, {'L', 50}, {'C', 100}, {'D', 500}, {'M', 1000}};
    int romanToInt(string s)
    {
        int result = 0;
        char pre = 'n';
        for (auto &c : s)
        {
            int temp = roman_int[c];
            if (c == 'V' || c == 'X')
                if (pre == 'I')
                    temp = roman_int[c] - 2 * roman_int[pre];
            if (c == 'L' || c == 'C')
                if (pre == 'X')
                    temp = roman_int[c] - 2 * roman_int[pre];
            if (c == 'D' || c == 'M')
                if (pre == 'C')
                    temp = roman_int[c] - 2 * roman_int[pre];
            result += temp;
            cout << result << endl;
            pre = c;
        }
        return result;
    }
};

class Integer_to_Roman_12
{
public:
    vector<pair<int, string>> roman_integer{{1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"}, {100, "C"}, {90, "XC"}, {50, "L"}, {40, "XL"}, {10, "X"}, {9, "IX"}, {5, "V"}, {4, "IV"}, {1, "I"}};
    string intToRoman(int num)
    {
        int i = 0;
        string result;
        while (num > 0 && i < roman_integer.size())
        {
            if (num >= roman_integer[i].first)
            {
                result.append(roman_integer[i].second);
                num -= roman_integer[i].first;
            }
            else
                i++;
        }
        return result;
    }
};

class Length_of_Last_Word_58
{
public:
    int lengthOfLastWord(string s)
    {
        int first_blank = -1;
        int first_not_blank = 0;
        for (int i = s.size() - 1; i >= 0; i--)
        {
            cout << s.at(i) << endl;
            if (s.at(i) != ' ')
            {
                first_not_blank = i;
                break;
            }
        }

        for (int j = first_not_blank; j >= 0; j--)
        {
            if (s.at(j) == ' ')
            {
                first_blank = j;
                break;
            }
        }
        return first_not_blank - first_blank;
    }
};

class Longest_Common_Prefix_14
{
public:
public:
    string longestCommonPrefix(vector<string> &strs)
    {
        string result;
        bool stop = false;
        int prefix_size = 0;
        if (strs.empty())
            return result;
        while (stop == false && prefix_size < strs.at(0).size())
        {
            if (strs.at(0).size() == 0)
            {
                stop = true;
                break;
            }
            char temp = strs.at(0).at(prefix_size);
            for (int i = 1; i < strs.size(); i++)
            {
                if (strs.at(i).size() <= prefix_size || strs.at(i).at(prefix_size) != temp)
                {
                    stop = true;
                    break;
                }
            }
            if (stop == false)
                result += temp;
            prefix_size++;
        }
        return result;
    }
};

class Reverse_Words_in_a_String_151
{ // This question is easy to fault. the arry index is easy to confuse.
public:
public:
    string reverseWords(string s)
    {
        int first = 0;
        int s_size = s.size();
        int reverse_begin = 0;
        int front = 0;
        while (first < s_size)
        {
            while (first < s_size && s.at(first) == ' ')
            {
                first++;
            }
            if (first == s_size)
                break;
            int rear = first;
            while (rear < s_size && s.at(rear) != ' ')
            {
                rear++;
            }
            rear--;
            for (int i = first; i <= rear; i++)
            {
                s.at(reverse_begin++) = s.at(i);
            }
            reverse(s.begin() + front, s.begin() + reverse_begin);
            if (rear != s_size - 1)
                s.at(reverse_begin++) = ' ';
            front = reverse_begin;
            first = rear + 1;
        }
        if (s.at(reverse_begin - 1) == ' ')
            reverse_begin--; // prevent the last one with ' ' at the rear;
        s.resize(reverse_begin);
        reverse(s.begin(), s.end());
        return s;
    }
};

class Zigzag_Conversion_6
{
public:
    string convert(string s, int numRows)
    {
        if (numRows == 1 || s.size() <= numRows)
            return s;
        unordered_map<int, vector<char>> test; // The iterator can not follow the sequece of key.
        int reverse = 1;
        int begin = 0;
        for (int i = 0; i < s.size(); i++)
        {
            begin += reverse;
            if (begin == 1)
                reverse = 1;
            else if (begin == numRows)
                reverse = -1;
            test[begin].push_back(s.at(i));
        }

        int k = 0;
        for (int i = 1; i <= numRows; i++)
        {
            for (int j = 0; j < test.at(i).size(); j++)
            {
                s.at(k++) = test.at(i).at(j);
            }
        }

        return s;
    }
};

class Find_the_Index_of_the_First_Occurrence_in_a_String_28
{
public:
    int strStr(string haystack, string needle)
    {
        int needle_size = needle.size();
        int now_index = 0;
        for (int i = 0; haystack.size() - i >= needle.size(); i++)
        {
            bool match = true;
            for (int j = 0, k = i; j < needle_size; j++, k++)
            {
                if (haystack.at(k) != needle.at(j))
                {
                    match = false;
                    break;
                }
            }
            if (match == true)
                return i;
        }
        return -1;
    }
};

class Text_Justification_68
{
public:
    vector<string> fullJustify(vector<string> &words, int maxWidth)
    {
        vector<int> blank_number;
        queue<string> temp;
        vector<string> result;
        int now_max = 0;
        for (int i = 0; i < words.size(); i++)
        {
            if (words.at(i).size() + now_max + temp.size() <= maxWidth) // < or <=
            {
                temp.push(words.at(i));
                now_max += words.at(i).size();
            }
            else
            {
                int white_space = maxWidth - now_max;
                blank_number.assign(temp.size(), 0); // final one = 0;
                if (temp.size() > 1)
                {
                    for (int j = 0; j < white_space; j++)
                    {
                        blank_number.at(j % (blank_number.size() - 1))++;
                    } // calculate white sapce number
                }
                string line(maxWidth, ' ');
                int front = 0;
                int space_index = 0;
                while (true) // one line
                {
                    copy(temp.front().begin(), temp.front().end(), line.begin() + front);
                    front += temp.front().size() + blank_number.at(space_index++);
                    // cout << front << "," << temp.size() << "," <<blank_number.size() << "," << space_index <<endl;
                    // cout << line <<endl;
                    temp.pop();
                    if (temp.empty())
                        break;
                }
                cout << "finish" << endl;
                result.push_back(line);
                i--;
                blank_number.clear();
                now_max = 0;
                // cout << line <<endl;
            }
        }
        string final_line(maxWidth, ' ');
        int first_index = 0;
        while (!temp.empty())
        {
            copy(temp.front().begin(), temp.front().end(), final_line.begin() + first_index);
            first_index += temp.front().size() + 1;
            temp.pop();
        }
        result.push_back(final_line);
        return result;
    }
};


