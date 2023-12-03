#define _CRT_SECURE_NO_WARNINGS
#include "MyString.h"
#include "string.h"
using namespace std;

void MyString::allocate_memory(const char* string, int length, int index)
{
	this->string_ = new char[length + 1];
	for (int i = index; i < length + index; ++i) this->string_[i - index] = string[i];
	this->string_[length] = '\0';
	capacity_ = length + 1;
}

MyString MyString::insertion(int count, int index, const char* string, int length)//сколько, куда, откуда
{
	if (this->capacity_ != 0)
	{
		if (capacity_ < strlen(this->string_) + count - length + 1)
		{
			capacity_ += count - length;
			char* array = new char[capacity_];
			strcpy(array, this->string_);
			memmove(array + index + count, string_ + index + length, capacity_ - index - count);
			memmove(array + index, string, count);
			strcpy(this->string_, array);
			delete[] array;
		}
		else
		{
			memmove(this->string_ + index + count, this->string_ + index + length, capacity_ - index - count);
			memmove(this->string_ + index, string, count);
		}
		return *this;
	}
	else
	{
		MyString object(string, count);
		*this = object;
		return *this;
	}
}

MyString::MyString(const char* string, int count)
{
	if (string == nullptr)  capacity_ = 0;
	else allocate_memory(string, count, 0);
}

MyString::MyString() : MyString(nullptr, 0) {}

MyString::MyString(const char* string) : MyString(string, strlen(string)) {}

MyString::MyString(const std::string string) : MyString(string.c_str(), string.length()) {}

MyString::MyString(const MyString& object) : MyString(object.string_, strlen(object.string_)) {}

MyString::MyString(int count, char symbol)
{
	this->string_ = new char[count + 1];
	memset(string_, symbol, count);
	string_[count] = '\0';
	capacity_ = count + 1;
}

MyString::~MyString()
{
	delete[] string_;
}

std::ostream& operator<<(std::ostream& out, const MyString& output)
{
	if (output.string_) out << output.string_;
	return out;
}

std::istream& operator>>(std::istream& is, MyString& s)
{
	s.clear();
	char buf[1000] = "";
	bool exit = false;
	char symbol;
	while (1)
	{
		for (int i = 0; i < 1000; ++i)
		{
			is.get(symbol);
			buf[i] = symbol;
			if (symbol == '\n')
			{
				exit = true;
				buf[i] = 0;
				break;
			}
		}
		buf[999] = 0;
		s.append(buf);
		if (exit)
			break;
	}
	return is;
}

MyString& MyString::operator = (const char* string)//horrro = hel
{
	if (capacity_ != 0 && strlen(string) < capacity_) allocate_memory(string, capacity_ - 1, 0);//hello = he
	else allocate_memory(string, strlen(string), 0);//he = hello
	return *this;
}

MyString& MyString::operator = (const std::string string)
{
	return *this = string.c_str();
}

MyString& MyString::operator = (const char symbol)
{
	MyString object(1, symbol);
	return *this = object.string_;
}

MyString& MyString::operator = (const MyString& object)
{
	return *this = object.string_;
}

MyString MyString::operator + (const char* string)
{
	MyString result(string_);
	result.append(string);
	return result;
}

MyString MyString::operator + (MyString& object)
{
	return *this + object.c_str();
}

MyString MyString::operator + (const std::string string)
{
	return *this + string.c_str();
}

MyString& MyString::operator += (MyString& object)
{
	return *this = *this + object;
}

MyString& MyString::operator += (const char* string)
{
	return *this = *this + string;
}

MyString& MyString::operator += (const std::string string)
{
	return *this = *this + string.c_str();
}

char MyString::operator[](const int position) const
{
	return this->string_[position];
}

bool MyString::operator == (const MyString& object) const
{
	int i = compare(object.string_);
	return (this->string_[i] == object.string_[i]) ? true : false;
}

bool MyString::operator >= (const MyString& object) const
{
	int i = compare(object.string_);
	return (this->string_[i] >= object.string_[i]) ? true : false;
}

bool MyString::operator > (const MyString& object) const
{
	int i = compare(object.string_);
	return (this->string_[i] > object.string_[i]) ? true : false;
}

bool MyString::operator <= (const MyString& object) const
{
	int i = compare(object.string_);
	return (this->string_[i] <= object.string_[i]) ? true : false;
}

bool MyString::operator < (const MyString& object) const
{
	int i = compare(object.string_);
	return (this->string_[i] < object.string_[i]) ? true : false;
}

