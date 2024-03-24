#ifndef MYSTRING_H
#define MYSTRING_H

#include "AhoCorasick.h"
//

class MyString
{
private:
    char *_data;
    size_t _length;
    size_t _capacity;
    int compare(const MyString &rhs) const;

public:
#pragma region Constructors
    MyString();
    MyString(const char *str);
    MyString(initializer_list<char> charList);
    MyString(const string &str);
    MyString(const char *str, size_t count);
    MyString(size_t count, char ch);
    MyString(const MyString &other);
    ~MyString();
#pragma endregion

#pragma region Operators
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
#pragma endregion

#pragma region Insert
    void insert(size_t index, size_t count, char ch);
    void insert(size_t index, const char *str);
    void insert(size_t index, const char *str, size_t count);
    void insert(size_t index, const std::string &str);
    void insert(size_t index, const std::string &str, size_t count);
#pragma endregion

#pragma region Erase
    void erase(size_t index, size_t count);
#pragma endregion

#pragma region Append
    void append(size_t count, char ch);
    void append(const char *str);
    void append(const char *str, size_t index, size_t count);
    void append(const std::string &str);
    void append(const std::string &str, size_t index, size_t count);
#pragma endregion

#pragma region Replace
    void replace(size_t index, size_t count, const char *str);
    void replace(size_t index, size_t count, const std::string &str);
#pragma endregion

#pragma region Substr
    MyString substr(size_t index) const;
    MyString substr(size_t index, size_t count) const;
#pragma endregion

#pragma region Find
    // Методы для поиска подстроки
    size_t find(const char *str) const;
    size_t find(const char *str, size_t index) const;
    size_t find(const std::string &str) const;
    size_t find(const std::string &str, size_t index) const;

    // Константа, используемая для обозначения "подстрока не найдена"
    static const size_t npos = static_cast<size_t>(-1);
#pragma endregion

#pragma region Additional
    MyString(MyString &&other) noexcept;
    MyString(int value);
    MyString(float value);
    char at(size_t index);
    MyString &operator=(MyString &&rhs) noexcept;
    // friend ofstream &operator<<(ofstream &os, const MyString &str);
    friend ifstream &operator>>(ifstream &is, MyString &str);
    short to_short() const;
    char to_char() const;
    int to_int() const;
    long to_long() const;
    float to_float() const;
    double to_double() const;
    size_t find_aho(const std::string &str) const;
#pragma endregion
};

MyString operator+(const MyString &lhs, const MyString &rhs);
MyString operator+(const MyString &lhs, const char *rhs);
MyString operator+(const MyString &lhs, const string &rhs);

#endif // MYSTRING_H
