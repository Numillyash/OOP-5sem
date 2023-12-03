#define _CRT_SECURE_NO_WARNINGS
#include "MyString.h"
#include <string>
#include <algorithm>
#include <cmath>
#include <cassert>

char* MyString::str_realloc(size_t newsize, char* oldbuf) //функция перевыделения памяти. 
{
	char* newbuf = new char[newsize]; //создает временный буфер нужного размера.
	if (oldbuf)std::copy_n(oldbuf, std::min(strlen(oldbuf), newsize), newbuf); //копирует из старого 
	newbuf[newsize - 1] = 0x00;
	delete[] oldbuf; //удаляет старый буфер 
	return newbuf; //возвращает новый
}

char MyString::nDigit(long long num, size_t pos)
{
	while (pos--) {
		num /= 10;
	}
	return (num % 10) + '0';
}

inline size_t MyString::nLength(long long  num)
{
	return(num == 0) ? 1 : (size_t)ceil(log10((long double)num + 0.5));
}

void MyString::addInt(long long  val)
{
	if (val < 0) {
		val = -val;
		append(1, '-');
	}

	size_t int_size = nLength(val);

	for (int k = int_size - 1; k >= 0; --k) {
		append(1, nDigit(val, k));
	}
}

int MyString::compare(const MyString& s) const //сравнение строк. 
{
	if (str_size > s.str_size) return 1;
	else if (str_size < s.str_size) return -1;
	for (int i = 0; i < str_size; ++i)
		if (str[i] < s.str[i]) return -1;
		else if (str[i] > s.str[i]) return 1;
	return 0;
}

MyString::MyString(const char* arr) :str(new char[strlen(arr) + 1]), str_capacity(strlen(arr) + 1), str_size(strlen(arr))//выделяется буфер. заполняем сколько оно занимает памяти. и размер.
{
	strcpy(str, arr); //копируется массив в нашу строку 
}

MyString::MyString(const std::initializer_list<int>& copy_list) : str(new char[copy_list.size() + 1]), str_capacity(copy_list.size() + 1), str_size(copy_list.size()) //контруктор 
{
	int i = 0;
	for (auto& j : copy_list) //лист 
		str[i++] = j;
	str[i] = 0x00;
}

MyString::MyString(const char* copy_str, size_t max_size) : //размер 
	str(new char[((max_size <= strlen(copy_str)) ? max_size : strlen(copy_str)) + 1]),
	str_capacity(((max_size <= strlen(copy_str)) ? max_size : strlen(copy_str)) + 1),
	str_size((max_size <= strlen(copy_str)) ? max_size : strlen(copy_str))
{
	int temp_size = (max_size <= strlen(copy_str)) ? max_size : strlen(copy_str);
	strncpy(str, copy_str, temp_size);
	str[temp_size] = 0x00;
}

MyString::MyString(size_t count, const char c) : str(new char[count + 1]), str_capacity(count + 1), str_size(count) //кол во символов в строке 
{
	memset(str, c, count);
	str[count] = 0x00;
}

MyString::MyString(MyString&& old) noexcept : str(old.str), str_capacity(old.str_capacity), str_size(old.str_size) //копирует уже существующий
{
	old.str = nullptr;
	old.str_capacity = 0x00;
	old.str_size = 0x00;
}

/*MyString::MyString(size_t val)
{
	size_t int_size = nLength(val);

	for (size_t k = int_size - 1; k < int_size; --k) {
		append(1, nDigit(val, k));
	}
}*/

MyString::MyString(long long val) // определение функции
{
	addInt(val);
}

MyString::MyString(double val)
{
	double truncated = round(val * 1000) / 1000;
	int int_part = floor(truncated);

	addInt(int_part);

	append(1, '.');

	truncated -= int_part;

	size_t fl_part = static_cast<size_t>(truncated * 1000.0f);

	if (fl_part < 100) {
		append(1, '0');
	}
	if (fl_part < 10) {
		append(1, '0');
	}
	if (fl_part == 0) {
		append(1, '0');
	}
	else {
		addInt(fl_part);
	}
}

MyString::~MyString()
{
	delete[] str;
}

size_t MyString::capacity() const // возвращение значения занятой памяти
{
	return str_capacity;
}

size_t MyString::size() const
{
	return str_size;
}

size_t MyString::length() const //размер строки 
{
	return str_size;
}

bool MyString::empty() const // обнуление. сравниваем, что он не пустой. 
{
	return str_size == 0x00;
}

void MyString::clear() //очистка. очищает строку, но не память. 
{
	//delete[] str;
	memset(str, 0x00, str_capacity);
	str_size = 0x00;
}

char* MyString::c_str() const //получение значения.
{
	return str;
}

char* MyString::data() const
{
	return str;
}

void MyString::shrink_to_fit() //уменьшаем память до минимального значения
{
	if (str_capacity != str_size + 1) {
		str_capacity = str_size + 1;
		str = str_realloc(str_capacity, str);
		str[str_capacity - 1] = 0x00;
	}
}

void MyString::erase(int index, int count) //удаление последнийх символов. с какого и их количество. находит индекс и тд 
{
	if (count == 0) return;
	if (count < 0 || index >= str_size || index < 0) throw std::out_of_range("");

	if (index + count >= str_size) {
		str[index] = 0x00;
		str_size = index;
	}
	else {
		int i = index;
		for (int k = index + count; str[k] != 0x00; ++i, ++k) {
			str[i] = str[k];
		}
		str[i] = 0x00;
		str_size = str_size - count;
	}
}

void MyString::insert(size_t index, size_t count, char c) //вставка букв. находит идекс, раздвигает и выделяет память, вставляет новую строку. 
{

	if (count == 0) return;
	if (index > str_size) throw std::out_of_range("check arguments for .insert()");
	size_t new_str_size = str_size += count;

	size_t new_str_capacity = (str_capacity > new_str_size + 1) ? str_capacity : new_str_size + 1;
	char* newstr = new char[new_str_capacity];
	size_t k = 0;
	for (; k < index; ++k) newstr[k] = str[k];
	for (size_t i = index; i < index + count; ++i) newstr[i] = c;
	for (size_t i = index + count; i < new_str_size; ++i) newstr[i] = str[k++];

	newstr[new_str_size] = 0x00;
	delete[] str;
	str = newstr;
	str_capacity = new_str_capacity;
	str_size = new_str_size;
}

void MyString::insert(size_t index, const char* cs) //приводит входные параметры в функцию, которая уже реализована. 
{
	insert(index, cs, strlen(cs));

}

void MyString::insert(size_t index, const char* cs, size_t count) //вставка как выше, но строки, а не букв
{
	if (count == 0) return;
	if (index > str_size || !cs) throw std::out_of_range("check arguments for .insert()");

	if (str_size + count + 1 > str_capacity) {
		str_capacity = str_size + count + 1;
		str = str_realloc(str_capacity, str);
	}
	memcpy(str + index + count, str + index, str_size - index );
	memcpy(str + index, cs, count);

	str_size = str_size + count;

	str[str_size] = 0x00;

}

void MyString::insert(size_t index, std::string s)
{
	this->insert(index, s.c_str(), s.size());
}

void MyString::insert(size_t index, std::string s, size_t count)
{
	this->insert(index, s.c_str(), count);
}

void MyString::append(size_t count, char c) //добавить в конец 
{
	insert(str_size, count, c);
}

void MyString::append(const char* cs)
{
	insert(str_size, cs);
}

void MyString::append(const char* cs, size_t index, size_t count)
{
	if (count == 0 || !cs) return; //проверки. бросать исключения. не надо. 
	if (index > strlen(cs)) throw std::out_of_range("");

	insert(str_size, cs + index, count);
}

void MyString::append(const std::string s)
{
	append(s.c_str());
}

void MyString::append(const std::string s, size_t index, size_t count)
{
	append(s.c_str(), index, count);
}

