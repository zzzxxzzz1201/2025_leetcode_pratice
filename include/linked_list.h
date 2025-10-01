#pragma once
#include "head.h"

struct ListNode {
     int val;
     ListNode *next;
     ListNode() = default;
     ListNode(int x) : val(x), next(nullptr) {}
     ListNode(int x, ListNode *next) : val(x), next(next) {}
};


class Linked_List_Cycle_141 {
public:
        bool hasCycle(ListNode *head) {   //Floyd’s Cycle-Finding Algorithm or tortoise and the hare algorithm
	
		// making two pointers fast and slow and assignning them to head
        ListNode *fast = head;
        ListNode *slow = head;
        
		// till fast and fast-> next not reaches NULL
		// we will increment fast by 2 step and slow by 1 step
        while(fast != NULL && fast ->next != NULL)
        {
            fast = fast->next->next;
            slow = slow->next;
            
			
			// At the point if fast and slow are at same address
			// this means linked list has a cycle in it.
            if(fast == slow)
                return true;
        }
        
		// if traversal reaches to NULL this means no cycle.
        return false;
    }

    // bool hasCycle(ListNode *head) {
    //     if(head == NULL)
    //         return false;
    //     unordered_set<ListNode *> has_pass;
    //     has_pass.insert(head);
    //     while(head->next != NULL)
    //     {
    //         if(has_pass.count(head->next))
    //             return true;
    //         has_pass.insert(head->next);
    //         head = head->next;
    //     }
    //     return false;
    // }
};


/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Add_Two_Numbers_2 {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        int carry = 0;
        ListNode* result = NULL;
        ListNode* first;
        while(l1 != NULL && l2 != NULL)
        {
            if(!result)
            {
                result = new ListNode();
                first = result;
                }
            else
            {
                result->next = new ListNode();
                result = result->next;
            }

            int temp = l1->val + l2->val + carry;
            result->val = temp%10;
            carry = temp/10;
            l1 = l1->next;
            l2 = l2->next;

        }
        ListNode* remain = NULL;
        if(l1 != NULL)
            remain = l1;
        else
            remain = l2;

        while(remain != NULL)
        {
            if(!result)
                result = new ListNode();
            else
            {
                result->next = new ListNode();
                result = result->next;
            }

            int temp = remain->val + carry;
            result->val = temp%10;
            carry = temp/10;
            remain = remain->next;

        }
        if(carry == 1)
        {
            result->next = new ListNode();
            result = result->next;
            result->val = 1;
        }
        return first;
    }
};




class Merge_Two_Sorted_Lists_21 {
public:
    // ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {   //how to begin the result list is weired;
    //     if(!list1 && !list2)
    //         return NULL;
    //     ListNode* result = NULL;
    //     ListNode* front = NULL;
    //     while(list1 && list2)
    //     {
    //         if(list1->val < list2->val)
    //         {
    //             if(!result)
    //             {
    //                 result= new ListNode(list1->val);
    //                 front = result;
    //             }
    //             else
    //             {
    //                  result-> next = new ListNode(list1->val);
    //                  result = result->next;
    //             }
    //             list1 = list1->next;
    //         }
    //         else
    //         {
    //             if(!result)
    //             {
    //                 result= new ListNode(list2->val);
    //                 front = result;
    //             }
    //             else
    //             {
    //                  result-> next = new ListNode(list2->val);
    //                  result = result->next;
    //             }
    //             list2 = list2->next;
    //         }
    //     }
    //     ListNode* remain;
    //     if(list1)
    //         remain = list1;
    //     else
    //         remain = list2;

    //     while(remain)
    //     {
    //             if(!result)
    //             {
    //                 result= new ListNode(remain->val);
    //                 front = result;
    //             }
    //         else
    //         {
    //             result->next = new ListNode(remain->val);
    //             result = result->next;
    //         }
    //         remain = remain->next;
    //     }
    //     return front;
    // }



    // ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
       