bool MyString::operator != (const MyString& object) const
{
	int i = compare(object.string_);
	return (this->string_[i] != object.string_[i]) ? true : false;
}

int MyString::compare(const char* string) const
{
	int i = 0;
	while (string_[i] == string[i] && string_[i] != '\0' && string[i] != '\0') { i++; }
	return i;
}

char* MyString::c_str() const
{
	return string_;
}

char* MyString::data() const
{
	return string_;
}

int MyString::size() const
{
	return (this->string_) ? strlen(this->string_) : 0;
}

int MyString::capacity() const
{
	return capacity_;
}

bool MyString::empty() const
{
	return (string_) ? false : true;
}

void MyString::clear()
{
	string_ = nullptr;
}

int MyString::length() const
{
	return (this->string_) ? strlen(this->string_) : 0;
}

void MyString::erase(int index, int count)
{
	memmove(this->string_ + index, this->string_ + count + index, strlen(this->string_) - count - index);
	this->string_[strlen(this->string_) - count] = '\0';
}

void MyString::shrink_to_fit()
{
	allocate_memory(this->string_, strlen(this->string_), 0);
}

MyString MyString::append(const char* string, int index, int count)//строка стринг, надо добавить к нашей с такой позиции столько символов
{
	MyString object(string);
	return *this = MyString::insertion(strlen(string), this->size(), object.substr(index, count).string_, 0);
}

void MyString::append(const char* string)
{
	*this = MyString::append(string, 0, strlen(string));
}

void MyString::append(const std::string string)
{
	*this = MyString::append(string.c_str(), 0, string.length());
}

void MyString::append(int count, char symbol)
{
	MyString object(count, symbol);
	*this = MyString::append(object.string_, 0, object.size());
}

void MyString::append(const std::string string, int index, int count)
{
	*this = MyString::append(string.c_str(), index, count);
}

void MyString::insert(int index, int count, char symbol)//в какую поз, сколько, чего
{
	MyString object(count, symbol);
	*this = MyString::insertion(count, index, object.string_, 0);
}

void MyString::insert(int index, const char* string)
{
	*this = MyString::insertion(strlen(string), index, string, 0);
}

void MyString::insert(int index, const char* string, int count)//в какую поз, какую стр, сколько из стр
{
	*this = MyString::insertion(count, index, string, 0);
}

void MyString::insert(int index, const std::string string)
{
	*this = MyString::insertion(string.length(), index, string.c_str(), 0);
}

void MyString::insert(int index, const std::string string, int count)
{
	*this = MyString::insertion(count, index, string.c_str(), 0);
}

void MyString::replace(int index, int count, const char* string) //
{
	*this = MyString::insertion(strlen(string), index, string, count);
}

void MyString::replace(int index, int count, const std::string string)
{
	*this = MyString::insertion(string.length(), index, string.c_str(), count);
}

MyString MyString::substr(int index) const
{
	return MyString::substr(index, strlen(string_));
}

MyString MyString::substr(int index, int count) const
{
	MyString object(this->string_ + index, count);
	return object;
}

int MyString::find(const char* string) const
{
	return MyString::find(string, 0);
}

int MyString::find(const char* string, int index) const
{
	char* index_entrance = strstr(this->string_ + index, string);
	return index_entrance - this->string_;
}

int MyString::find(const std::string string) const
{
	return MyString::find(string.c_str(), 0);
}

int MyString::find(const std::string string, int index) const
{
	return MyString::find(string.c_str(), index);
}


int main()
{
	MyString a1;
	std::cin >> a1;
	a1.insert(0, 1, '!');
	std::cout << a1 << std::endl;

	//MyString a1 = "aaaaa";
	//a1.insert(0, 1, '!');
	//std::cout << a1 << std::endl;
	//a1.insert(3, 2, '@');
	//std::cout << a1 << std::endl;
	//MyString a2 = "aaaaa";
	//a2.insert(1, "@@@@@");
	//std::cout << a2 << std::endl;
	//MyString a3 = "aaaaa";
	//a3.insert(1, "@@@@@", 2);
	//std::cout << a3 << std::endl;
	//MyString a4 = "aaaaa";
	//std::string s1 = "@@@@@";
	//a4.insert(1, s1);
	//std::cout << a4 << std::endl;
	//MyString a5 = "aaaaa";
	//std::string s2 = "@@@@@";
	//a5.insert(1, s2, 2);
	//std::cout << a5 << std::endl;

	return 0;
}


//MyString a1(1000, 'a');
//MyString a2(4, 'b');
//a1 = a2;
//cout << a1 << a1.size() << " " << a1.capacity() << " " << endl;