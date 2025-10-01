#pragma once
#include "head.h"

class Snakes_and_Ladders_909 {    //difficult in calculate row and col in the Boustrophedon style matrix
public:
    int getrow(int i,int n)
    {
        return n-1 - (i-1)/n;
    }
    int getcol(int i,int n)
    {
        int result = 0;
        if((i-1)%(2*n) >= n)
            result = n-1 - (i-1)%n;
        else
            result = (i-1)%(n);
        return result;
    }
    int snakesAndLadders(vector<vector<int>>& board) {

        int n = board.size();
        vector<vector<bool>> mark(n,vector<bool>(n,false));
        deque<int> bfs_stack;
        if(board[n-1][0] == -1)
        {
            bfs_stack.push_back(1);
            mark[n-1][0] = true;
        }
        else
        {
            bfs_stack.push_back(board[n-1][0]);
            mark[getrow(board[n-1][0], n)][getcol(board[n-1][0], n)] = true;
            mark[n-1][0] = true;
        }
        int movement = 0;
        while(!bfs_stack.empty())
        {
            movement++;
            int stack_size = bfs_stack.size();
            while(stack_size)
            {
                stack_size--;
                int temp = bfs_stack.front();
                bfs_stack.pop_front();
                for(int i = temp+1;i <= min(temp+6,n*n);i++)
                {
                    int index_row = getrow(i,n);
                    int index_col = getcol(i,n);
                    int next = 0;                         
                    if(board[index_row][index_col] == -1 && mark[index_row][index_col]!=true)
                    {
                        next = i;
                        bfs_stack.push_back(next);
                    }
                    else if(board[index_row][index_col] != -1 && mark[index_row][index_col]!=true)
                    {
                        next = board[index_row][index_col];
                        if(next > n*n)   //can delete
                            continue;
                        bfs_stack.push_back(next);
                    }
                    else
                        continue;
                    mark[index_row][index_col] = true;
                    if(next == n*n)
                    {
                        return movement;
                    }
                }
            }
        }
        return -1; 
    }
};

class Minimum_Genetic_Mutation_433 {
public:
    deque<string> keeping;
    unordered_set<string> path;
    int minMutation(string startGene, string endGene, vector<string>& bank) {
        keeping.push_back(startGene);
        path.insert(startGene);
        int mutation_time = -1;
        while(!keeping.empty())
        {
            mutation_time++;
            int pool_num = keeping.size();
            while(pool_num != 0)
            {
                string temp = keeping.front();
                keeping.pop_front();
                if(temp == endGene)
                    return mutation_time;
                for(int j = 0; j < bank.size(); j++ )
                {
                    int diffrent_char = 0;
                    for(int i = 0;i<8;i++)
                    {
                        if(bank[j][i] != temp[i])
                            diffrent_char++;
                    }
                    if(diffrent_char == 1)
                    {
                        if(path.count(bank[j]) == 0)
                        {
                            keeping.push_back(bank[j]);
                            path.insert(bank[j]);
                        }
                    }
                }
                pool_num--;
            }
        }
        return -1;
    }
};

class Word_Ladder_127 {
public:
	int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
		unordered_set<string> s1;
		unordered_set<string> s2;
		unordered_set<string> dict(wordList.begin(),wordList.end());
		if(!dict.count(endWord)) return 0;
		int len=beginWord.size();
		int ans=0;
		s1.insert(beginWord);
		s2.insert(endWord);
		while(!s1.empty() && !s2.empty()){
			ans++;
			if(s1.size()>s2.size()){
				swap(s1,s2);
			}
			unordered_set<string> cur;
			for(string w:s1){
				for(int i=0;i<len;i++){
					char temp=w[i];
					for(char x='a';x<='z';x++){
						w[i]=x;
						if(s2.count(w)){
							return ans+1;
						}
						if(!dict.count(w))continue;
						dict.erase(w);
						cur.insert(w);
					}
					w[i]=temp;

				}
			}

			s1=cur;

		}

		return 0;

	}
    // int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
    //     deque<string> keeping;
    //     unordered_set<string> path;
    //     keeping.push_back(beginWord);
    //     path.insert(beginWord);
    //     int mutation_time = 0;
    //     while(!keeping.empty())
    //     {
    //         mutation_time++;
    //         int pool_num = keeping.size();
    //         while(pool_num != 0)
    //         {
    //             string temp = keeping.front();
    //             keeping.pop_front();
    //             if(temp == endWord)
    //                 return mutation_time;
    //             for(int j = 0; j < wordList.size(); j++ )
    //             {
    //                 int diffrent_char = 0;
    //                 for(int i = 0;i<wordList[j].size();i++)
    //                 {
    //                     if(wordList[j][i] != temp[i])
    //                         diffrent_char++;
    //                 }
    //                 if(diffrent_char == 1)
    //                 {
    //                     if(path.count(wordList[j]) == 0)
    //                     {
    //                         keeping.push_back(wordList[j]);
    //                         path.insert(wordList[j]);
    //                     }
    //                 }
    //             }
    //             pool_num--;
    //         }
    //     }
    //     return 0;
    // } 
};