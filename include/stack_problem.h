#pragma once
#include "head.h"
#include <string>
class Valid_Parentheses_20 {
public:
    bool isValid(string s) {
        stack<char> mapping;
        unordered_map<char, char> match;
        match[')'] = '(';
        match['}'] = '{';
        match[']'] = '[';
        for(int i = 0;i<s.size();i++)
        {
            char temp = s[i];
            if(temp == '(' || temp == '{' || temp == '[')
            {
                mapping.push(temp);
            }
            else
            {
                if(mapping.empty() || mapping.top() != match[temp])
                {
                    return false;
                }
                else
                    mapping.pop();
            }

        }
        if(mapping.empty())
            return true;
        return false;
    }
};


class Simplify_Path_71 {                   //if the front element will be effect by the next element. we should consider use stack to solve the question.
public:
    string simplifyPath(string path) {
        stack<string> path_stack;
        string result;
        string input;
        for(int i = 0;i<path.size();i++)
        {
            char temp = path[i];
            if(temp == '/')
            {
                if(!input.empty())
                    path_stack.push(input);
                input.clear();
            }
            else 
                input.push_back(temp);
        }
        if(!input.empty())
            path_stack.push(input);
            int pop_time = 0;
        while(!path_stack.empty())
        {
            string temp_string = path_stack.top();
            path_stack.pop();
            if(temp_string == "..")
            {
                pop_time++;
            }
            else if(temp_string != ".")
            {
                if( pop_time != 0)
                {
                    pop_time--;
                    continue;
                }
                result = string(1, '/') + temp_string + result;
            }
        }
        if(result.empty())
            return "/";
        return result;
    }
};



class MinStack_155 {


public:
    vector< pair<int,int> > s;
	
    MinStack_155() { }
    
    void push(int val) {
        if(s.empty())
            s.push_back({val,val});
        else
            s.push_back({val,min(s.back().second,val)});    //keep the min value at the time when this value was insetred to the stack. Thus, we can know the min value at that time. 
    }
    
    void pop() { s.pop_back(); }
    
    int top() { return s.back().first; }
    
    int getMin() { return s.back().second; }
// public:
//     deque<int> container;
//     MinStack_155() {
        
//     }
    
//     void push(int val) {
//         container.push_front(val);
//         if(val < min_value)
//             min_value = val;
//     }
    
//     void pop() {
//         int temp = top();
//         container.pop_front();
//         if(temp == min_value)
//         {
//             min_value = INT_MAX;
//             for(int i = 0;i<container.size();i++)                 //This step could not be O(1)
//                 min_value = min(min_value, container[i]);   
//         }
//     }
    
//     int top() {
//         return container.front();
//     }
    
//     int getMin() {
//         return min_value;
//     }
//     int min_value = INT_MAX;
};


class Evaluate_Reverse_Polish_Notation_150{
public:
    int evalRPN(vector<string>& tokens) {
        stack<string> calculator;
        for(int i = 0;i<tokens.size();i++)
        {
            string temp = tokens[i];
            if(temp == "/")
            {
                int b = stoi(calculator.top());
                calculator.pop();
                int a = stoi(calculator.top());
                calculator.pop();
                calculator.push(to_string(a/b));                      
            }
            else if(temp == "+")
            {
                int b = stoi(calculator.top());
                calculator.pop();
                int a = stoi(calculator.top());
                calculator.pop();
                calculator.push(to_string(a+b));                      
            }
            else if(temp == "-")
            {
                int b = stoi(calculator.top());
                calculator.pop();
                int a = stoi(calculator.top());
                calculator.pop();
                calculator.push(to_string(a-b));                      
            }
            else if(temp == "*")
            {
                int b = stoi(calculator.top());
                calculator.pop();
                int a = stoi(calculator.top());
                calculator.pop();
                calculator.push(to_string(a*b));                      
            }
            else
                calculator.push(temp);
        }
        return stoi(calculator.top());
    }
};


