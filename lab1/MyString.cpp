#include "MyString.h"

#pragma region Constructors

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
    // Find the end of the input string
    size_t endOfString = 0;
    while (str[endOfString] != '\0')
    {
        ++endOfString;
    }

    // If count is greater than the length of the input string, truncate it
    if (count > endOfString)
    {
        count = endOfString;
        _capacity = count + 1;
        _length = count;
    }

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

#pragma endregion

#pragma region Operators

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
    if (_capacity != 0)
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

MyString operator+(const MyString &lhs, const char *rhs)
{
    MyString result = lhs;        // Копируем левую часть
    MyString add = MyString(rhs); // Инициализируем добавочное значение
    result += add;                // Добавляем правую часть
    return result;
}

MyString operator+(const MyString &lhs, const string &rhs)
{
    MyString result = lhs;        // Копируем левую часть
    MyString add = MyString(rhs); // Инициализируем добавочное значение
    result += add;                // Добавляем правую часть
    return result;
}

MyString &MyString::operator+=(const char *rhs)
{
    MyString add(rhs); // Инициализируем добавочное значение
    *this += add;      // Добавляем правую часть
    return *this;
}

MyString &MyString::operator+=(const string &rhs)
{
    MyString add = MyString(rhs); // Инициализируем добавочное значение
    *this += add;                 // Добавляем правую часть
    return *this;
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

MyString &MyString::operator=(const char *rhs)
{
    (*this).clear();
    (*this)._length = 0;
    while (rhs[(*this)._length] != '\0')
    {
        ++((*this)._length);
    }

    (*this)._capacity = (*this)._length + 1;
    (*this)._data = new char[(*this)._capacity];

    for (size_t i = 0; i < (*this)._capacity; ++i)
    {
        (*this)._data[i] = rhs[i];
    }
    return *this;
}

MyString &MyString::operator=(const string &rhs)
{
    (*this).clear();
    (*this)._length = (rhs).length();

    (*this)._capacity = (*this)._length + 1;
    (*this)._data = new char[(*this)._capacity];

    for (size_t i = 0; i < (*this)._capacity; ++i)
    {
        (*this)._data[i] = rhs[i];
    }
    return *this;
}

MyString &MyString::operator=(const char rhs)
{
    (*this).clear();
    *this += MyString(1, rhs);
    return *this;
}

char &MyString::operator[](size_t index)
{
    if (index < _length)
    {
        return _data[index];
    }
    else
    {
        throw std::out_of_range("Index our of range");
        return _data[0];
    }
}

int MyString::compare(const MyString &rhs) const
{
    if ((*this).length() < rhs.length())
    {
        return -1;
    }
    else if ((*this).length() > rhs.length())
    {
        return 1;
    }
    size_t minLen = std::min((*this).length(), rhs.length());
    for (size_t i = 0; i < minLen; ++i)
    {
        if ((*this).data()[i] < rhs.data()[i])
        {
            return -1;
        }
        else if ((*this).data()[i] > rhs.data()[i])
        {
            return 1;
        }
    }
    return 0;
}

bool MyString::operator==(const MyString &rhs) const
{
    return (*this).compare(rhs) == 0 ? true : false;
}

bool MyString::operator!=(const MyString &rhs) const
{
    return (*this).compare(rhs) != 0 ? true : false;
}

bool MyString::operator<(const MyString &rhs) const
{
    return (*this).compare(rhs) < 0 ? true : false;
}

bool MyString::operator<=(const MyString &rhs) const
{
    return (*this).compare(rhs) <= 0 ? true : false;
}

bool MyString::operator>(const MyString &rhs) const
{
    return (*this).compare(rhs) > 0 ? true : false;
}

bool MyString::operator>=(const MyString &rhs) const
{
    return (*this).compare(rhs) >= 0 ? true : false;
}

std::ostream &operator<<(std::ostream &os, const MyString &str)
{
    if (str.empty())
        return os << "";
    return os << str.c_str();
}

istream &operator>>(istream &is, MyString &str)
{
    const size_t bufferSize = 256;
    char buffer[bufferSize];

    is.getline(buffer, bufferSize);
    (str).clear();
    str += MyString(buffer);

    return is;
}

#pragma endregion

#pragma region Insert
// Реализация метода insert
void MyString::insert(size_t index, size_t count, char ch)
{
    if (index > _length)
    {
        throw std::out_of_range("Index out of range");
    }
    size_t newLength = _length + count;
    if (newLength >= _capacity)
    {
        // Если не хватает места, увеличиваем capacity
        char *newData = new char[newLength + 1];
        for (size_t i = 0; i < index; ++i)
        {
            newData[i] = _data[i];
        }
        for (size_t i = 0; i < count; ++i)
        {
            newData[index + i] = ch;
        }
        for (size_t i = index; i <= _length; ++i)
        {
            newData[count + i] = _data[i];
        }
        delete[] _data;
        _data = newData;
        _capacity = newLength + 1;
    }
    else
    {
        // Если места достаточно, просто сдвигаем символы
        for (size_t i = _length + count; i > index + count; --i)
        {
            _data[i - 1] = _data[i - 1 - count];
        }
        for (size_t i = 0; i < count; ++i)
        {
            _data[index + i] = ch;
        }
    }
    _length = newLength;
    _data[_length] = '\0';
}

void MyString::insert(size_t index, const char *str)
{
    if (index > _length)
    {
        throw std::out_of_range("Index out of range");
    }

    size_t strLength = std::strlen(str);
    for (size_t i = 0; i < strLength; ++i)
    {
        insert(index + i, 1, str[i]);
    }
}

void MyString::insert(size_t index, const char *str, size_t count)
{
    if (index > _length)
    {
        throw std::out_of_range("Index out of range");
    }

    size_t strLength = std::strlen(str);
    if (count > strLength)
    {
        throw std::out_of_range("Index out of range");
    }

    for (size_t i = 0; i < count; ++i)
    {
        insert(index + i, 1, str[i]);
    }
}

void MyString::insert(size_t index, const std::string &str)
{
    // Вставляем содержимое std::string в указанную позицию
    insert(index, str.c_str());
}

void MyString::insert(size_t index, const std::string &str, size_t count)
{
    insert(index, str.c_str(), count);
}

#pragma endregion

#pragma region Erase
void MyString::erase(size_t index, size_t count)
{
    if (index >= _length)
    {
        throw std::out_of_range("Index out of range");
    }

    // Ограничиваем значение count, чтобы не выйти за пределы строки
    count = std::min(count, _length - index);

    // Сдвигаем символы влево, чтобы удалить count символов
    for (size_t i = index; i < _length - count; ++i)
    {
        _data[i] = _data[i + count];
    }

    _length -= count;
    _data[_length] = '\0';
}
#pragma endregion

#pragma region Append
void MyString::append(size_t count, char ch)
{
    MyString add(count, ch); // Создаем строку с добавочными символами
    *this += add;            // Добавляем содержимое созданной строки
    delete &add;
}
void MyString::append(const char *str)
{
    *this += str;
}
void MyString::append(const char *str, size_t index, size_t count)
{
    size_t strLength = strlen(str);

    // Проверяем, не выходит ли index за пределы строки
    if (index >= strLength || index + count > strLength)
    {
        throw std::out_of_range("Index out of range");
    }

    MyString substring(str, index + count);
    substring.erase(0, index);
    // Добавляем подстроку к текущей строке
    *this += substring;
    delete &substring;
}
void MyString::append(const std::string &str)
{
    *this += str.c_str();
}
void MyString::append(const std::string &str, size_t index, size_t count)
{
    (*this).append(str.c_str(), index, count);
}
#pragma endregion

#pragma region Replace
void MyString::replace(size_t index, size_t count, const char *str)
{
    // Удаляем указанное количество символов начиная с указанной позиции
    erase(index, count);

    // Вставляем новую строку в освободившееся место
    insert(index, str);
}

void MyString::replace(size_t index, size_t count, const std::string &str)
{
    // Удаляем указанное количество символов начиная с указанной позиции
    erase(index, count);

    // Вставляем новую строку в освободившееся место
    insert(index, str.c_str());
}
#pragma endregion

#pragma region Substr
MyString MyString::substr(size_t index) const
{
    // Проверяем, не выходит ли index за пределы строки
    if (index >= _length)
    {
        throw std::out_of_range("Index out of range");
    }

    // Создаем новую строку для подстроки
    MyString result = MyString(*this);
    result.erase(0, index);
    result.shrink_to_fit();
    return result;
}

MyString MyString::substr(size_t index, size_t count) const
{
    // Проверяем, не выходит ли index за пределы строки
    if (index >= _length)
    {
        throw std::out_of_range("Index out of range");
    }

    // Создаем новую строку для подстроки
    MyString result = MyString(*this);
    result.erase(0, index);
    result.erase(count, result.length() - count);
    result.shrink_to_fit();
    return result;
}
#pragma endregion

#pragma region Find
size_t MyString::find(const char *str) const
{
    return find(str, 0);
}

size_t MyString::find(const char *str, size_t index) const
{
    if (index >= _length)
    {
        return npos; // Возвращаем константу npos, если index выходит за пределы строки
    }

    size_t strLen = strlen(str);

    for (size_t i = index; i <= _length - strLen; ++i)
    {
        size_t j;
        for (j = 0; j < strLen; ++j)
        {
            if (_data[i + j] != str[j])
            {
                break;
            }
        }

        if (j == strLen)
        {
            return i; // Нашли вхождение
        }
    }

    return npos; // Не найдено
}

size_t MyString::find(const std::string &str) const
{
    return find(str.c_str(), 0);
}

size_t MyString::find(const std::string &str, size_t index) const
{
    return find(str.c_str(), index);
}
#pragma endregion

#pragma region Additional
MyString::MyString(MyString &&other) noexcept
    : _data(other._data), _length(other._length), _capacity(other._capacity)
{
    // Steal the resources from 'other'
    other._data = nullptr;
    other._length = 0;
    other._capacity = 0;
}

MyString::MyString(int value)
{
    // Рассчитываем длину строки, необходимую для представления числа
    int temp = value;
    _data = new char[1];
    _length = 0;
    _capacity = 1;
    _data[0] = '\0';

    if (temp < 0)
    {
        temp = -temp;
        insert(0, 1, '-');
    }
    if (temp == 0)
        insert(0, 1, '0');
    while (temp != 0)
    {
        if (value < 0)
            insert(1, 1, '0' + temp % 10);
        else
            insert(0, 1, '0' + temp % 10);
        temp /= 10;
    }
}
MyString::MyString(float value)
{
    // Используем snprintf для преобразования значения типа float в строку
    int written = snprintf(nullptr, 0, "%f", value);
    _capacity = static_cast<size_t>(written) + 1; // +1 для '\0'
    _data = new char[_capacity];
    snprintf(_data, _capacity, "%f", value);
    _length = strlen(_data);
}
char MyString::at(size_t index)
{
    if (index >= _length)
    {
        throw std::out_of_range("Index out of range");
    }
    return _data[index];
}
MyString &MyString::operator=(MyString &&rhs) noexcept
{
    if (this != &rhs)
    {
        // Очищаем текущие ресурсы
        delete[] _data;

        // Перемещаем ресурсы из rhs в текущий объект
        _data = rhs._data;
        _length = rhs._length;
        _capacity = rhs._capacity;

        // Обнуляем rhs
        rhs._data = nullptr;
        rhs._length = 0;
        rhs._capacity = 0;
    }
    return *this;
}

std::ifstream &operator>>(std::ifstream &ifs, MyString &str)
{
    operator>>((std::istream &)ifs, str);
    return ifs;
}

int containsLetters(const char *cstr)
{
    for (int i = 0; i < strlen(cstr); i++)
    {
        if ((cstr[i] > '9' || cstr[i] < '0') && cstr[i] != '-' && cstr[i] != '.')
        {
            return 0;
        }
    }

    return 1;
}

static long str2subrange(
    const char *s, char **endptr, int base,
    long min, long max)
{
    long y = strtol(s, endptr, base);
    if (y > max)
    {
        errno = ERANGE;
        return max;
    }

    if (y < min)
    {
        errno = ERANGE;
        return min;
    }

    return y;
}

int str2i(const char *s, char **endptr, int base)
{
#if INT_MAX == LONG_MAX && INT_MIN == LONG_MIN
    return (int)strtol(s, endptr, base);
#else
    return (int)str2subrange(s, endptr, base, INT_MIN, INT_MAX);
#endif
}

short str2short(const char *s, char **endptr, int base)
{
    return (short)str2subrange(s, endptr, base, SHRT_MIN, SHRT_MAX);
}

signed char str2schar(const char *s, char **endptr, int base)
{
    return (signed char)str2subrange(s, endptr, base, SCHAR_MIN, SCHAR_MAX);
}

int16_t str2int16(const char *s, char **endptr, int base)
{
    return (int16_t)str2subrange(s, endptr, base, INT16_MIN, INT16_MAX);
}

short MyString::to_short() const
{
    const char *cstr = this->c_str();
    char *pEnd;

    if (!containsLetters(cstr))
    {
        throw std::logic_error("invalid string, cannot convert");
        return 0;
    }

    long result = str2schar(cstr, &pEnd, 10);

    if ((result == SHRT_MAX || result == SHRT_MIN) && errno == ERANGE)
    {
        throw std::overflow_error("the value read is out of the range of representable values by a long");
        return 0;
    }

    return result;
}

char MyString::to_char() const
{
    const char *cstr = this->c_str();
    char *pEnd;

    if (!containsLetters(cstr))
    {
        throw std::logic_error("invalid string, cannot convert");
        return 0;
    }

    long result = str2schar(cstr, &pEnd, 10);

    if ((result == SCHAR_MAX || result == SCHAR_MIN) && errno == ERANGE)
    {
        throw std::overflow_error("the value read is out of the range of representable values by a long");
        return 0;
    }

    return result;
}

int MyString::to_int() const
{
    if (empty())
    {
        throw std::invalid_argument("Empty string cannot be converted to int");
    }

    const char *cstr = this->c_str();
    char *pEnd;

    if (!containsLetters(cstr))
    {
        throw std::invalid_argument("invalid string, cannot convert");
        return 0;
    }

    long result = str2i(cstr, &pEnd, 10);

    if ((result == INT_MAX || result == INT_MIN) && errno == ERANGE)
    {
        throw std::out_of_range("the value read is out of the range of representable values by a long");
        return 0;
    }

    return result;
}

long MyString::to_long() const
{
    const char *cstr = this->c_str();
    char *pEnd;

    if (!containsLetters(cstr))
    {
        throw std::logic_error("invalid string, cannot convert");
        return 0;
    }

    long result = strtol(cstr, &pEnd, 10);

    if ((result == LONG_MAX || result == LONG_MIN) && errno == ERANGE)
    {
        throw std::overflow_error("the value read is out of the range of representable values by a long");
        return 0;
    }

    return result;
}

float MyString::to_float() const
{
    if (empty())
    {
        throw std::invalid_argument("Empty string cannot be converted to int");
    }
    const char *cstr = this->c_str();
    if (!containsLetters(cstr))
    {
        throw std::invalid_argument("invalid string, cannot convert");
        return 0;
    }
    return (float)atof(cstr);
}

double MyString::to_double() const
{
    const char *cstr = this->c_str();
    return atof(cstr);
}

size_t MyString::find_aho(const std::string &str) const
{
    return AC_find(this->c_str(), str.c_str());
}
#pragma endregion