	//     // if list1 happen to be NULL
	// 	// we will simply return list2.
    //     if(list1 == NULL)
    //         return list2;
		
	// 	// if list2 happen to be NULL
	// 	// we will simply return list1.
    //     if(list2 == NULL)
    //         return list1;
        
    //     ListNode * ptr = list1;                      //find the first node first and then do the iterative approach(better way)
    //     if(list1 -> val > list2 -> val)
    //     {
    //         ptr = list2;
    //         list2 = list2 -> next;
    //     }
    //     else
    //     {
    //         list1 = list1 -> next;
    //     }
    //     ListNode *curr = ptr;
        
	// 	// till one of the list doesn't reaches NULL
    //     while(list1 &&  list2)
    //     {
    //         if(list1 -> val < list2 -> val){
    //             curr->next = list1;
    //             list1 = list1 -> next;
    //         }
    //         else{
    //             curr->next = list2;
    //             list2 = list2 -> next;
    //         }
    //         curr = curr -> next;
                
    //     }
		
	// 	// adding remaining elements of bigger list.
    //     if(!list1)
    //         curr -> next = list2;
    //     else
    //         curr -> next = list1;
            
    //     return ptr;
       
    // }

        ListNode *mergeTwoLists(ListNode *l1, ListNode *l2) { // fake head;
        ListNode dummy(INT_MIN);
        ListNode *tail = &dummy;
        
        while (l1 && l2) {
            if (l1->val < l2->val) {
                tail->next = l1;
                l1 = l1->next;
            } else {
                tail->next = l2;
                l2 = l2->next;
            }
            tail = tail->next;
        }

        tail->next = l1 ? l1 : l2;
        return dummy.next;
    }
};


/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Reverse_Linked_List_II_92 {
public:
    ListNode* reverseBetween(ListNode* head, int left, int right) {

        if(right <= left)
            return head;
        ListNode* before_left = NULL;
        ListNode* right_node = NULL;
        ListNode* left_node = NULL;
        ListNode* after_right = NULL;
        
        ListNode* front = head;
        int i = 1;
        while(front)
        {
            if(i < left)
                before_left = front;
            else if(i == left)
                left_node = front;
            else if(i == right)
                right_node = front;
            else if(i > right)
            {
                after_right = front;
                break;
            }
            front = front->next;
            i++;
        }
        after_right = right_node->next;
        ListNode* pre = NULL;
        ListNode* now = left_node;
        while(left <= right)
        {
           ListNode* next_node = now->next;
           now->next = pre;
           pre = now;
           now = next_node;
           left++;
        }
        if(!before_left)
        {
             head = right_node;
        }
           
        else
            before_left->next = right_node;
        left_node->next =  after_right;
        return head;
    }
};



class Reverse_Nodes_in_k_Group_25 {
public:
    void invert(ListNode* front, int num)
    {
        ListNode* pre = NULL;
        ListNode* cur = front;
        while(num > 0)
        {
           ListNode* temp = cur->next;
           cur->next = pre;
           pre = cur;
           cur = temp;
           num--;
        }
        return;

    }
    ListNode* reverseKGroup(ListNode* head, int k) {
        if(!head || k == 1)
            return head;
        ListNode* before_left = NULL;
        ListNode* right_node = NULL;
        ListNode* left_node = NULL;
        ListNode* after_right = NULL;
        ListNode* result = head;
        ListNode* front = head;
        int i = 0;
        bool record_head = true;
        //before_left = left_node;

        while(front)
        {
            before_left = left_node;
            i = 0;
            while(front && i < k)
            {
                if(i == 0)
                    left_node = front;
                else if(i+1 == k)
                    right_node = front;
                front = front->next;
                i++;
            }
            if(i == k)
            {
                if(record_head == true)
                {
                     result = right_node;     //first_node need to decide here;
                     record_head = false;
                }
                after_right = right_node->next;
                invert(left_node, k);
                left_node->next = after_right;
                if(before_left)
                    before_left->next = right_node;
                front = after_right;
            }
        }
        return result;
    }
};


