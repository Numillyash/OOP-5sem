#include "MyString.h"

MyString::MyString() : _data(nullptr), _length(0), _capacity(0) {}

MyString::MyString(const char *str)
{
    _length = 0;
    while (str[_length] != '\0')
    {
        ++_length;
    }

    _capacity = _length + 1;
    _data = new char[_capacity];

    for (size_t i = 0; i < _capacity; ++i)
    {
        _data[i] = str[i];
    }
}

MyString::MyString(initializer_list<char> charList) : _length(charList.size()), _capacity(charList.size() + 1)
{
    _data = new char[_capacity];

    size_t i = 0;
    for (char c : charList)
    {
        _data[i++] = c;
    }

    _data[_length] = '\0';
}

MyString::MyString(const string &str) : _length(str.size()), _capacity(str.size() + 1)
{
    _data = new char[_capacity];

    for (size_t i = 0; i < _length; ++i)
    {
        _data[i] = str[i];
    }

    _data[_length] = '\0';
}

MyString::MyString(const char *str, size_t count) : _length(count), _capacity(count + 1)
{
    _data = new char[_capacity];
    for (size_t i = 0; i < count; ++i)
    {
        _data[i] = str[i];
    }
    _data[count] = '\0';
}

MyString::MyString(size_t count, char ch) : _length(count), _capacity(count + 1)
{
    _data = new char[_capacity];
    for (size_t i = 0; i < count; ++i)
    {
        _data[i] = ch;
    }
    _data[count] = '\0';
}

MyString::MyString(const MyString &other) : _length(other._length), _capacity(other._capacity)
{
    _data = new char[_capacity];
    for (size_t i = 0; i < _capacity; ++i)
    {
        _data[i] = other._data[i];
    }
}

MyString::~MyString()
{
    delete[] _data;
}

const char *MyString::c_str() const
{
    return _data;
}

const char *MyString::data() const
{
    return _data;
}

size_t MyString::length() const
{
    return _length;
}

size_t MyString::size() const
{
    return _length;
}

bool MyString::empty() const
{
    return _length == 0;
}

size_t MyString::capacity() const
{
    return _capacity;
}

void MyString::shrink_to_fit()
{
    char *newData = new char[_length + 1];
    for (size_t i = 0; i < _length; ++i)
    {
        newData[i] = _data[i];
    }
    newData[_length] = '\0';

    delete[] _data;
    _data = newData;
    _capacity = _length + 1;
}

void MyString::clear()
{
    delete[] _data;
    _data = nullptr;
    _length = 0;
    _capacity = 0;
}

MyString operator+(const MyString &lhs, const MyString &rhs)
{
    MyString result = lhs; // Копируем левую часть
    result += rhs;         // Добавляем правую часть
    return result;
}

MyString &MyString::operator+=(const MyString &rhs)
{
    size_t newLength = _length + rhs._length;
    if (newLength >= _capacity)
    {
        char *newData = new char[newLength + 1];
        for (size_t i = 0; i < newLength; ++i)
        {
            if (i < _length)
                newData[i] = _data[i];
            else
                newData[i] = '\0';
        }
        delete[] _data;
        _data = newData;
        _capacity = newLength + 1;
    }

    for (size_t i = 0; i < rhs._length; ++i)
    {
        _data[_length + i] = rhs._data[i];
    }

    _length = newLength;
    _data[_length] = '\0';

    return *this;
}

ostream &operator<<(ostream &os, const MyString &str)
{
    if (str.empty())
    {
        os << "";
        return os;
    }
    os << str.data();
    return os;
}