void MyString::replace(size_t index, size_t count, const char* cs) //замена. что-то удаляет, туда же что-то вставляет
{
	erase(index, count);
	insert(index, cs);
}

void MyString::replace(size_t index, size_t count, std::string s)
{
	replace(index, count, s.c_str());
}

MyString MyString::substr(size_t index) const // получить подстроку. 
{
	if (index >= str_size)  throw std::out_of_range("");

	MyString out(this->str + index); //создаем новый объект . запихиваем часть которая нам нужна. с какого-то индекса получаем всю строку. 
	out.str_size = strlen(out.str); //заполняет остальные поля
	out.str_capacity = out.str_size + 1;
	return out;
}

MyString MyString::substr(size_t index, size_t count) const // хотим получить подстроку посиредине. копируем то что надо, удаляем то, что в конце.  
{
	if (index >= str_size || index + count > str_size)  throw std::out_of_range(""); //получает копию строки с какого-то индекса
	MyString out(this->str + index);

	out.erase(count, out.str_size - count); //удаляет в конце 

	out.str_size = strlen(out.str);
	out.str_capacity = out.str_size + 1;

	return out;
}

int MyString::find(const char* cs, size_t index)  const //ищет подстроки с первого вхождения. 
{
	size_t sz = strlen(cs); //получает размер 
	for (int i = index; i < str_size + 1 - sz; ++i) { //сравнивает с входящим 
		if (str[i] == cs[0]) { //нашел первый символ 
			if (substr(i, sz) == cs) return i; //проверяет всю строку 
		}
	}
	return -1;
}

int MyString::find(const std::string s, size_t index) const
{
	return find(s.c_str(), index);
}

int MyString::findAC(const char* cs, size_t index)  const
{
	return AhoCorasick(std::string(cs)).match(this->c_str(), index);
}

int MyString::findAC(const std::string s, size_t index) const
{
	return findAC(s.c_str(), index);
}

std::vector<int> MyString::findAC(const std::vector<std::string> s_vec, size_t index) const
{
	return AhoCorasick(s_vec).matchAll(this->c_str(), index);
}

char& MyString::at(size_t index)
{
	if (index >= str_size) throw std::out_of_range("");
	return str[index];
}

long long int MyString::to_int() const
{
	bool minus = (str[0] == '-');
	long long int start = minus, ret = 0;

	for (long long int k = str_size - 1, d = 1; k >= start; --k, d *= 10) {
		if (str[k] < '0' || str[k]>'9') throw std::invalid_argument("Not Integer");
		ret += (str[k] - '0') * d;
	}

	return (minus) ? -ret : ret;
}

// str 1+str2 => str1.operator+(str2) - функция

MyString MyString::operator+ (const MyString& s) const // склейка 2 строк
{
	//return s1.
	return operator+(s.c_str()); 
}

MyString MyString::operator+(const std::string& s) const
{
	return this->operator+(s.c_str());
}

MyString MyString::operator+(const char* cs) const //
{
	MyString temp; //создает временный объект, копирует туда строку которая сейчас в объекте 
	if (str_size) temp.insert(0, str); //вставляет 
	if (cs) temp.insert(str_size, cs); //вставляет вторую строку 
	return temp; //возвращает 
}

MyString& MyString::operator+=(const MyString& s) //хотим сохранить в самого себя 
{
	return operator+=(s.c_str());
}

MyString& MyString::operator+=(const std::string& s)
{
	return operator+=(s.c_str());
}

MyString& MyString::operator+=(const const char* cs)
{
	*this = *this + cs;
	return *this;
}

MyString& MyString::operator=(const MyString& s) //оператор присваивания 
{
	return this->operator=(s.c_str());
}

MyString& MyString::operator=(MyString&& other) noexcept
{
	if (this != &other)
	{
		delete[] this->str; //освобождаем память 

		this->str = other.str; // (подставляет указатель) плохо.
		this->str_size = other.str_size;
		this->str_capacity = other.str_capacity;

		other.str = nullptr;
		other.str_size = 0x00;
		other.str_capacity = 0x00;
	}
	return *this;
}

