#pragma once
#include "head.h"


class Trie_Node {
public:
    // Initialize your data structure here.
    bool is_word;
    vector<Trie_Node*> children;
    
    Trie_Node():is_word(false), children(26,NULL) {
    }
};


class Implement_Trie_Prefix_Tree_208 {
public:
    Trie_Node *root = NULL; 
    Implement_Trie_Prefix_Tree_208() {
        root = new Trie_Node();
    }
    
    void insert(string word) {
        int len = word.size();
        if(len == 0)
            return;
        Trie_Node* cur = root;
        for(int i = 0; i < len; i++)
        {
            int index = word[i]-97;
            if(cur->children[index] == NULL)
              cur->children[index] = new Trie_Node();
            cur = cur->children[index];
        }
        cur->is_word = true;
    }
    
    bool search(string word) {
        Trie_Node* cur = root;
        for(int i = 0; i < word.size(); i++)
        {
            int index = word[i]-97;
            if(cur->children[index] == NULL)
              return false;
            cur = cur->children[index];
        }
        return cur->is_word;
    }
    
    bool startsWith(string prefix) {
        Trie_Node* cur = root;
        for(int i = 0; i < prefix.size(); i++)
        {
            int index = prefix[i]-97;
            if(cur->children[index] == NULL)
              return false;
            cur = cur->children[index];
        }
        return true;
    }
};

/**
 * Your Trie object will be instantiated and called as such:
 * Trie* obj = new Trie();
 * obj->insert(word);
 * bool param_2 = obj->search(word);
 * bool param_3 = obj->startsWith(prefix);
 */



//Design_Add_and_Search_Words_Data_Structure_211
class Design_Add_and_Search_Words_Data_Structure_211 {
public:
    Trie_Node* root;
    Design_Add_and_Search_Words_Data_Structure_211():root(new Trie_Node()) {
    }
    bool search_sub(string word, Trie_Node* root)
    {
        for(int i = 0;i<word.size();i++)
        {
            if(word[i] == '.')
            {
                for(int j = 0;j<26;j++)
                {   
                    bool result = false;
                    if(root->children[j] != NULL)
                    {
                        if(i+1 == word.size() && root->children[j]->is_word == true)
                            return true;
                        //cout << word.substr(i+1) <<endl;
                       result = search_sub(word.substr(i+1),root->children[j]);
                       if(result)
                            return true;
                    }
                }
                return false;
            }
            else if(root->children[word[i]-97] == NULL)
                return false;
            root = root->children[word[i]-97];
        }
        if(root->is_word)
            return true;
        else
            return false;
    }    

    
    void addWord(string word) {
        int word_size = word.size();
        Trie_Node* cur = root;
        for(int i = 0;i<word_size;++i)
        {
            if(cur->children[word[i]-97] == NULL)
                cur->children[word[i]-97] = new Trie_Node();
            cur = cur->children[word[i]-97];
        }
        cur->is_word = true;
    }
    
    bool search(string word) {
        Trie_Node* cur = root;
        return search_sub(word, cur);
    }
};

/**
 * Your WordDictionary object will be instantiated and called as such:
 * WordDictionary* obj = new WordDictionary();
 * obj->addWord(word);
 * bool param_2 = obj->search(word);
 */

//212. Word Search II
class Word_Search_II_212 {
public:
class TrieNode2
{
    public:
    vector<TrieNode2*> children;
    string is_word;              //This prevents the need to add a character to the end of the string each time dfs iterates. 
     TrieNode2():is_word(),children(26, NULL)
     {

     }
};
void DFS(vector<vector<char>>& board,int i, int j, TrieNode2* root, vector<string>& result)
{
    char c = board[i][j];
    //cout << c <<endl;
    if( c == '#' || root->children[c-97] == NULL) //c == '#' should be at the front otherwise root->children[c-97] will be worong
        return;
    root = root->children[c-97];
    if(!root->is_word.empty())
    {
        result.push_back(root->is_word);
        root->is_word.clear();    //no need to search in resut to find duplicate
    }
        
    int row = board.size();
    int col = board[0].size();
    int next_row;
    int next_col;
    board[i][j] = '#';           //test
    if(i>0)
    {
        next_row = i - 1;
        next_col = j;
        DFS(board,next_row, next_col, root, result);      
    }
    if(i+1<row)
    {
        next_row = i + 1;
        next_col = j;
        DFS(board,next_row, next_col, root, result);
    }
    if(j>0)
    {
        next_row = i;
        next_col = j - 1;
        DFS(board,next_row, next_col, root, result);
    }
    if(j+1<col)
    {
        next_row = i;
        next_col = j + 1;
        DFS(board,next_row, next_col, root, result);
    }
    board[i][j] = c;           //test
    return;

}
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        TrieNode2 * root = new TrieNode2();
        vector<string> result;
        for(int i = 0;i<words.size();i++)
        {
            TrieNode2* cur = root;
            for(int j = 0;j<words[i].size();j++)
            {
                if(cur->children[words[i][j]-97] == NULL)
                    cur->children[words[i][j]-97] = new TrieNode2();
                cur = cur->children[words[i][j]-97];
            }
            cur->is_word = words[i];
        }

        for(int i = 0;i<board.size();i++)
        {
            for(int j = 0;j<board[i].size();j++)
            {
                DFS(board,i, j, root, result);
            }
        }
        return result;
    }
};