class Remove_Nth_Node_From_End_of_List_19 {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        unordered_map<int, ListNode*> mapping;
        int i = 0;
        ListNode* first = head;
        while(first)
        {
            mapping[i] = first;
            i++;
            first = first->next;
        }
        ListNode* pre =  mapping[i-n-1];
        ListNode* cur =  mapping[i-n];
        ListNode* next_node =  mapping[i-n+1];
        if(pre)
        {
            pre->next = next_node;
        }
        else
        {   
            head = next_node;
        }
        return head;
    }
};

class Remove_Duplicates_from_Sorted_List_II_82 {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        ListNode* dummy = new ListNode();
        dummy->next = head;
        ListNode* pre = dummy;
        while(head && head->next)
        {
            if(head->next->val != head->val)
            {
                pre = head;
                head = head->next;
            }
            else
            {
                int temp = head->val;
                while(head->next != NULL && head->next->val == temp)
                {
                    head = head->next;
                }
                pre->next = head->next;
                head = head->next;
            }
        }

        return dummy->next;
    }
};


class SRotate_List_61 {
public:
    ListNode* rotateRight(ListNode* head, int k) {
        if(!head)
           return NULL;
        int list_size = 0;
        ListNode* first = head;
        ListNode* pre = NULL;
        while(first)
        {
            list_size++;
            pre = first;
            first = first->next;
        }
        if(pre)
            pre->next = head;
        k = k% list_size;
        list_size -= k;
        first = head;
        while(list_size > 0)
        {
            if(list_size == 1)
            head = first;
            first = first->next;
            list_size--;
        }
        head->next = NULL;
        return first;
    }
};


class Partition_List_86 {

public:
    // void print_list(ListNode* a)
    // {
    //     while(a)
    //     {
    //         cout << a->val << ",";
    //         a = a->next;
    //     }
    //     cout << endl;
    //     cout << "----------------------" <<endl;
    // }
    ListNode* partition(ListNode* head, int x) {
        ListNode* dummy_smaller = new ListNode();
        ListNode* dummy_bigger = new ListNode();
        ListNode* keep_smaller_front = dummy_smaller;
        ListNode* keep_bigger_front = dummy_bigger;

        while(head)
        {
            if(head-> val < x)
            {
                dummy_smaller->next = head;
                dummy_smaller = dummy_smaller->next;
                cout << head->val <<endl;
            }
            else
            {
                dummy_bigger->next = head;
                dummy_bigger = dummy_bigger->next;
            }
            head = head->next;
        }
        dummy_bigger->next = NULL;
        dummy_smaller->next = keep_bigger_front->next;
        return keep_smaller_front->next;
    }
};



class LRU_Cache_146 {                    //pretty hard question. if you do not use splice to deal with the question.
public:                                  //splice can help moved list automatical repair. That mean we do not need to reconnect the trim list. 
    void print_list(list<int> &a)
    {
        for(auto &c: a)
        {
            //cout << a->val << ",";
            cout << c << ",";
        }
        cout << endl;
        cout << "----------------------" <<endl;
    }
    unordered_map<int, list<pair<int,int>>::iterator> mapping;
    list<pair<int,int> > list_array;
    int now_remain_size = 0;
    LRU_Cache_146(int capacity) {
        now_remain_size = capacity;
    }
    
    int get(int key) {
        if(!mapping.count(key))
            return -1;
        list_array.splice(list_array.begin(), list_array, mapping[key]);
        return mapping[key]->second;
    }
    
    void put(int key, int value) {
        if(!mapping.count(key))
        {
            if(now_remain_size == 0)
            {
                int temp = list_array.back().first;
                 mapping.erase(temp);
                list_array.pop_back();
            }
            else
                now_remain_size--;
                list_array.push_front({key,value});
                mapping[key] = list_array.begin();   
        }
        else
        {
            mapping[key]->second = value;
            list_array.splice(list_array.begin(), list_array, mapping[key]);
        }
        return;

    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */