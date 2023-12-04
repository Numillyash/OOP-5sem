#pragma region UnitTesting

#define CATCH_CONFIG_MAIN
#include "catch_amalgamated.hpp"
#include "MyString.h"

TEST_CASE("Inserting characters at the beginning of the string", "[MyString]")
{
    MyString str = "world";
    str.insert(0, 3, '!');
    REQUIRE(str == "!!!world");
}

TEST_CASE("Inserting characters in the middle of the string", "[MyString]")
{
    MyString str = "Hello world";
    str.insert(6, 3, '@');
    REQUIRE(str == "Hello @@@world");
}

TEST_CASE("Inserting characters at the end of the string", "[MyString]")
{
    MyString str = "Hello";
    str.insert(str.length(), 2, '!');
    REQUIRE(str == "Hello!!");
}
TEST_CASE("Erasing characters from the beginning of the string", "[MyString]")
{
    MyString str = "Hello world";
    str.erase(0, 6);
    INFO("\'Want to\' string: "
         << "Hello world");
    INFO("Result after erase: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
    REQUIRE(str == "world");
}

TEST_CASE("Erasing characters from the middle of the string", "[MyString]")
{
    MyString str = "Hello world";
    str.erase(5, 6);
    INFO("\'Want to\' string: "
         << "Hello world");
    INFO("Result after erase: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
    REQUIRE(str == "Hello");
}

TEST_CASE("Erasing characters from the end of the string", "[MyString]")
{
    MyString str = "Hello world";
    str.erase(str.length() - 6, 6);
    INFO("\'Want to\' string: "
         << "Hello world");
    INFO("Result after erase: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
    REQUIRE(str == "Hello");
}
TEST_CASE("Appending characters to an empty string", "[MyString]")
{
    MyString str;
    str.append(3, '!');
    INFO("\'Want to\' string: "
         << "!!!");
    INFO("Result after append: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
    REQUIRE(str == "!!!");
}

TEST_CASE("Appending characters to the middle of the string", "[MyString]")
{
    INFO("Paragraph 5. Function \'Append\'. Command \'append(count, char)\'");
    MyString str = "Hello";
    str.append(2, '!');
    INFO("\'Want to\' string: "
         << "Hello!!");
    INFO("Result after append: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
    REQUIRE(str == "Hello!!");
    delete &str;
}

TEST_CASE("Appending characters to the end of the string", "[MyString]")
{
    MyString str = "world";
    str.append(3, '!');
    INFO("\'Want to\' string: "
         << "world!!!");
    INFO("Result after append: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
    REQUIRE(str == "world!!!");
}

#pragma endregion