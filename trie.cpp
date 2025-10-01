#include "trie.h"

// TrieNode implementation
TrieNode::TrieNode() : isEndOfWord(false), fullName(nullptr) {
    for (int i = 0; i < 128; i++) {
        children[i] = nullptr;
    }
}

TrieNode::~TrieNode() {
    if (fullName) {
        delete fullName;
    }
}

// Trie implementation
Trie::Trie() {
    root = new TrieNode();
}

Trie::~Trie() {
    deleteNode(root);
}

void Trie::deleteNode(TrieNode* node) {
    if (!node) return;
    
    for (int i = 0; i < 128; i++) {
        if (node->children[i]) {
            deleteNode(node->children[i]);
        }
    }
    delete node;
}

int Trie::charToIndex(char c) const {
    // Handle characters: a-z (0-25), A-Z (26-51), space (52), 0-9 (53-62)
    // apostrophe (63), hyphen (64), others map to 65
    if (c >= 'a' && c <= 'z') return c - 'a';
    if (c >= 'A' && c <= 'Z') return c - 'A' + 26;
    if (c == ' ') return 52;
    if (c >= '0' && c <= '9') return c - '0' + 53;
    if (c == '\'') return 63;
    if (c == '-') return 64;
    return 65; // For any other character
}

void Trie::insert(const MyString& name) {
    if (name.empty()) return;
    
    TrieNode* current = root;
    const char* nameStr = name.c_str();
    
    // Insert character by character
    for (size_t i = 0; i < name.size(); i++) {
        char c = nameStr[i];
        int index = charToIndex(c);
        
        if (index >= 0 && index < 128) {
            if (!current->children[index]) {
                current->children[index] = new TrieNode();
            }
            current = current->children[index];
        }
    }
    
    current->isEndOfWord = true;
    if (current->fullName) {
        delete current->fullName;
    }
    current->fullName = new MyString(name);
}

bool Trie::search(const MyString& name) const {
    if (name.empty()) return false;
    
    TrieNode* current = root;
    const char* nameStr = name.c_str();
    
    for (size_t i = 0; i < name.size(); i++) {
        char c = nameStr[i];
        int index = charToIndex(c);
        
        if (index < 0 || index >= 128 || !current->children[index]) {
            return false;
        }
        current = current->children[index];
    }
    
    return current && current->isEndOfWord;
}

void Trie::remove(const MyString& name) {
    // For simplicity, we'll mark as not end of word rather than actually removing nodes
    if (name.empty()) return;
    
    TrieNode* current = root;
    const char* nameStr = name.c_str();
    
    for (size_t i = 0; i < name.size(); i++) {
        char c = nameStr[i];
        int index = charToIndex(c);
        
        if (index < 0 || index >= 128 || !current->children[index]) {
            return;
        }
        current = current->children[index];
    }
    
    if (current && current->isEndOfWord) {
        current->isEndOfWord = false;
        if (current->fullName) {
            delete current->fullName;
            current->fullName = nullptr;
        }
    }
}

void Trie::collectWords(TrieNode* node, MyString* result, int& index, int maxCount) const {
    if (!node || index >= maxCount) return;
    
    if (node->isEndOfWord && node->fullName) {
        result[index] = *(node->fullName);
        index++;
    }
    
    for (int i = 0; i < 128 && index < maxCount; i++) {
        if (node->children[i]) {
            collectWords(node->children[i], result, index, maxCount);
        }
    }
}

MyString* Trie::getAllNamesSorted(int& count) const {
    // First pass: count total words
    count = 0;
    int tempCount = 0;
    MyString* tempResult = new MyString[1000]; // Temporary large array
    collectWords(root, tempResult, tempCount, 1000);
    count = tempCount;
    
    if (count == 0) {
        delete[] tempResult;
        return nullptr;
    }
    
    // Create properly sized result array
    MyString* result = new MyString[count];
    for (int i = 0; i < count; i++) {
        result[i] = tempResult[i];
    }
    
    delete[] tempResult;
    return result;
}

void Trie::clear() {
    deleteNode(root);
    root = new TrieNode();
}

bool Trie::isEmpty() const {
    if (!root) return true;
    
    for (int i = 0; i < 128; i++) {
        if (root->children[i]) {
            return false;
        }
    }
    return true;
}