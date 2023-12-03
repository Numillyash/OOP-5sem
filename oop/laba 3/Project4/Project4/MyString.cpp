#define _CRT_SECURE_NO_WARNINGS

#include "mystring.hpp"
#include <iostream>
#include <cstddef>
#include <cstring>


MyString::MyString() : size_(0), capacity_(1), str_(new char[capacity_]())
{
}

MyString::MyString(char const *argStr) : MyString(argStr, strlen(argStr))
{
}

MyString::MyString(char const *argStr, size_t count) : size_(count), capacity_(count + 1), str_(new char[capacity_]())
{
    strncpy(str_, argStr, size_);
}

MyString::MyString(std::initializer_list<char> argStr) : MyString(argStr.begin(), argStr.size())
{
}

MyString::MyString(std::string const &sString) : MyString(sString.c_str(), sString.length())
{
}

MyString::MyString(size_t count, char c) : size_(count), capacity_(count + 1), str_(new char[capacity_]())
{
    memset(str_, c, count);
}

MyString::MyString(MyString const &objMyString) : MyString(objMyString.c_str(), objMyString.size())
{
}
// capacity
MyString &MyString::operator=(const MyString &other)
{
    if (this != &other)
    {
        if(capacity_ < other.capacity_)
        {
            capacity_ = other.capacity_;
            delete[] str_;
            str_ = new char[capacity_]();
        }
        size_ = other.size_;
        memset(str_, '\0', capacity_);
        strncpy(str_, other.str_, size_);
    }
    return *this;
}

MyString &MyString::operator=(const char *cString)
{
    return (*this = MyString(cString));
}

MyString &MyString::operator=(std::string const &sString)
{
    return (*this = MyString(sString));
}

MyString &MyString::operator=(char c)
{
    return (*this = MyString(1, c));
}

MyString MyString::operator+(MyString const &objMyString)
{
    MyString concatString(str_, size_ + objMyString.size_);
    strncat(concatString.str_, objMyString.str_, objMyString.size_);
    return concatString;
}

MyString MyString::operator+(char const *cString)
{
    return (*this + MyString(cString));
}

MyString MyString::operator+(std::string const &sString)
{
    return (*this + MyString(sString));
}

MyString &MyString::operator+=(char const *cString)
{
    return (*this = *this + cString);
}

MyString &MyString::operator+=(std::string const &sString)
{
    return (*this = *this + sString);
}

char &MyString::operator[](int index)
{
    return str_[index];
}

bool MyString::operator<(MyString const &other) const
{
    return (strcmp(str_, other.str_) < 0);
}
bool MyString::operator>(MyString const &other) const
{ 
    return (other < *this); 
}
bool MyString::operator>=(MyString const &other) const 
{ 
    return (!(*this < other)); 
}
bool MyString::operator<=(MyString const &other) const 
{ 
    return (!(other < *this)); 
}
bool MyString::operator==(MyString const &other) const 
{
    return (strcmp(str_, other.str_) == 0); 
}
bool MyString::operator!=(MyString const &other) const 
{ 
    return (!(*this == other)); 
}

size_t MyString::size() const 
{ 
    return size_; 
}
size_t MyString::length() const 
{ 
    return size(); 
}
size_t MyString::capacity() const 
{ 
    return capacity_; 
}
const char *MyString::c_str() const 
{ 
    return (const char *)str_; 
}
const char *MyString::data() const 
{ 
    return c_str(); 
}
bool MyString::empty() const 
{ 
    return size_ == 0; 
}

void MyString::erase(size_t index, size_t count)
{
    char *tmpString = new char[capacity_]();
    strncpy(tmpString, str_, index);
    strncat(tmpString, str_ + (count + index), size_ - count - index);
    delete[] str_;
    size_ -= count;
    str_ = tmpString;
}
// size == capacity
void MyString::shrink_to_fit()
{
    if(size_ != capacity_ - 1)
    {
        char *tmpString = new char[size_ + 1]();
        if (size_)
            strncpy(tmpString, str_, size_);
        delete[] str_;
        str_ = tmpString;
        capacity_ = size_ + 1;
    }
}

void MyString::clear()
{
    if (size_)
    {
        memset(str_, '\0', size_);
        size_ = 0;
    }
}

std::ostream &operator<<(std::ostream &out, const MyString str)
{
    out << str.str_; //" "<<str.size_<<" "<<str.capacity_;
    return out;
}

std::istream &operator>>(std::istream &in, MyString &str)
{
    char c;
    while((c = in.get()) != '\n')
        str.append(1, c);
    return in;
}
// new 
void MyString::insert(int index, int count, char c)
{
    if (capacity_ < size_ + count + 1)
        capacity_ += count;
    char *tmpString = new char[capacity_]();
    if(index)
        strncpy(tmpString, str_, index);
    memset(tmpString + index, c, count);
    strncat(tmpString + index + count, str_ + index, size_ - index);
    delete[] str_;
    size_ += count;
    str_ = tmpString;
}

void MyString::insert(int index, const char *cString)
{
    insert(index, cString, strlen(cString));
}

void MyString::insert(int index, const char *cString, int count)
{
    if (capacity_ < size_ + count + 1)
        capacity_ += count;
    char *tmpString = new char[capacity_]();
    if(index)
        strncpy(tmpString, str_, index);
    strncat(tmpString, cString, count);
    strncat(tmpString + index + count, str_ + index, size_ - index);
    delete[] str_;
    size_ += count;
    str_ = tmpString;
}

void MyString::insert(int index, std::string const &sString) 
{ 
    insert(index, sString.c_str()); 
}
void MyString::insert(int index, std::string const &sString, int count) 
{ 
    insert(index, sString.c_str(), count); 
}

void MyString::append(int count, char c) 
{ 
    insert(size_, count, c); 
}
void MyString::append(const char *cString) 
{ 
    insert(size_, cString); 
}
void MyString::append(const char *cString, int index, int count) 
{ 
    insert(size_, cString + index, count); 
}
void MyString::append(std::string const &sString) 
{ 
    insert(size_, sString.c_str()); 
}
void MyString::append(std::string const &sString, int index, int count) 
{ 
    insert(size_, sString.c_str() + index, count); 
}

void MyString::replace(int index, int count, const char *cString)
{
    erase(index, count);
    insert(index, cString);
}

void MyString::replace(int index, int count, std::string const &sString)
{
    replace(index, count, sString.c_str());
}

MyString MyString::substr(int index) const
{
    return MyString(str_ + index);
}

MyString MyString::substr(int index, int count) const
{
    return MyString(str_ + index, count);
}

int MyString::find(const char *cString) const
{
    /*char *ptrSub = std::strstr(str_, cString);
    if (ptrSub != NULL)
        return int(ptrSub - str_);
    return -1;*/
    return find(cString, 0);
}
/// index = 0
int MyString::find(const char *cString, int index) const
{
    char *ptrSub = std::strstr(str_ + index, cString);
    if (ptrSub != NULL)
        return int(ptrSub - str_);
    return -1;
}

int MyString::find(std::string const &sString) const
{
    return find(sString.c_str());
}

int MyString::find(std::string const &sString, int index) const
{
    return find(sString.c_str(), index);
}