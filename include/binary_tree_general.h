#pragma once
#include "head.h"


// struct TreeNode {
//     int val;
//     TreeNode *left;
//     TreeNode *right;
//     TreeNode() : val(0), left(nullptr), right(nullptr) {}
//     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
//     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
// };



class Maximum_Depth_of_Binary_Tree_104 {
public:
    int maxDepth(TreeNode* root) {
    // recurisive way
    
    //     if(root)
    //         return 1+ max(maxDepth(root->left),maxDepth(root->right));
    //     return 0;
    //
    //----------------------------------------------------------------------
    
    //iterative way
        deque<TreeNode*> a;
        if(!root)
            return 0;
        a.push_back(root);
        int num = 1;
        int level = 0;
        bool has_value = true;
        while(num)
        {
            level++;
            int next_num = 0;
            while(num != 0)
            {
                TreeNode* temp = a.front();
                a.pop_front();
                num--;
                if(temp->left)
                {
                a.push_back(temp->left);
                next_num++;  
                }

                if(temp->right)
                {
                a.push_back(temp->right);
                next_num++;                  
                }
            }
            if(next_num !=0)
            {
                has_value = true;
                num = next_num;
            }
        }
        return level;
    }

};


class Same_Tree_100 {
public:
    bool isSameTree(TreeNode* p, TreeNode* q) {
        bool now_node = true;
        if(p && q)
        {
            if(p->val == q->val)
                return  isSameTree(p->left,q->left) && isSameTree(p->right,q->right);
        }
        
        if(!p && !q)
            return true;
        
        return false;
    }
};


class Invert_Binary_Tree_226 {
public:
    TreeNode* invertTree(TreeNode* root) {
        if(!root)
            return NULL;
        TreeNode* temp = root->left;
        root->left = root->right;
        root->right = temp;
        invertTree(root->left);
        invertTree(root->right);
        return root;
    }
};


class Symmetric_Tree_101 {
public:

//recursive_method           a little bit difficult
    bool recursive(TreeNode* left, TreeNode* right)
    {
        if(!left && !right)
            return true;
        if(left != NULL && right != NULL)
        {
            return(left->val == right->val) && recursive(left->left,right->right) && recursive(left->right,right->left);
        }
        return false;
    }
    bool isSymmetric(TreeNode* root) {
    
    if(!root)
        return true;
    return recursive(root->left,root->right);



    //iterator method
    //---------------------------------------------------
        if(!root)
            return true;
        deque<TreeNode*> buffer;
        buffer.push_front(root->left);
        buffer.push_back(root->right);

        while(!buffer.empty())
        {
            TreeNode* temp_left = buffer.back();
            buffer.pop_back();
            TreeNode* temp_right = buffer.front();
            buffer.pop_front();
            if(!temp_left && !temp_right)
                continue;
            else if(temp_left != NULL && temp_right != NULL)
            {
                if(temp_left->val != temp_right->val)
                    return false;
                buffer.push_front(temp_left->left);
                buffer.push_front(temp_left->right);
                buffer.push_back(temp_right->right);
                buffer.push_back(temp_right->left);
            }
            else
                return false;
        }
        return true;
    }
};



class Construct_Binary_Tree_from_Preorder_and_Inorder_Traversal_105 {
public:
   TreeNode* recursive(vector<int>& preorder,int pre_left, vector<int>& inorder, int in_left,int in_right)
   {
        // if(in_left > in_right)
        //     return NULL; 
        // if(in_left == in_right)
        //     return new TreeNode(inorder[in_left]);

        int mid;
        int pivot = preorder[pre_left];
        for(int i = in_left;i <= in_right;i++)
        {
            if(inorder[i] == pivot)
            {
                mid = i;
                break;
            }
        }
        TreeNode* result= new TreeNode(inorder[mid]);
        int left_interval = mid-in_left;
        int right_interval = in_right-mid;

        if(left_interval > 0 )
            result->left = recursive(preorder, pre_left+1,inorder, in_left, mid-1);
        if(right_interval > 0)
            result->right = recursive(preorder,pre_left+1+left_interval,inorder,mid+1, in_right);
        return result;
   }
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        return recursive(preorder,0,inorder,0,inorder.size()-1);
    }
};


class Construct_Binary_Tree_from_Postorder_and_Inorder_Traversal_106 {
public:
  TreeNode* recursive(vector<int>& preorder,int post_right, vector<int>& inorder, int in_left,int in_right)
   {
        // if(in_left > in_right)
        //     return NULL; 
        // if(in_left == in_right)
        //     return new TreeNode(inorder[in_left]);

        int mid;
        int pivot = preorder[post_right];
        for(int i = in_left;i <= in_right;i++)
        {
            if(inorder[i] == pivot)
            {
                mid = i;
                break;
            }
        }
        TreeNode* result= new TreeNode(inorder[mid]);
        int left_interval = mid-in_left;
        int right_interval = in_right-mid;

        if(left_interval > 0 )
            result->left = recursive(preorder, post_right-1-right_interval,inorder, in_left, mid-1);
        if(right_interval > 0)
            result->right = recursive(preorder,post_right-1,inorder,mid+1, in_right);
        return result;
   }
    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        return recursive(postorder,postorder.size()-1,inorder,0,inorder.size()-1);
    }
};



