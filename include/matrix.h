#pragma once
#include "head.h"
//Rotate Image
//https://leetcode.com/problems/rotate-image/solutions/18872/a-common-method-to-rotate-the-image/?envType=study-plan-v2&envId=top-interview-150

class Valid_Sudoku_36 {
public:
    bool isValidSudoku(vector<vector<char>>& board) {
        unordered_set<char> rows[9];
        unordered_set<char> cols[9];
        unordered_set<char> boxes[9];
        int row = board.size();
        int col = board[0].size();
        for(int i = 0; i < row;i++)
        {
            for(int j = 0; j< col; j++)
            {
                char test_num = board[i][j];
                if(test_num == '.')
                    continue;
                if(!rows[i].count(test_num) && !cols[j].count(test_num) && !boxes[3*(i/3)+j/3].count(test_num))
                {
                    rows[i].insert(test_num);
                    cols[j].insert(test_num);
                    boxes[3*(i/3)+j/3].insert(test_num);
                }
                else
                    return false;
            }
        }
         return true;
    }
};


class Spiral_Matrix_54 {
public:
    vector<int> spiralOrder(vector<vector<int>>& matrix) {   //1,2,3,4
        int row = matrix[0].size();
        int col = matrix.size();
        int total = row*col;
        int direction = 0;
        int i = 0;
        int j = 0;
        vector<int> result;
        while(total != 1)
        {
            switch(direction)
            {
                case 0:
                {
                    while(matrix.at(i).at(j) != INT_MAX)
                    {
                        if(j+1 >= row || matrix[i][j+1] == INT_MAX)
                        {
                            direction = (direction+1)%4;
                            break;
                        }
                        result.push_back(matrix[i][j]);
                        total--;
                        matrix[i][j] = INT_MAX;
                        ++j;
                    }
                } 
                case 1:
                {
                    while(matrix[i][j] != INT_MAX)
                    {
                        if(i+1 >= col || matrix[i+1][j] == INT_MAX)
                        {
                            direction = (direction+1)%4;
                            break;
                        }
                        result.push_back(matrix[i][j]);
                        total--;
                        matrix[i][j] = INT_MAX;
                        ++i;
                    }
                } 
                case 2:
                {
                    while(matrix[i][j] != INT_MAX)
                    {
                        if(j-1 < 0 || matrix[i][j-1] == INT_MAX)
                        {
                            direction = (direction+1)%4;
                            break;
                        }
                        result.push_back(matrix[i][j]);
                        total--;
                        matrix[i][j] = INT_MAX;
                        --j;
                    }               
                } 
                case 3:
                {
                    while(matrix[i][j] != INT_MAX)
                    {
                        if(i-1 < 0 || matrix[i-1][j] == INT_MAX)
                        {
                            direction = (direction+1)%4;
                            break;
                        }
                        result.push_back(matrix[i][j]);
                        total--;
                        matrix[i][j] = INT_MAX;
                        --i;
                    }         
                } 
            }
        }
        result.push_back(matrix[i][j]);
        return result;
    }
};

class Rotate_Image_48
{
public:
    void rotate(vector<vector<int>>& matrix) {
        reverse(matrix.begin(),matrix.end());
        for(int i = 0;i<matrix.size();i++)
            for(int j = i+1;j< matrix[0].size();j++)
            {
                swap(matrix[i][j],matrix[j][i]);
            }
    }
};

class Set_Matrix_Zeroes_73 {
public:
    void setZeroes(vector<vector<int>>& matrix) {
        unordered_set<int> row;
        unordered_set<int> col;
        for(int i = 0;i<matrix.size();i++)
            for(int j = 0;j< matrix[i].size();j++)
            {
                if(matrix[i][j] == 0)
                {
                    row.insert(i);
                    col.insert(j);
                }
            }
        for(int i = 0;i<matrix.size();i++)
            for(int j = 0;j< matrix[i].size();j++)
            {
                if((row.count(i) | col.count(j)) != 0)
                    matrix[i][j] = 0;
            }
    }
};


class Game_of_Life_289 {
public:
      void gameOfLife(vector<vector<int>>& board) {
        int row = board.size();
        int col = board[0].size();
        for(int i = 0;i<row;i++)
            for(int j = 0;j< col;j++)
            {
                int count = 0;
                for(int k = max(i-1,0);k < min(i+2,row);k++)
                {
                    for(int l = max(j-1,0);l < min(j+2,col);l++)
                    {
                        count += board[k][l] & 1;
                        cout << count << endl;
                        //if(board[k][l] & 1)
                            //count++;
                    }
                }
                cout <<"result: "<< count << endl;
                //if(((count == 2 || count == 3) && board[i][j] == 1) || (count == 3 && board[i][j] == 0) )
                  //  board[i][j] |= 2;
                if (count == 3 || count - board[i][j] == 3)
                board[i][j] |= 2;
            }

        for(int i = 0;i<row;i++)
            for(int j = 0;j< col;j++)
                board[i][j] = board[i][j] >> 1;
    }
};