#ifndef _MYSTRING_H
#define _MYSTRING_H

#include <iostream>

class MyString
{
private:
	char* string_;
	int capacity_;

	int compare(const char*) const;
	void allocate_memory(const char* string, int length, int index);

	MyString insertion(int count, int index, const char* string, int length);

public:
	MyString(void); 
	MyString(const char*);
	MyString(const std::string);
	MyString(const char*, int);
	MyString(int, char);
	MyString(const MyString&);
	~MyString();

	char* c_str() const;
	char* data() const;
	int  size() const;
	int  capacity() const;
	bool empty() const;
	void clear();
	int length() const;
	void erase(int, int);
	void shrink_to_fit();

	MyString append(const char*, int, int);
	void append(const std::string);
	void append(const std::string, int, int);
	void append(int, char);
	void append(const char*);

	void insert(int, int, char);
	void insert(int, const char*);
	void insert(int, const char*, int);
	void insert(int, const std::string);
	void insert(int, const std::string, int);
	void replace(int, int, const char*);
	void replace(int, int, const std::string);

	MyString substr(int) const;
	MyString substr(int, int) const;
	int find(const char*) const;
	int find(const char*, int) const;
	int find(std::string) const;
	int find(std::string, int) const;

	friend std::ostream& operator<<(std::ostream&, const MyString&);
	friend std::istream& operator>>(std::istream&, MyString&);

	MyString& operator=(const char*);
	MyString& operator=(const std::string);
	MyString& operator=(const char);
	MyString& operator=(const MyString&);

	MyString operator+(const char*);
	MyString operator+(MyString&);
	MyString operator+(const std::string);

	MyString& operator+=(MyString&);
	MyString& operator+=(const char*);
	MyString& operator+=(const std::string);

	char operator[](const int) const;

	bool operator==(const MyString&) const;
	bool operator>=(const MyString&) const;
	bool operator>(const MyString&) const;
	bool operator<=(const MyString&) const;
	bool operator<(const MyString&) const;
	bool operator!=(const MyString&) const;
};

#endif // !_MYSTRING_H
