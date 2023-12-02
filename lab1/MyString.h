#ifndef MYSTRING_H
#define MYSTRING_H

#include "Types.h"

class MyString
{
private:
    char *_data;
    size_t _length;
    size_t _capacity;
    int compare(const MyString &rhs) const;

public:
    /* Constructors */

    MyString();
    MyString(const char *str);
    MyString(initializer_list<char> charList);
    MyString(const string &str);
    MyString(const char *str, size_t count);
    MyString(size_t count, char ch);
    MyString(const MyString &other);
    ~MyString();

    /* Operators */

    const char *c_str() const;
    const char *data() const;
    size_t length() const;
    size_t size() const;
    bool empty() const;
    size_t capacity() const;
    void shrink_to_fit();
    void clear();

    MyString &operator+=(const MyString &rhs);
    MyString &operator+=(const char *rhs);
    MyString &operator+=(const string &rhs);

    MyString &operator=(const char *rhs);
    MyString &operator=(const string &rhs);
    MyString &operator=(const char rhs);

    bool operator==(const MyString &rhs) const;
    bool operator!=(const MyString &rhs) const;
    bool operator<(const MyString &rhs) const;
    bool operator<=(const MyString &rhs) const;
    bool operator>(const MyString &rhs) const;
    bool operator>=(const MyString &rhs) const;

    char &operator[](size_t index);

    friend ostream &operator<<(ostream &os, const MyString &str);
    friend istream &operator>>(istream &is, MyString &str);

    /* Insert */
    void insert(size_t index, size_t count, char ch);
};

MyString operator+(const MyString &lhs, const MyString &rhs);
MyString operator+(const MyString &lhs, const char *rhs);
MyString operator+(const MyString &lhs, const string &rhs);

#endif // MYSTRING_H