class Flatten_Binary_Tree_to_Linked_List_114 {
    public:
    //iterative method 
    //https://leetcode.com/problems/populating-next-right-pointers-in-each-node-ii/solutions/962162/c-iterative-constant-space-solution-explained-100-time-75-space/?envType=study-plan-v2&envId=top-interview-150
    // see the picture below
    void flatten(TreeNode *root) {
		TreeNode*now = root;
		while (now)
		{
			if(now->left)
			{
                //Find current node's prenode that links to current node's right subtree
				TreeNode* pre = now->left;
				while(pre->right)
				{
					pre = pre->right;
				}
				pre->right = now->right;
                //Use current node's left subtree to replace its right subtree(original right 
                //subtree is already linked by current node's prenode
				now->right = now->left;
				now->left = NULL;
			}
			now = now->right;
		}
    }
    // void recursive(TreeNode* &root, TreeNode* &pre) {
    //    if(root == NULL)
    //         return;
    //     recursive(root->right, pre);
    //     recursive(root->left, pre);
    //     root->right = pre;
    //     root->left = NULL;
    //     pre = root;
    // }
    // void flatten(TreeNode* root) {
    //     if(root == NULL)
    //         return;
    //     TreeNode* pre = NULL;
    //     recursive(root->right, pre);
    //     recursive(root->left, pre);
    //     root->right = pre;
    //     root->left = NULL;
    // }
};


class Path_Sum_112 {
public:
    bool hasPathSum(TreeNode* root, int targetSum) {
        if(!root)
            return false;
        targetSum = targetSum - root->val;
        if(root->left == NULL && root-> right == NULL)
        {
            if(targetSum == 0)
                return true;
        }
        return hasPathSum(root->left, targetSum) || hasPathSum(root->right, targetSum);
    }
};


class Sum_Root_to_Leaf_Numbers_129 {
public:
 int recurisive(TreeNode* root, int sum)
 {
        if(!root)
            return 0;
        sum = sum*10 + root->val;
        if(root->left == NULL && root-> right == NULL)
        {
                return sum;
        }
        return recurisive(root->left, sum) + recurisive(root->right, sum);


 }
    int sumNumbers(TreeNode* root) {
        return recurisive(root, 0);
    }
};


class Binary_Tree_Maximum_Path_Sum_124 {
public:
    int max_path = INT_MIN;
    int recursive(TreeNode* root) {
        if(root == NULL)
            return 0;
        int get_max_left = max(0,recursive(root->left));
        int get_max_right = max(0,recursive(root->right));
        max_path = max(get_max_left + get_max_right + root->val,max_path);
        int return_max = max(get_max_left, get_max_right);
        return max(return_max+root->val, 0);
    }
    int maxPathSum(TreeNode* root) 
    {
        recursive(root);
        return max_path;
    }
};



class Binary_Search_Tree_Iterator_173 {
public:
    stack<TreeNode*> pre_stack;
    TreeNode* Iterator_node = NULL;
    Binary_Search_Tree_Iterator_173(TreeNode* root) {
        TreeNode* temp = root;
        if(root)
        {
            while(temp)
            {
                pre_stack.push(temp);
                temp = temp->left;
            }
        }
    }
    
    int next() {
        TreeNode* target_node = pre_stack.top();
        pre_stack.pop();
        int result = target_node->val;
        TreeNode* find_next = target_node->right;
        while(find_next)
        {
            pre_stack.push(find_next);
            find_next = find_next->left;
        }
        return result;
    }
    
    bool hasNext() {
        if(pre_stack.size() != 0)
            return true;
        return false;
    }
};

class Count_Complete_Tree_Nodes_222 {
public:
int depth = 1;
int resursive(TreeNode* root, int num)
{
    if(!root)
        return 0;
    if(root->left == NULL && root->right == NULL)
        return num;
    else 
        return max(resursive(root->left,2*num), resursive(root->right,2*num+1)); 
}
    int countNodes(TreeNode* root) {
        return resursive(root,1);
    }
};


class Lowest_Common_Ancestor_of_a_Binary_Tree_236 {
bool recursive(TreeNode* root, vector<TreeNode*> &path, TreeNode* target)
{
    if(!root)
        return false;
    path.push_back(root);
    if(root == target)
        return true;
    if(!recursive(root->left, path,target) && !recursive(root->right, path,target))
    {
        path.pop_back();
        return false;
    }
    return true;
}
public:
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        vector<TreeNode*> p_path;
        vector<TreeNode*> q_path;
        recursive(root,p_path,p);
        recursive(root,q_path,q);
        TreeNode* same_node;
        int find_time = min(p_path.size(),q_path.size());
        for(int i = 0; i < find_time; i++)
        {
            if(p_path[i] == q_path[i])
                same_node = p_path[i];
            else
                break;
        }
        return same_node;
    }
};

