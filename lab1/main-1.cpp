#include "MyString.h"

int main()
{
    MyString myString("Hello!");
    cout << myString << endl;
    // Example usage
    // MyString a1;
    // cout << a1 << " " << a1.size() << " " << a1.capacity() << endl;

    // MyString a2("Hello world!");
    // cout << a2 << " " << a2.size() << " " << a2.capacity() << endl;

    // MyString a3({'h', 'e', 'l', 'l', 'o'});
    // cout << a3 << " " << a3.size() << " " << a3.capacity() << endl;

    // string s = "hello";
    // MyString a4(s);
    // cout << a4 << " " << a4.size() << " " << a4.capacity() << endl;

    // MyString a5("hello", 4);
    // cout << a5 << " " << a5.size() << " " << a5.capacity() << endl;

    // MyString a6(5, '!');
    // cout << a6 << " " << a6.size() << " " << a6.capacity() << endl;

    // MyString a7("hello");
    // MyString a8(a7);
    // cout << a8 << " " << a8.size() << " " << a8.capacity() << endl;

    MyString a1("hel"), a2("lo"), a3;
    a3 = a1 + a2;
    cout << a1 << " " << a2 << " " << a3 << endl;

    return 0;
}