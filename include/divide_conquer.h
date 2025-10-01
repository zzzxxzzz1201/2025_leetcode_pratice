#pragma once
#include "head.h"


struct TreeNode {
      int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 };

 void divide(vector<int>& nums,int left,int right, TreeNode* root)
 {
    if(right < left)
        return;
    int mid = (left+right)/2;
    root->val = nums[mid];
    if(left <= mid-1)
    {
        root->left = new TreeNode();
        divide(nums, left,mid-1,root->left);
    }
    if(right >= mid+1)
    {
        root->right = new TreeNode();
        divide(nums, mid+1,right,root->right);
    }
    return;
 }
class Convert_Sorted_Array_to_Binary_Search_Tree_108 {
public:
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        TreeNode* root = new TreeNode();
        divide(nums,0,nums.size()-1,root);
        return root;
    }
};




struct ListNode {
     int val;
     ListNode *next;
     ListNode() : val(0), next(nullptr) {}
     ListNode(int x) : val(x), next(nullptr) {}
     ListNode(int x, ListNode *next) : val(x), next(next) {}
 };
 
 ListNode* split(ListNode* a,int num)  //return next node;
 {
    if(num <= 0 && a == NULL)
        return nullptr;
    while(num > 1 && a->next != NULL)
    {
        //cout << a->val <<endl;
        a = a->next;
        num--;
    }
    ListNode* return_node = a->next;
    a->next = NULL;
    return return_node;
 }
 ListNode* merge(ListNode* a, ListNode* b,ListNode* first)
 {
    ListNode* cur = first;
    while(a != NULL && b != NULL)
    {
        if(a->val < b->val)
        {
            cur->next = a;
            a = a->next;
        }
        else
        {
            cur->next = b;
            b = b->next;
        }
        cur = cur->next;
    }
    if(a != NULL)
    {
        cur->next = a;
    }
    else
    {
        cur->next = b;
    }
    while(cur->next != NULL)
    {
        cur = cur->next;
    }
    return cur;
 }
class Sort_List_148 {
public:
    ListNode* sortList(ListNode* head) {
        if(head == NULL || head->next == NULL)
            return head;
        int size_interval = 1;
        ListNode* front = head;
        int list_size = 0;
        while(front)
        {
            list_size++;
            front = front->next;
        }
        ListNode* return_front = new ListNode();
        return_front->next = head;
        for(int i = size_interval;i<list_size;i = i*2)
        {
            ListNode* pre = return_front;
            for(int j = 0;j + i<list_size; j = j+i*2)
            {
                ListNode* a = pre->next;
                ListNode* b = split(a,i);
                ListNode* rear = split(b,i);
                pre = merge(a,b,pre);
                pre->next = rear;
            }
        }
        return return_front->next;
    }
};

// Definition for a QuadTree node.
class Node {
public:
    bool val;
    bool isLeaf;
    Node* topLeft;
    Node* topRight;
    Node* bottomLeft;
    Node* bottomRight;
    
    Node() {
        val = false;
        isLeaf = false;
        topLeft = NULL;
        topRight = NULL;
        bottomLeft = NULL;
        bottomRight = NULL;
    }
    
    Node(bool _val, bool _isLeaf) {
        val = _val;
        isLeaf = _isLeaf;
        topLeft = NULL;
        topRight = NULL;
        bottomLeft = NULL;
        bottomRight = NULL;
    }
    
    Node(bool _val, bool _isLeaf, Node* _topLeft, Node* _topRight, Node* _bottomLeft, Node* _bottomRight) {
        val = _val;
        isLeaf = _isLeaf;
        topLeft = _topLeft;
        topRight = _topRight;
        bottomLeft = _bottomLeft;
        bottomRight = _bottomRight;
    }
};

pair<bool,bool> divide(vector<vector<int>>& grid,Node* root ,int n,int row, int col)
{
    if(n == 0)
        return {false,false}; 
    if(n == 1)
    {
        root->val = grid[row][col];
        root->isLeaf = true;
        return {true, root->val};
    }
    Node* topLeft = new Node();
    Node* topRight = new Node();
    Node* bottomLeft = new Node();
    Node* bottomRight = new Node();
    pair<bool,bool> topLeft_value = divide(grid, topLeft ,n/2,row,col);
    pair<bool,bool> topRight_value = divide(grid, topRight ,n/2,row,col+n/2);
    pair<bool,bool> bottomLeft_value = divide(grid, bottomLeft ,n/2,row+n/2,col);
    pair<bool,bool> bottomRight_value = divide(grid, bottomRight ,n/2,row+n/2,col+n/2);
    if(topLeft_value.first && topRight_value.first && bottomLeft_value.first && bottomRight_value.first)
    {
        if((topLeft_value.second && topRight_value.second && bottomLeft_value.second &&  bottomRight_value.second) ||       (!topLeft_value.second && !topRight_value.second && !bottomLeft_value.second &&  !bottomRight_value.second))
        {
            root->isLeaf = true;
            root->val = grid[row][col];
            return {true,root->val};
        }        
    }
        root->isLeaf = false;
        root->topLeft = topLeft;
        root->topRight = topRight;
        root->bottomLeft = bottomLeft;
        root->bottomRight = bottomRight;
        return{false, false};
}
class Construct_Quad_Tree_427 {
public:
    Node* construct(vector<vector<int>>& grid) {
        Node* root = new Node();
        divide(grid,root ,grid.size(),0, 0);
        return root;
    }
};





struct ListNode {
     int val;
     ListNode *next;
     ListNode() : val(0), next(nullptr) {}
     ListNode(int x) : val(x), next(nullptr) {}
     ListNode(int x, ListNode *next) : val(x), next(next) {}
};
 
 ListNode* merge(ListNode* a, ListNode* b)
 {
    ListNode* front = new ListNode();
    ListNode* result = front;
    while(a != NULL && b != NULL)
    {
        if(a->val < b->val)
        {
            front->next = a;
            a = a->next;
        }
        else
        {
            front->next = b;
            b = b->next;
        }
        front = front->next;
    }
    if(a == NULL)
        front->next = b;
    else
        front->next = a;
    return result->next;  
 }
class Merge_k_Sorted_Lists_23 {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        if(lists.empty())
            return NULL;
        ListNode* first = lists[0];
        for(int i = 1;i<lists.size();i++)
        {
            first = merge(first, lists[i]);
        }
        return first;
    }
};