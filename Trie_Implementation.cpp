#include<bits/stdc++.h>
using namespace std;

class Node
{
    bool flag;// flag to denote the end of a word
public:
    Node *links[26]={nullptr};// links to the next nodes for each character a-z

    Node()
    {
        flag=0;
    }

    bool contains(char ch)
    {
        return (links[ch-'a']!=NULL);
    }
    Node* get(char ch)
    {
        return links[ch-'a'];
    }

    void setEnd()
    {
        flag=1;// set the flag to true to denote the end of a word
    }

    bool getFlag()
    {
        return flag;
    }
};
class Trie {
public:
Node* root;
    Trie() {
        root=new Node();
    }
    
    void insert(string word) {
        Node* node=root;
        for(int i=0;i<word.size();i++)
        {
            if(!node->contains(word[i]))// if char not found , add a new node
            {
                node->links[word[i]-'a']=new Node();
            }
            node=node->get(word[i]);// move to the next node
        }
        node->setEnd();// set flag to true -> word end
    }
    
    bool search(string word) {
        Node* node=root;
        for(int i=0;i<word.size();i++)
        {
            if(!node->contains(word[i])) return false;// immediately return false if char not found
            node=node->get(word[i]);// move to the next node
        }
        return node->getFlag();// return flag to check if the word is present or not
    }
    
    bool startsWith(string word) {
        Node* node=root;
        for(int i=0;i<word.size();i++)
        {
            if(!node->contains(word[i])) return false;
            node=node->get(word[i]);// move to the next node
        }
        return true;
    }
};
