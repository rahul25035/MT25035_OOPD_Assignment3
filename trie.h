#ifndef TRIE_H
#define TRIE_H

#include "utils.h"

// Trie node for storing names
struct TrieNode {
    TrieNode* children[128]; // Extended to handle more characters
    bool isEndOfWord;
    MyString* fullName; // Store complete name at end nodes
    
    TrieNode();
    ~TrieNode();
};

// Trie class for name-based sorting
class Trie {
private:
    TrieNode* root;
    
    void deleteNode(TrieNode* node);
    void collectWords(TrieNode* node, MyString* result, int& index, int maxCount) const;
    int charToIndex(char c) const; // Convert character to array index
    
public:
    Trie();
    ~Trie();
    
    void insert(const MyString& name);
    bool search(const MyString& name) const;
    void remove(const MyString& name);
    
    // Get all names in sorted order
    MyString* getAllNamesSorted(int& count) const;
    void clear();
    bool isEmpty() const;
};

#endif