class Basic_Calculator_224 {
public:
    int calculate(string s) {                  //very hard question
        int result=0; 
        int num=0, sign=1; 
        stack<int> nums, ops; 
        
        for(int i=0; i<s.size(); ++i){
            char c=s[i];
            if(c>='0' && c<='9'){
                num=10*num + c-'0'; /// For case: "23" 
            }else if(c=='+'){
                result+=num*sign; /// everytime meets an operator, sum up previous number
                num=0;
                sign=1;    /// sign is the sign of next number
            }else if(c=='-'){
                result+=num*sign; /// everytime meets an operator, sum up previous number
                num=0; 
                sign=-1; 
            }else if(c=='('){
                nums.push(result); /// ...(1+3+(..xx..)+...)... before go into cur (..xx..), record the forefront result (in this case it is 1+3 ) into nums array    
                ops.push(sign);  // record cur (..xx..) sign
                result=0;  // result is to record the total value in the cur (..xx..)
                sign=1;
            }else if(c==')' && ops.size()){ 
                result+=num*sign; /// For case: 1-(5)
                num=0;
                
                result = result*ops.top() + nums.top();  // ...(1+3+(..xx..)+...)... sum up cur (..xx..)  and the forefront result (in this case it is 1+3 )
                nums.pop();
                ops.pop();
            }
        }
        result+=num*sign; /// For the last one operation. consider the case:  1+2+3 
        return result; 
    }
    // int calculate(string s) {            //answer is wrong.
    // stack<string> test;
    //  int s_size = s.size();
    //  int left = 0;
    //  int temp_val = 0;
    //  while(left < s_size)
    //  {
    //     char temp = s[left];
    //     if(temp == ' ')         //bad design
    //     {
    //         //left++;
    //         //continue;
    //     }
    //     else if((temp - '0' >= 0) && (temp - '0' <= 9))
    //     {
    //         temp_val = temp_val*10 + (temp - '0');
    //     }
    //     else if(temp == '+')
    //     {
    //         if(temp_val)
    //         {
    //             cout << temp_val <<endl;
    //             if(!test.empty() && test.top() == "-")
    //             {
    //                 test.pop();
    //                 temp_val = -temp_val;
    //             }
    //             test.push(to_string(temp_val));
    //             temp_val = 0;
    //         }
    //     }
    //     else if(temp == '-' || temp == '(')
    //     {
    //         if(temp_val)
    //         {
    //             if(!test.empty() && test.top() == "-")
    //             {
    //                 //cout <<"-,(" << test.top();
    //                 temp_val = -temp_val;
    //                  test.pop();
    //             }
    //             test.push(to_string(temp_val));
    //             temp_val = 0;
    //         }
    //         test.push(string(1,temp));
    //     }
    //     else if(temp == ')')
    //     {
    //         if(temp_val)
    //         {
    //             if(!test.empty() && test.top() == "-")
    //             {
    //                 temp_val = -temp_val;
    //                  test.pop();
    //             }
    //             test.push(to_string(temp_val));
    //             temp_val = 0;
    //         }
    //         int sum = 0;
    //         //test.pop();
    //         while(!test.empty() && test.top() != "(")
    //         {
    //             //cout << "有近來" <<endl;
    //             sum += stoi(test.top());
    //             test.pop();
    //         }
    //         test.pop();
    //         if(!test.empty() && test.top() == "-")
    //         {
    //             test.pop();
    //             sum = -sum;
    //         }
    //         test.push(to_string(sum));
    //     }
    //     left++;
    //  }
    //  if(temp_val != 0)
    //  {
    //             if(!test.empty() && test.top() == "-")
    //             {
    //                 temp_val = -temp_val;
    //                  test.pop();
    //             }
    //  }
    // test.push(to_string(temp_val));
    //  int result = 0;
    //  cout << "final" <<endl;
    //  while(!test.empty())
    //  {
    //     cout << test.top() <<endl;
    //     result += stoi(test.top());
    //     test.pop();
    //  }   
    //  return result;
    // }
};