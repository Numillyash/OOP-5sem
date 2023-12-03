#pragma once
#include <iostream>
#include <cstddef>
#include <cstring>

class MyString {
public:
    MyString();
    MyString(char const * argStr);
    MyString(char const * argStr, size_t count);
    MyString(std::initializer_list<char> argStr);
    MyString(std::string const & sString);
    MyString(size_t count, char c);
    MyString(MyString const & objMyString);
    ~MyString(){    delete[] str_;};

    MyString &operator=(const MyString &other);
    MyString &operator=(const char * cString);
    MyString &operator=(std::string const & sString);
    MyString &operator=(char c);

    MyString operator+(MyString const & objMyString);
    MyString operator+(char const * cString);
    MyString operator+(std::string const & sString);
    MyString &operator+=(char const * cString);
    MyString &operator+=(std::string const & sString);

    char &operator[] (int index);

    bool operator<(MyString const &other) const;
    bool operator==(MyString const &other) const;
    bool operator>(MyString const &other) const;
    bool operator>=(MyString const &other) const;
    bool operator<=(MyString const &other) const;
    bool operator!=(MyString const &other) const;
    
    friend std::ostream& operator<< (std::ostream &out, const MyString str);
    friend std::istream& operator>> (std::istream &in, MyString &str);
    const char * c_str() const;
    const char * data() const;
    size_t length() const;
    size_t size() const;
    bool empty() const;
    size_t capacity() const;

    void erase(size_t index, size_t count);
    void shrink_to_fit();
    void clear();

    void insert(int index, int count, char c);
    void insert(int index, const char *cString);
    void insert(int index, const char *cString, int count);
    void insert(int index, std::string const & sString);
    void insert(int index, std::string const & sString, int count);

    void append(int count, char c);
    void append(const char * cString);
    void append(const char * cString, int index, int count);
    void append(std::string const & sString);
    void append(std::string const & sString, int index, int count);

    void replace(int index, int count, const char *cString);
    void replace(int index, int count, std::string const & sString);

    MyString substr(int index) const;
    MyString substr(int index, int count) const;

    int find(const char * cString) const;
    int find(const char * cString, int index) const;
    int find(std::string const & sString) const;
    int find(std::string const & sString, int index) const;

private:
    size_t size_;
    size_t capacity_;
    char * str_;
};