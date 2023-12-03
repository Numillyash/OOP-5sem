#include "MyString.h"

// int main()
// {
//     /* Constructors */

//     // MyString a1;
//     // cout << a1 << " " << a1.size() << " " << a1.capacity() << endl;

//     // MyString a2("Hello world!");
//     // cout << a2 << " " << a2.size() << " " << a2.capacity() << endl;

//     // MyString a3({'h', 'e', 'l', 'l', 'o'});
//     // cout << a3 << " " << a3.size() << " " << a3.capacity() << endl;

//     // string s = "hello";
//     // MyString a4(s);
//     // cout << a4 << " " << a4.size() << " " << a4.capacity() << endl;

//     // MyString a5("hello", 4);
//     // cout << a5 << " " << a5.size() << " " << a5.capacity() << endl;

//     // MyString a6(5, '!');
//     // cout << a6 << " " << a6.size() << " " << a6.capacity() << endl;

//     // MyString a7("hello");
//     // MyString a8(a7);
//     // cout << a8 << " " << a8.size() << " " << a8.capacity() << endl;

//     /* Operators 1 */

//     // MyString a1("hel"), a2("lo"), a3;
//     // a3 = a1 + a2;
//     // cout << a1 << " " << a2 << " " << a3 << endl;

//     // MyString a4("hel"), a5;
//     // a5 = a4 + "lo";
//     // std::cout << a4 << " " << a5 << std::endl;

//     // MyString a6("hel"), a7;
//     // std::string s1 = "lo";
//     // a7 = a6 + s1;
//     // std::cout << a6 << " " << a7 << std::endl;

//     /* Operators 2 */

//     // MyString a1("hel"), a2("lo");
//     // a1 += a2;
//     // std::cout << a1 << " " << a2 << std::endl;

//     // MyString a3("hel");
//     // std::string s1 = "lo";
//     // a3 += s1;
//     // std::cout << a3 << std::endl;

//     /* Operators 3 */

//     // MyString a1;
//     // a1 = "hello";
//     // std::cout << a1 << std::endl;
//     // MyString a2;
//     // std::string s1 = "hello";
//     // a2 = s1;
//     // std::cout << a2 << std::endl;
//     // MyString a3;
//     // a3 = '!';
//     // std::cout << a3 << std::endl;
//     // MyString a4;
//     // a4 = "hello";
//     // std::cout << a4[2] << std::endl;
//     // MyString a1, b1;
//     // a1 = "abcd";
//     // b1 = "abce";
//     // std::cout << (a1 == b1) << (a1 != b1) << (a1 > b1) << (a1 >= b1) << (a1 < b1) << (a1 <= b1) << std::endl;
//     // cout << a1 << " " << a1.size() << " " << a1.capacity() << endl;
//     // cout << b1 << " " << b1.size() << " " << b1.capacity() << endl;

//     /* Insert */
//     // MyString a1 = "aaaaa";
//     // a1.insert(0, 1, '!');
//     // std::cout << a1 << std::endl;
//     // a1.insert(3, 2, '@');
//     // std::cout << a1 << std::endl;
//     // // cout << a1 << " " << a1.size() << " " << a1.capacity() << endl;
//     // MyString a2 = "aaaaa";
//     // a2.insert(1, "@@@@@");
//     // std::cout << a2 << std::endl;
//     // MyString a3 = "aaaaa";
//     // a3.insert(1, "@@@@@", 2);
//     // std::cout << a3 << std::endl;
//     // MyString a4 = "aaaaa";
//     // std::string s1 = "@@@@@";
//     // a4.insert(1, s1);
//     // std::cout << a4 << std::endl;
//     // MyString a5 = "aaaaa";
//     // std::string s2 = "@@@@@";
//     // a5.insert(1, s2, 2);
//     // std::cout << a5 << std::endl;

//     /* Erase */
//     // MyString a1("Hello world!");
//     // a1.erase(5, 6);
//     // cout << a1 << " " << a1.size() << " " << a1.capacity() << endl;
//     // a1.shrink_to_fit();
//     // cout << a1 << " " << a1.size() << " " << a1.capacity() << endl;

//     /* Append */
//     // MyString a1;
//     // a1.clear();
//     // a1.append(3, '!');
//     // std::cout << a1 << std::endl;
//     // a1.append(3, '@');
//     // std::cout << a1 << std::endl;
//     // MyString a2;
//     // a2.clear();
//     // a2.append("Hello ");
//     // std::cout << a2 << std::endl;
//     // a2.append("world");
//     // std::cout << a2 << std::endl;
//     // MyString a3;
//     // a3.clear();
//     // a3.append("Hello world", 0, 6);
//     // std::cout << a3 << std::endl;
//     // a3.append("Hello world", 6, 5);
//     // std::cout << a3 << std::endl;
//     // MyString a4;
//     // std::string s1 = "Hello ", s2 = "world";
//     // a4.clear();
//     // a4.append(s1);
//     // std::cout << a4 << std::endl;
//     // a4.append(s2);
//     // std::cout << a4 << std::endl;
//     // MyString a5;
//     // std::string s3 = "Hello world";
//     // a5.clear();
//     // a5.append(s3, 0, 6);
//     // std::cout << a5 << std::endl;
//     // a5.append(s3, 6, 5);
//     // std::cout << a5 << std::endl;

//     /* Replace */
//     // MyString a1 = "hello amazing world";
//     // a1.replace(6, 7, "wonderful");
//     // std::cout << a1 << std::endl;
//     // MyString a2 = "hello amazing world";
//     // std::string s1 = "wonderful";
//     // a2.replace(6, 7, s1);
//     // std::cout << a2 << std::endl;

//     /* Substr */
//     // MyString a1 = "hello_amazing_world";
//     // MyString a2 = a1.substr(6);
//     // std::cout << a2 << std::endl; // Вывод: amazing world

//     // MyString a3 = "hello_amazing_world";
//     // MyString a4 = a3.substr(6, 7);
//     // std::cout << a4 << std::endl; // Вывод: amazing

//     /* Find */
//     // MyString a = "hello amazing world amazing";
//     // int i;
//     // i = a.find("amazing");
//     // std::cout << i << std::endl;
//     // i = a.find("amazing", 7);
//     // std::cout << i << std::endl;
//     // std::string s = "amazing";
//     // i = a.find(s);
//     // std::cout << i << std::endl;
//     // i = a.find(s, 7);
//     // std::cout << i << std::endl;

//     return 0;
// }