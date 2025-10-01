#pragma once
#include "head.h"
//best_implementation
//https://leetcode.com/problems/validate-binary-search-tree/solutions/32112/learn-one-iterative-inorder-traversal-apply-it-to-multiple-tree-questions-java-solution/?envType=study-plan-v2&envId=top-interview-150

////from binary_tree_general.h
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};


class Binary_Tree_Right_Side_View_199 {
public:
    vector<int> rightSideView(TreeNode* root) {
        deque<TreeNode*> keep;
        if(!root)
            return {};
        keep.push_back(root);
        vector<int> result;
        while(!keep.empty())
        {
            result.push_back(keep.back()->val);
            int level_size = keep.size();
            while(level_size)
            {
                TreeNode* temp;
                temp = keep.front();
                keep.pop_front();
                if(temp->left)
                    keep.push_back(temp->left);
                if(temp->right)
                    keep.push_back(temp->right);
                level_size--;
            }
        }
        return result;
    }
};


class Average_of_Levels_in_Binary_Tree_637 {
public:
    vector<double> averageOfLevels(TreeNode* root) {
        if(root == NULL)
            return {};
        queue<TreeNode*> buffer;
        buffer.push(root);
        vector<double> result;
        while(!buffer.empty())
        {
            int level_size = buffer.size();
            double node_size = level_size;
            double sum = 0;
            while(level_size != 0)
            {
                TreeNode* temp_node = buffer.front();
                buffer.pop();
                sum += temp_node->val;
                if(temp_node->left)
                    buffer.push(temp_node->left);
                if(temp_node->right)
                    buffer.push(temp_node->right);
                level_size--;
            }
            result.push_back(sum/node_size);
        }
        return result;
    }
};


class Binary_Tree_Level_Order_Traversal_102 {
public:
    vector<vector<int>> levelOrder(TreeNode* root) {
        if(root == NULL)
            return {};
        queue<TreeNode*> buffer;
        buffer.push(root);
        vector< vector<int> > result;
        while(!buffer.empty())
        {
            int level_size = buffer.size();
            vector<int> temp;
            while(level_size != 0)
            {
                TreeNode* temp_node = buffer.front();
                buffer.pop();
                temp.push_back(temp_node->val);
                if(temp_node->left)
                    buffer.push(temp_node->left);
                if(temp_node->right)
                    buffer.push(temp_node->right);
                level_size--;
            }
            result.push_back(temp);
        }
        return result;
    }
};


class Binary_Tree_Zigzag_Level_Order_Traversal_103 {
public:
    vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
        if(root == NULL)
            return {};
        deque<TreeNode*> buffer;
        buffer.push_back(root);
        vector< vector<int> > result;
        bool switch_dir = true;
        while(!buffer.empty())
        {
            int level_size = buffer.size();
            vector<int> temp;
            while(level_size != 0)
            {
                TreeNode* temp_node = NULL;
                if(switch_dir)
                {
                    temp_node = buffer.front();
                    buffer.pop_front();
                    if(temp_node->left)
                    buffer.push_back(temp_node->left);
                    if(temp_node->right)
                    buffer.push_back(temp_node->right);
                }
                else
                {
                    temp_node = buffer.back();
                    buffer.pop_back();
                    if(temp_node->right)
                        buffer.push_front(temp_node->right);
                    if(temp_node->left)
                        buffer.push_front(temp_node->left);
                }
                temp.push_back(temp_node->val);
                level_size--;
            }
            switch_dir = !switch_dir; 
            result.push_back(temp);
        }
        return result;
    }
};


class Minimum_Absolute_Difference_in_BST_530 {                       //The way to save the pre value in inorder traversal.
int inorderTraverse(TreeNode* root, int& val, int& min_dif) {
    if (root->left != NULL)
        inorderTraverse(root->left, val, min_dif);
    if (val >= 0) 
        min_dif = min(min_dif, root->val - val);
    val = root->val;
    if (root->right != NULL) 
        inorderTraverse(root->right, val, min_dif);
    return min_dif;
}
int getMinimumDifference(TreeNode* root) {
    auto min_dif = INT_MAX, val = -1;
    return inorderTraverse(root, val, min_dif);
}

//     void inorder(TreeNode* root, vector<int> &path)
//     {
//         if(root == NULL)
//             return;
//         inorder(root->left, path);
//         path.push_back(root->val);
//         inorder(root->right, path);
//         return;

//     }
//     vector<int> path;
// public:
//     int getMinimumDifference(TreeNode* root) {
//         int min_value = INT_MAX;
//         inorder(root,path);
//         for(int i = 1;i<path.size();i++)
//         {
//             min_value = min(min_value, path[i] - path[i-1]);
//         }
//         return min_value;
//     }
};


class Kth_Smallest_Element_in_a_BST_230 {
    int node_num(TreeNode* root)
    {
        if(root == NULL)
            return 0;
        int left_num = node_num(root->left);
        int right_num = node_num(root->right);
        return left_num + right_num + 1;
    }
public:
    int kthSmallest(TreeNode* root, int k) {
        if(root == 0)
            return -1;
        int left_node_num = node_num(root->left);
        if(left_node_num+1 == k)
            return root->val;
        else if(left_node_num+1 > k)
            return kthSmallest(root->left,k);
        else
            return kthSmallest(root->right,k-left_node_num-1);
    }
};



class Validate_Binary_Search_Tree_98 {
    vector<int> result;
    void recursive(TreeNode* root,vector<int> &result)
    {
        if(root == NULL)
            return;
        recursive(root->left,result);
        result.push_back(root->val);
        recursive(root->right,result);
        return;
    }
public:
    bool isValidBST(TreeNode* root) {
        if(root == NULL)
            return true;
        recursive(root,result);
        for(int i = 1;i<result.size();i++)
        {
            if(result[i-1] >= result[i])
                return false;
        }
        return true;
    }
};