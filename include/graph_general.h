#pragma once
#include "head.h"


class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};


class Number_of_Islands_200 {
public:
    int numIslands(vector<vector<char>>& grid) {
        int result= 0;
        int row = grid.size();
        int col = grid[0].size();
        for(int i = 0;i<row;i++)
            for(int j = 0;j<col;j++)
            {
                if(grid[i][j] == '1')
                {   
                    stack<pair<int,int>> find_land;
                    find_land.push({i,j});
                    grid[i][j] = '0';
                    while(!find_land.empty())
                    {
                        pair<int, int> temp = find_land.top();
                        find_land.pop();
                        if(temp.first > 0)
                        {
                            if(grid[temp.first-1][temp.second] == '1')
                            {
                                grid[temp.first-1][temp.second] = '0';
                                find_land.push({temp.first-1,temp.second});
                            }
                        }
                        if(temp.first < row - 1)
                        {
                            if(grid[temp.first+1][temp.second] == '1')
                            {
                                grid[temp.first+1][temp.second] = '0';
                                find_land.push({temp.first+1,temp.second});
                            }
                        }
                        if(temp.second < col - 1)
                        {
                            if(grid[temp.first][temp.second+1] == '1')
                            {
                                grid[temp.first][temp.second+1] = '0';
                                find_land.push({temp.first,temp.second+1});
                            }
                        }
                        if(temp.second > 0)
                        {
                            if(grid[temp.first][temp.second-1] == '1')
                            {
                                grid[temp.first][temp.second-1] = '0';
                                find_land.push({temp.first,temp.second-1});
                            }
                        }
                    }
                    result++; 
                }
            }
        return result;
    }
};


class Surrounded_Regions_130 {
public:
void DFS(vector<vector<char>>& board,int row_index,int col_index,int row,int col)
{
    if(row_index < 0 || col_index < 0 || row_index >= row || col_index >= col)
        return;
    if(board[row_index][col_index] != 'O')
        return;
        board[row_index][col_index] = '#';
    DFS(board, row_index-1,col_index,row,col);
    DFS(board, row_index,col_index-1,row,col);
    DFS(board, row_index+1,col_index,row,col);
    DFS(board, row_index,col_index+1,row,col);    
}
public:
    void solve(vector<vector<char>>& board) {
       int result= 0;
        int row = board.size();
        int col = board[0].size();

        for(int i = 0;i<row;i++)
            DFS(board, i, 0, row, col);
        for(int j = 0;j<row;j++)
            DFS(board, j, col-1, row, col);
        for(int k = 0;k<col;k++)
            DFS(board, 0, k, row, col);
        for(int l = 0;l<col;l++)
            DFS(board, row-1, l, row, col);
        for(int i = 0;i<row;i++)
            for(int j = 0;j<col;j++)
            {
                if(board[i][j] == '#')
                    board[i][j] = 'O';
                else if(board[i][j] == 'O')
                    board[i][j] = 'X';          
            }
        return;
    }        
};






class Clone_Graph_133 {
public:
    Node* cloneGraph(Node* node) {
        if(node == NULL)
            return NULL;
        stack<Node*> keeping;
        keeping.push(node);
        unordered_map<Node*, Node*> duplicate;
        duplicate.insert({node, new Node(node->val)});

        while(!keeping.empty())
        {
            Node* temp = keeping.top();
            keeping.pop();
            for(auto &a: temp->neighbors)
            {
                if(!duplicate.count(a))
                {
                    Node* new_node = new Node(a->val);
                    duplicate[a] = new_node;
                    keeping.push(a);
                }
                duplicate[temp]->neighbors.push_back(duplicate[a]);
            }
        }
        return duplicate[node];
    }
};


