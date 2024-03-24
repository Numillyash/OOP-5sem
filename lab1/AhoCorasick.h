#ifndef AHOCORASICK_H
#define AHOCORASICK_H

#include "Types.h"
#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>

struct TrieNode
{
    std::unordered_map<char, TrieNode *> children;
    TrieNode *fail;
    bool isEndOfWord;

    TrieNode() : fail(nullptr), isEndOfWord(false) {}
};

class AhoCorasick
{
private:
    TrieNode *root;

    void buildFailureFunction();
    void deleteTrie(TrieNode *node);

public:
    AhoCorasick();
    ~AhoCorasick();

    int search(const std::string &text);
    void addPattern(const std::string &pattern);
};

int AC_find(const string &str, const string &sub_str);
#endif // AHOCORASICK_H
