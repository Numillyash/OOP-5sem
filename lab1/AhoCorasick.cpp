#include "AhoCorasick.h"

using namespace std;

AhoCorasick::AhoCorasick()
{
    root = new TrieNode();
}

AhoCorasick::~AhoCorasick()
{
    deleteTrie(root);
}

void AhoCorasick::buildFailureFunction()
{
    queue<TrieNode *> q;
    for (const auto &kvp : root->children)
    {
        kvp.second->fail = root;
        q.push(kvp.second);
    }

    while (!q.empty())
    {
        TrieNode *current = q.front();
        q.pop();

        for (const auto &kvp : current->children)
        {
            char c = kvp.first;
            TrieNode *child = kvp.second;
            q.push(child);

            TrieNode *failure = current->fail;
            while (failure != nullptr && !failure->children[c])
                failure = failure->fail;

            if (failure)
                child->fail = failure->children[c];
            else
                child->fail = root;
        }
    }
}

void AhoCorasick::deleteTrie(TrieNode *node)
{
    if (!node)
        return;
    for (auto &kvp : node->children)
        deleteTrie(kvp.second);
    delete node;
}

int AhoCorasick::search(const string &text)
{
    int count = 0;
    TrieNode *current = root;
    int index = -1;
    for (char c : text)
    {
        index++;
        while (current != nullptr && !current->children[c])
            current = current->fail;

        if (current)
            current = current->children[c];
        else
            current = root;

        TrieNode *temp = current;
        while (temp != nullptr)
        {
            if (temp->isEndOfWord)
            {
                count++;
                return index;
            }
            temp = temp->fail;
        }
    }

    return count;
}

void AhoCorasick::addPattern(const string &pattern)
{
    TrieNode *current = root;
    for (char c : pattern)
    {
        if (!current->children[c])
            current->children[c] = new TrieNode();
        current = current->children[c];
    }
    current->isEndOfWord = true;
}

int AC_find(const string &str, const string &sub_str)
{
    AhoCorasick ac;
    ac.addPattern(sub_str);
    int res = ac.search(str);
    return res == 0 ? -1 : res - sub_str.length() + 1;
}