class Evaluate_Division_399{        //super hard for coding
public:
unordered_map<string, double> path;
bool first = true;
bool recursive(vector<vector<string>>& equations, vector<double>& values,string front, string rear, stack<double> &path_value, double &sum)
{
    if(path.count(front) && path.count(rear))
        return true;
    string test_pre = front;
    for(int i = 0;i<equations.size();i++)
    {   
        string next;
        bool found = false;
        if(equations[i][0] == front && !path.count(equations[i][1]))
        {
            path_value.push(values[i]);
            sum *= values[i];
            next = equations[i][1];
            path[next] = values[i];
            found = true;
        }
        else if(equations[i][1] == front && !path.count(equations[i][0]))
        {
            path_value.push(1/values[i]);
            sum *= 1/values[i];
            next = equations[i][0];
            path[next] = values[i];
            found = true;            
        }
            if(found)
            {
                if(next == rear)
                    return true;

                if(recursive(equations,values,next,rear,path_value,sum))
                    return true;
                else
                    {
                       sum /= path_value.top();
                       path_value.pop(); 
                    }
            }
    }
    return false;
}
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        vector<double> result;
        for(auto &ask: queries)
        {
            stack<double> path_value;
            double sum = 1;
            path_value.push(1);
            for(auto &a: equations)
            {
                if(a[0] == ask[0] || a[1] == ask[0])
                    path[ask[0]] = 1;
            }
            if(recursive(equations,values,ask[0],ask[1],path_value,sum))
            {
                result.push_back(sum); 
            }
            else
                result.push_back(-1);
            path.clear();
        }
        return result;
    }
};


class Course_Schedule_207 {
public:
    //dfs method
    // unordered_set<int> mapping;
    // vector<vector<int>> graph;
    
    // bool detect_cycle(vector<vector<int>> &graph, unordered_set<int> &mapping,vector<bool> &mark, int now_node)
    // {
    //     mark[now_node] = true;
    //     mapping.insert(now_node);
    //     for(int i = 0;i<graph[now_node].size();i++)
    //     {
    //         if(mapping.count(graph[now_node][i]) != 0)
    //         {
    //             return true;
    //         }
    //         if(mark[graph[now_node][i]] == true)
    //             continue;
    //         if(detect_cycle(graph, mapping, mark, graph[now_node][i]))
    //             return true;
    //     }
    //     mapping.erase(now_node);
    //     return false;
    // }
    // bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
    //     graph.assign(numCourses, vector<int>());
    //     for(auto &a: prerequisites)
    //     {
    //         graph[a[1]].push_back(a[0]);
    //     }
    //     vector<bool> mark(numCourses,false);
    //     for(int i = 0;i<numCourses;i++)
    //     {
    //         if(mark[i] == false)
    //         {
    //             if(detect_cycle(graph, mapping, mark, i))
    //                 return false;
    //         }
    //     }
    //     return true;
    // }

    //bfs method
    public:
    bool canFinish(int n, vector<vector<int>>& prerequisites) {
        vector<vector<int>> G(n);
        vector<int> degree(n, 0), bfs;
        for (auto& e : prerequisites)
            G[e[1]].push_back(e[0]), degree[e[0]]++;
        for (int i = 0; i < n; ++i) if (!degree[i]) bfs.push_back(i);
        for (int i = 0; i < bfs.size(); ++i)
            for (int j: G[bfs[i]])
                if (--degree[j] == 0) bfs.push_back(j);
        return bfs.size() == n;
    }
};



class SCourse_Schedule_II_210 {
public:
    unordered_set<int> mapping;
    vector<vector<int>> graph;
    bool detect_cycle(vector<vector<int>> &graph, unordered_set<int> &mapping,vector<bool> &mark, int now_node,stack<int> &path)
    {
        mark[now_node] = true;
        mapping.insert(now_node);
        for(int i = 0;i<graph[now_node].size();i++)
        {
            if(mapping.count(graph[now_node][i]) != 0)
            {
                return true;
            }
            if(mark[graph[now_node][i]] == true)
                continue;
            if(detect_cycle(graph, mapping, mark, graph[now_node][i],path))
                return true;
        }
        path.push(now_node);
        mapping.erase(now_node);
        return false;
    }
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        graph.assign(numCourses, vector<int>());
        vector<int> result;
        for(auto &a: prerequisites)
        {
            graph[a[1]].push_back(a[0]);
        }
        vector<bool> mark(numCourses,false);
        for(int i = 0;i<numCourses;i++)
        {
            if(mark[i] == false)
            {
                stack<int> path;
                if(detect_cycle(graph, mapping, mark, i,path))
                    return {};
                vector<int> temp;       //can not directly insert to the result because we need to make sure the later group might be the prerequisite to the previous group.
                while(!path.empty())
                {
                    temp.push_back(path.top());
                    path.pop();
                }
                result.insert(result.begin(),temp.begin(),temp.end());
            }
        }
        return result;
    }        
};