MyString& MyString::operator=(const std::string& s)
{
	return this->operator=(s.c_str());
}

MyString& MyString::operator=(const char* cs)
{
	this->clear();
	this->insert(str_size, cs);
	return *this;
}

MyString& MyString::operator=(const char c)
{
	const char t[2] = { c, 0x00 };
	return this->operator=(t);
}

bool operator>(const MyString& left, const MyString& right) //сравнение 
{
	return !(left <= right);
}

bool operator<(const MyString& left, const MyString& right) 
{
	return !(left >= right);
}

bool operator>=(const MyString& left, const MyString& right) 
{
	return (left.compare(right) >= 0);
}

bool operator<=(const MyString& left, const MyString& right) 
{
	return (left.compare(right) <= 0);
}

bool operator==(const MyString& left, const MyString& right) //на основе compare выдается ответ = или не =
{
	return (left.compare(right) == 0);
}

bool operator!=(const MyString& left, const MyString& right) 
{
	return !(left == right);
}

char& MyString::operator[](size_t index) //хочу получить 5 букву, как в массиве
{
	//if (index >= str_size)  throw std::out_of_range("index greater than size");

	return this->str[index];
}



std::ostream& operator<<(std::ostream& output, const MyString& s) //вывод строки //работа с константными функциями, только для чтения объекта 
{
	if (s.str) output << s.str;
	return output;
}

std::istream& operator>>(std::istream& input, MyString& s) //ввод строки. перебирает и посивольно заполняет. 
{
	int index = 0;
	int c = 0;
	do {
		c = input.get();
		if (c == '\n' || c == -1 || input.eof()) break;
		s.insert(index++, 1, static_cast<char>(c));
	} while (!input.eof()); //нужно, потому что может быть поток из файла. 

	return input;
}

std::ofstream& operator<<(std::ofstream& out, MyString& s)
{
	if (s.str) out << s.str;
	return out;
}

std::ifstream& operator>> (std::ifstream& input, MyString& s) {
	operator>>((std::istream&)input, s);
	return input;
}

void MyString::insert(const_iterator index, size_t count, char c)
{
	insert(&*index - &*this->cbegin(), count, c);
}

void MyString::insert(const_iterator index, const char* cs)
{
	insert(&*index - &*this->cbegin(),cs);
}

void MyString::insert(const_iterator index, const char* cs, size_t count)
{
	insert(&*index - &*this->cbegin(), cs, count);
}

void MyString::insert(const_iterator index, std::string s)
{
	insert(&*index - &*this->cbegin(), s.c_str());
}

void MyString::insert(const_iterator index, std::string s, size_t count)
{
	insert(&*index - &*this->cbegin(), s.c_str(), count);
}

void MyString::replace(const_iterator index, size_t count, const char* cs)
{
	replace(&*index - &*this->cbegin(), count, cs);
}

void MyString::replace(const_iterator index, size_t count, std::string s)
{
	replace(&*index - &*this->cbegin(), count, s.c_str());
}

MyString MyString::substr(const_iterator index) const
{
	return substr(&*index - &*this->cbegin());
}

MyString MyString::substr(const_iterator index, size_t count) const
{
	return substr(&*index - &*this->cbegin(), count);
}

void MyString::erase(const_iterator index, int count)
{
	erase(&*index - &*this->cbegin(), count);
}

int MyString::find(const char* cs, const_iterator index) const
{
	return find(cs, &*index - &*this->cbegin());
}

int MyString::find(const std::string s, const_iterator index) const
{
	return find(s.c_str(), &*index - &*this->cbegin());
}

int MyString::findAC(const char* cs, const_iterator index) const
{
	return findAC(cs, &*index - &*this->cbegin());
}

int MyString::findAC(const std::string s, const_iterator index) const
{
	return findAC(s, &*index - &*this->cbegin());
}

std::vector<int> MyString::findAC(const std::vector<std::string> s_vec, const_iterator index) const
{
	return findAC(s_vec, &*index - &*this->cbegin());
}
