#pragma region UnitTesting

#define CATCH_CONFIG_MAIN
#include "catch_amalgamated.hpp"
#include "MyString.h"

#pragma region Constructors
// Default constructor
TEST_CASE("Default constructor initializes an empty string", "[MyString]")
{
    SECTION("Using default constructor")
    {
        INFO("Want to: An empty string");
        MyString str;
        INFO("Result after construction: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
        REQUIRE(str.empty());
    }

    SECTION("Using default constructor for a different instance")
    {
        INFO("Want to: Another empty string");
        MyString str2;
        INFO("Result after construction: \'" << str2 << "\'\nLen = " << str2.length() << ", capacity = " << str2.capacity());
        REQUIRE(str2.empty());
    }

    // Add more test cases if needed
}

// Constructor with a null-terminated char string
TEST_CASE("Constructor initializes string with a null-terminated char string", "[MyString]")
{
    SECTION("Using constructor with a null-terminated char string")
    {
        INFO("Want to: Initialize string with \'Hello\'");
        MyString str("Hello");
        INFO("Result after construction: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
        REQUIRE(str == "Hello");
    }

    SECTION("Using constructor with an empty string")
    {
        INFO("Want to: Initialize string with an empty string");
        MyString str("");
        INFO("Result after construction: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
        REQUIRE(str.empty());
    }

    // Add more test cases if needed
}

// Constructor with an initializer list of characters
TEST_CASE("Constructor initializes string with an initializer list of characters", "[MyString]")
{
    SECTION("Using constructor with an initializer list")
    {
        INFO("Want to: Initialize string with initializer list {'H', 'e', 'l', 'l', 'o'}");
        MyString str = {'H', 'e', 'l', 'l', 'o'};
        INFO("Result after construction: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
        REQUIRE(str == "Hello");
    }

    SECTION("Using constructor with an empty initializer list")
    {
        INFO("Want to: Initialize string with an empty initializer list");
        MyString str = {};
        INFO("Result after construction: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
        REQUIRE(str.empty());
    }

    // Add more test cases if needed
}

// Constructor with an std::string
TEST_CASE("Constructor initializes string with an std::string", "[MyString]")
{
    SECTION("Using constructor with an std::string")
    {
        INFO("Want to: Initialize string with std::string \'World\'");
        MyString str(std::string("World"));
        INFO("Result after construction: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
        REQUIRE(str == "World");
    }

    SECTION("Using constructor with an empty std::string")
    {
        INFO("Want to: Initialize string with an empty std::string");
        MyString str(std::string(""));
        INFO("Result after construction: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
        REQUIRE(str.empty());
    }

    // Add more test cases if needed
}

// Constructor with a null-terminated char string and count
TEST_CASE("Constructor initializes string with a null-terminated char string and count", "[MyString]")
{
    SECTION("Using constructor with a null-terminated char string and count")
    {
        INFO("Want to: Initialize string with \'Hello\' and count = 3");
        MyString str("Hello", 3);
        INFO("Result after construction: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
        REQUIRE(str == "Hel");
    }

    SECTION("Using constructor with a null-terminated char string and count exceeding length")
    {
        INFO("Want to: Initialize string with \'Hello\' and count = 10");
        MyString str("Hello", 10);
        INFO("Result after construction: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
        REQUIRE(str == "Hello");
    }

    // Add more test cases if needed
}

// Constructor with count and character
TEST_CASE("Constructor initializes string with count and character", "[MyString]")
{
    SECTION("Using constructor with count = 5 and character = \'A\'")
    {
        INFO("Want to: Initialize string with count = 5 and character = \'A\'");
        MyString str(5, 'A');
        INFO("Result after construction: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
        REQUIRE(str == "AAAAA");
    }

    SECTION("Using constructor with count = 0 and character = \'B\'")
    {
        INFO("Want to: Initialize string with count = 0 and character = \'B\'");
        MyString str(0, 'B');
        INFO("Result after construction: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
        REQUIRE(str.empty());
    }

    // Add more test cases if needed
}

// Copy constructor
TEST_CASE("Copy constructor creates a copy of the string", "[MyString]")
{
    SECTION("Using copy constructor")
    {
        INFO("Want to: Create a copy of the string \'CopyMe\'");
        MyString original("CopyMe");
        MyString str(original);
        INFO("Result after copy construction: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
        REQUIRE(str == "CopyMe");
    }

    SECTION("Using copy constructor for an empty string")
    {
        INFO("Want to: Create a copy of an empty string");
        MyString original;
        MyString str(original);
        INFO("Result after copy construction: \'" << str << "\'\nLen = " << str.length() << ", capacity = " << str.capacity());
        REQUIRE(str.empty());
    }

    // Add more test cases if needed
}

// Destructor
TEST_CASE("Destructor frees allocated memory", "[MyString]")
{
    SECTION("Using destructor")
    {
        INFO("Want to: Create a string \'ToBeDestroyed\' and destruct it");
        MyString *strPtr = new MyString("ToBeDestroyed");
        INFO("Result before destruction: \'" << *strPtr << "\'\nLen = " << strPtr->length() << ", capacity = " << strPtr->capacity());
        delete strPtr; // Destructor should be called here
        INFO("Result after destruction: N/A");
        // No REQUIRE statements here, as the destructor behavior is checked through memory management
    }

    SECTION("Using destructor for an empty string")
    {
        INFO("Want to: Create an empty string and destruct it");
        MyString *strPtr = new MyString;
        INFO("Result before destruction: \'" << *strPtr << "\'\nLen = " << strPtr->length() << ", capacity = " << strPtr->capacity());
        delete strPtr; // Destructor should be called here
        INFO("Result after destruction: N/A");
        // No REQUIRE statements here, as the destructor behavior is checked through memory management
    }

    // Add more test cases if needed
}
#pragma endregion

#pragma region Operators
// Test cases for const char *c_str() const;
TEST_CASE("c_str returns valid C-style string", "[MyString]")
{
    SECTION("Non-empty string")
    {
        INFO("Want to: A valid C-style string for 'Hello'");
        MyString str("Hello");
        const char *result = str.c_str();
        REQUIRE(strcmp(result, "Hello") == 0);
        INFO("Result after construction: \'" << result << "\'");
    }

    SECTION("Empty string")
    {
        INFO("Want to: An empty C-style string");
        MyString str;
        const char *result = str.c_str();

        // Check if the string is empty before accessing c_str()
        if (str.empty())
        {
            REQUIRE(result == nullptr); // You can choose the appropriate condition
            INFO("Result after construction: Empty string");
        }
        else
        {
            REQUIRE(strcmp(result, "") == 0);
            INFO("Result after construction: \'" << result << "\'");
        }
    }

    SECTION("String with special characters")
    {
        INFO("Want to: A valid C-style string for 'Special !@#$%^&*()_+ String'");
        MyString str("Special !@#$%^&*()_+ String");
        const char *result = str.c_str();
        REQUIRE(strcmp(result, "Special !@#$%^&*()_+ String") == 0);
        INFO("Result after construction: \'" << result << "\'");
    }
}

// Test cases for const char *data() const;
TEST_CASE("data returns valid character array", "[MyString]")
{
    SECTION("Non-empty string")
    {
        INFO("Want to: A valid character array for 'World'");
        MyString str("World");
        const char *result = str.data();
        REQUIRE(strcmp(result, "World") == 0);
        INFO("Result after construction: \'" << result << "\'");
    }

    SECTION("Empty string")
    {
        INFO("Want to: An empty character array");
        MyString str;
        const char *result = str.data();

        // Check if the string is empty before accessing data()
        if (str.empty())
        {
            REQUIRE(result == nullptr); // You can choose the appropriate condition
            INFO("Result after construction: Empty string");
        }
        else
        {
            REQUIRE(strcmp(result, "") == 0);
            INFO("Result after construction: \'" << result << "\'");
        }
    }

    SECTION("String with spaces")
    {
        INFO("Want to: A valid character array for 'String with spaces'");
        MyString str("String with spaces");
        const char *result = str.data();
        REQUIRE(strcmp(result, "String with spaces") == 0);
        INFO("Result after construction: \'" << result << "\'");
    }
}

// Test cases for size_t length() const;
TEST_CASE("length returns correct string length", "[MyString]")
{
    SECTION("Non-empty string")
    {
        INFO("Want to: The length of 'TestString'");
        MyString str("TestString");
        size_t result = str.length();
        REQUIRE(result == 10);
        INFO("Result after construction: Length = " << result);
    }

    SECTION("Empty string")
    {
        INFO("Want to: The length of an empty string");
        MyString str;
        size_t result = str.length();
        REQUIRE(result == 0);
        INFO("Result after construction: Length = " << result);
    }
}

// Test cases for size_t size() const;
TEST_CASE("size returns correct string size", "[MyString]")
{
    SECTION("Non-empty string")
    {
        INFO("Want to: The size of 'SizeTest'");
        MyString str("SizeTest");
        size_t result = str.size();
        REQUIRE(result == 8);
        INFO("Result after construction: Size = " << result);
    }

    SECTION("Empty string")
    {
        INFO("Want to: The size of an empty string");
        MyString str;
        size_t result = str.size();
        REQUIRE(result == 0);
        INFO("Result after construction: Size = " << result);
    }

    SECTION("String with newlines")
    {
        INFO("Want to: The size of 'Line1\nLine2\nLine3'");
        MyString str("Line1\nLine2\nLine3");
        size_t result = str.size();
        REQUIRE(result == 17);
        INFO("Result after construction: Size = " << result);
    }
}

// Test cases for bool empty() const;
TEST_CASE("empty returns true for empty string", "[MyString]")
{
    SECTION("Empty string")
    {
        INFO("Want to: Check if the string is empty");
        MyString str;
        REQUIRE(str.empty() == true);
        INFO("Result after construction: Is empty = " << str.empty());
    }

    SECTION("Non-empty string")
    {
        INFO("Want to: Check if the string is not empty");
        MyString str("NonEmpty");
        REQUIRE(str.empty() == false);
        INFO("Result after construction: Is empty = " << str.empty());
    }

    SECTION("String with spaces")
    {
        INFO("Want to: Check if the string with spaces is not empty");
        MyString str("    ");
        REQUIRE(str.empty() == false);
        INFO("Result after construction: Is empty = " << str.empty());
    }
}

// Test cases for size_t capacity() const;
TEST_CASE("capacity returns correct string capacity", "[MyString]")
{
    SECTION("Non-empty string")
    {
        INFO("Want to: The capacity of 'CapacityTest'");
        MyString str("CapacityTest");
        size_t result = str.capacity();
        REQUIRE(result >= 12); // Adjust the expected value based on your implementation
        INFO("Result after construction: Capacity = " << result);
    }

    SECTION("Empty string")
    {
        INFO("Want to: The capacity of an empty string");
        MyString str;
        size_t result = str.capacity();
        REQUIRE(result == 0);
        INFO("Result after construction: Capacity = " << result);
    }
}

// Test cases for void shrink_to_fit();
TEST_CASE("shrink_to_fit reduces capacity to fit length", "[MyString]")
{
    SECTION("String with minimum capacity")
    {
        INFO("Want to: Shrink capacity to fit length for 'Minimal'");
        MyString str("Minimal");
        str.shrink_to_fit();
        REQUIRE(str.capacity() == str.length() + 1);
        INFO("Result after shrink_to_fit: Capacity = " << str.capacity());
    }

    SECTION("Empty string")
    {
        INFO("Want to: Shrink capacity to zero for an empty string");
        MyString str;
        str.shrink_to_fit();
        REQUIRE(str.capacity() == 0);
        INFO("Result after shrink_to_fit: Capacity = " << str.capacity());
    }
}

// Test cases for void clear();
TEST_CASE("clear makes the string empty", "[MyString]")
{
    SECTION("Non-empty string")
    {
        INFO("Want to: Make the non-empty string empty for 'ClearTest'");
        MyString str("ClearTest");
        str.clear();
        REQUIRE(str.empty() == true);
        INFO("Result after clear: Is empty = " << str.empty());
    }

    SECTION("Empty string")
    {
        INFO("Want to: Make an empty string empty");
        MyString str;
        str.clear();
        REQUIRE(str.empty() == true);
        INFO("Result after clear: Is empty = " << str.empty());
    }

    SECTION("String with spaces")
    {
        INFO("Want to: Make the string with spaces empty for '    '");
        MyString str("    ");
        str.clear();
        REQUIRE(str.empty() == true);
        INFO("Result after clear: Is empty = " << str.empty());
    }
}

// Test cases for MyString &operator+=(const MyString &rhs);
TEST_CASE("operator+= concatenates two strings", "[MyString]")
{
    SECTION("Concatenating with non-empty string")
    {
        INFO("Want to: Concatenate 'Hello' with ' World'");
        MyString str1("Hello");
        MyString str2(" World");
        str1 += str2;
        REQUIRE(str1 == "Hello World");
        INFO("Result after concatenation: \'" << str1 << "\'");
    }

    SECTION("Concatenating with empty string")
    {
        INFO("Want to: Concatenate 'Initial' with an empty string");
        MyString str1("Initial");
        MyString str2;
        str1 += str2;
        REQUIRE(str1 == "Initial");
        INFO("Result after concatenation: \'" << str1 << "\'");
    }

    SECTION("Chaining multiple concatenations")
    {
        INFO("Want to: Concatenate 'Start' with ' Middle' and ' End'");
        MyString str("Start");
        str += MyString(" Middle") += MyString(" End");
        REQUIRE(str == "Start Middle End");
        INFO("Result after concatenation: \'" << str << "\'");
    }
}

// Test cases for MyString &operator+=(const char *rhs);
TEST_CASE("operator+= appends C-style string", "[MyString]")
{
    SECTION("Appending to non-empty string")
    {
        INFO("Want to: Append ' World' to 'Hello'");
        MyString str("Hello");
        str += " World";
        REQUIRE(str == "Hello World");
        INFO("Result after append: \'" << str << "\'");
    }

    SECTION("Appending to empty string")
    {
        INFO("Want to: Append 'Appended' to an empty string");
        MyString str;
        str += "Appended";
        REQUIRE(str == "Appended");
        INFO("Result after append: \'" << str << "\'");
    }

    SECTION("Appending an empty C-style string")
    {
        INFO("Want to: Append an empty C-style string to 'Initial'");
        MyString str("Initial");
        str += "";
        REQUIRE(str == "Initial");
        INFO("Result after append: \'" << str << "\'");
    }
}

// Test cases for MyString &operator+=(const string &rhs);
TEST_CASE("operator+= appends std::string", "[MyString]")
{
    SECTION("Appending to non-empty string")
    {
        INFO("Want to: Append ' World' to 'Hello'");
        MyString str("Hello");
        str += std::string(" World");
        REQUIRE(str == "Hello World");
        INFO("Result after append: \'" << str << "\'");
    }

    SECTION("Appending to empty string")
    {
        INFO("Want to: Append 'Appended' to an empty string");
        MyString str;
        str += std::string("Appended");
        REQUIRE(str == "Appended");
        INFO("Result after append: \'" << str << "\'");
    }

    SECTION("Appending an empty std::string")
    {
        INFO("Want to: Append an empty std::string to 'Initial'");
        MyString str("Initial");
        str += std::string("");
        REQUIRE(str == "Initial");
        INFO("Result after append: \'" << str << "\'");
    }
}

// Test cases for MyString &operator=(const char *rhs);
TEST_CASE("operator= assigns C-style string", "[MyString]")
{
    SECTION("Assigning a non-empty C-style string")
    {
        INFO("Want to: Assign 'Assigned' to an empty string");
        MyString str;
        str = "Assigned";
        REQUIRE(str == "Assigned");
        INFO("Result after assignment: \'" << str << "\'");
    }

    SECTION("Assigning an empty C-style string")
    {
        INFO("Want to: Assign an empty C-style string to 'Previous'");
        MyString str("Previous");
        str = "";
        REQUIRE(str == "");
        INFO("Result after assignment: \'" << str << "\'");
    }

    SECTION("Reassigning to the same C-style string")
    {
        INFO("Want to: Reassign to the same C-style string for 'Initial'");
        MyString str("Initial");
        str = str.c_str();
        REQUIRE(str == "Initial");
        INFO("Result after assignment: \'" << str << "\'");
    }
}

// Test cases for MyString &operator=(const string &rhs);
TEST_CASE("operator= assigns std::string", "[MyString]")
{
    SECTION("Assigning a non-empty std::string")
    {
        INFO("Want to: Assign 'Assigned' to an empty string");
        MyString str;
        str = std::string("Assigned");
        REQUIRE(str == "Assigned");
        INFO("Result after assignment: \'" << str << "\'");
    }

    SECTION("Assigning an empty std::string")
    {
        INFO("Want to: Assign an empty std::string to 'Previous'");
        MyString str("Previous");
        str = std::string("");
        REQUIRE(str == "");
        INFO("Result after assignment: \'" << str << "\'");
    }
}
// Test cases for MyString &operator=(const char rhs);
TEST_CASE("operator= assigns single character", "[MyString]")
{
    SECTION("Assigning a non-empty string with a single character")
    {
        INFO("Want to: Assign 'X' to an empty string");
        MyString str;
        str = 'X';
        REQUIRE(str == "X");
        INFO("Result after assignment: \'" << str << "\'");
    }

    SECTION("Assigning an empty string with a single character")
    {
        INFO("Want to: Assign 'Y' to an empty string");
        MyString str("Previous");
        str = 'Y';
        REQUIRE(str == "Y");
        INFO("Result after assignment: \'" << str << "\'");
    }

    SECTION("Reassigning to the same character")
    {
        INFO("Want to: Reassign to the same character for 'Initial'");
        MyString str("Initial");
        str = str[0];
        REQUIRE(str == "I");
        INFO("Result after assignment: \'" << str << "\'");
    }
}

// Test cases for bool operator==(const MyString &rhs) const;
TEST_CASE("operator== checks equality", "[MyString]")
{
    SECTION("Equal strings")
    {
        INFO("Want to: Check equality of 'Equal' and 'Equal'");
        MyString str1("Equal");
        MyString str2("Equal");
        REQUIRE(str1 == str2);
        INFO("Result after comparison: Are equal = " << (str1 == str2));
    }

    SECTION("Non-equal strings")
    {
        INFO("Want to: Check non-equality of 'NotEqual' and 'Different'");
        MyString str1("NotEqual");
        MyString str2("Different");
        REQUIRE(!(str1 == str2));
        INFO("Result after comparison: Are equal = " << (str1 == str2));
    }

    SECTION("Comparison with an empty string")
    {
        INFO("Want to: Check non-equality of 'NotEmpty' and an empty string");
        MyString str("NotEmpty");
        REQUIRE(!(str == MyString()));
        INFO("Result after comparison: Are equal = " << (str == MyString()));
    }
}

// Test cases for bool operator!=(const MyString &rhs) const;
TEST_CASE("operator!= checks inequality", "[MyString]")
{
    SECTION("Equal strings")
    {
        INFO("Want to: Check non-equality of 'Equal' and 'Equal'");
        MyString str1("Equal");
        MyString str2("Equal");
        REQUIRE(!(str1 != str2));
        INFO("Result after comparison: Are not equal = " << (str1 != str2));
    }

    SECTION("Non-equal strings")
    {
        INFO("Want to: Check inequality of 'NotEqual' and 'Different'");
        MyString str1("NotEqual");
        MyString str2("Different");
        REQUIRE(str1 != str2);
        INFO("Result after comparison: Are not equal = " << (str1 != str2));
    }

    SECTION("Comparison with an empty string")
    {
        INFO("Want to: Check equality of 'NotEmpty' and an empty string");
        MyString str("NotEmpty");
        REQUIRE(str != MyString());
        INFO("Result after comparison: Are not equal = " << (str != MyString()));
    }
}
// Test cases for bool operator<(const MyString &rhs) const;
TEST_CASE("operator< checks less than", "[MyString]")
{
    SECTION("Less than")
    {
        INFO("Want to: Check 'Less' is less than 'More'");
        MyString str1("Less");
        MyString str2("More");
        REQUIRE(str1 < str2);
        INFO("Result after comparison: Is less than = " << (str1 < str2));
    }

    SECTION("Greater than")
    {
        INFO("Want to: Check 'Greater' is not less than 'Less'");
        MyString str1("Greater");
        MyString str2("Less");
        REQUIRE(!(str1 < str2));
        INFO("Result after comparison: Is less than = " << (str1 < str2));
    }

    SECTION("Equal strings")
    {
        INFO("Want to: Check 'Equal' is not less than 'Equal'");
        MyString str1("Equal");
        MyString str2("Equal");
        REQUIRE(!(str1 < str2));
        INFO("Result after comparison: Is less than = " << (str1 < str2));
    }
}

// Test cases for bool operator<=(const MyString &rhs) const;
TEST_CASE("operator<= checks less than or equal", "[MyString]")
{
    SECTION("Less than")
    {
        INFO("Want to: Check 'Less' is less than or equal to 'More'");
        MyString str1("Less");
        MyString str2("More");
        REQUIRE(str1 <= str2);
        INFO("Result after comparison: Is less than or equal = " << (str1 <= str2));
    }

    SECTION("Equal strings")
    {
        INFO("Want to: Check 'Equal' is less than or equal to 'Equal'");
        MyString str1("Equal");
        MyString str2("Equal");
        REQUIRE(str1 <= str2);
        INFO("Result after comparison: Is less than or equal = " << (str1 <= str2));
    }

    SECTION("Greater than")
    {
        INFO("Want to: Check 'Greater' is not less than or equal to 'Less'");
        MyString str1("Greater");
        MyString str2("Less");
        REQUIRE(!(str1 <= str2));
        INFO("Result after comparison: Is less than or equal = " << (str1 <= str2));
    }
}

// Test cases for bool operator>(const MyString &rhs) const;
TEST_CASE("operator> checks greater than", "[MyString]")
{
    SECTION("Greater than")
    {
        INFO("Want to: Check 'Greater' is greater than 'Less'");
        MyString str1("Greater");
        MyString str2("Less");
        REQUIRE(str1 > str2);
        INFO("Result after comparison: Is greater than = " << (str1 > str2));
    }

    SECTION("Less than")
    {
        INFO("Want to: Check 'Less' is not greater than 'More'");
        MyString str1("Less");
        MyString str2("More");
        REQUIRE(!(str1 > str2));
        INFO("Result after comparison: Is greater than = " << (str1 > str2));
    }

    SECTION("Equal strings")
    {
        INFO("Want to: Check 'Equal' is not greater than 'Equal'");
        MyString str1("Equal");
        MyString str2("Equal");
        REQUIRE(!(str1 > str2));
        INFO("Result after comparison: Is greater than = " << (str1 > str2));
    }
}

// Test cases for bool operator>=(const MyString &rhs) const;
TEST_CASE("operator>= checks greater than or equal", "[MyString]")
{
    SECTION("Greater than")
    {
        INFO("Want to: Check 'Greater' is greater than or equal to 'Less'");
        MyString str1("Greater");
        MyString str2("Less");
        REQUIRE(str1 >= str2);
        INFO("Result after comparison: Is greater than or equal = " << (str1 >= str2));
    }

    SECTION("Equal strings")
    {
        INFO("Want to: Check 'Equal' is greater than or equal to 'Equal'");
        MyString str1("Equal");
        MyString str2("Equal");
        REQUIRE(str1 >= str2);
        INFO("Result after comparison: Is greater than or equal = " << (str1 >= str2));
    }

    SECTION("Less than")
    {
        INFO("Want to: Check 'Less' is not greater than or equal to 'More'");
        MyString str1("Less");
        MyString str2("More");
        REQUIRE(!(str1 >= str2));
        INFO("Result after comparison: Is greater than or equal = " << (str1 >= str2));
    }
}

// Test cases for char &operator[](size_t index);
TEST_CASE("operator[] provides access to characters", "[MyString]")
{
    MyString str("AccessTest");

    SECTION("Accessing the first character")
    {
        INFO("Want to: Access the first character of 'AccessTest'");
        char &result = str[0];
        REQUIRE(result == 'A');
        INFO("Result of access: \'" << result << "\'");
    }

    SECTION("Accessing a middle character")
    {
        INFO("Want to: Access a middle character of 'AccessTest'");
        char &result = str[4];
        REQUIRE(result == 's');
        INFO("Result of access: \'" << result << "\'");
    }

    SECTION("Accessing the last character")
    {
        INFO("Want to: Access the last character of 'AccessTest'");
        char &result = str[str.length() - 1];
        REQUIRE(result == 't');
        INFO("Result of access: \'" << result << "\'");
    }
}

// Test cases for friend ostream &operator<<(ostream &os, const MyString &str);
TEST_CASE("operator<< writes MyString to ostream", "[MyString]")
{
    SECTION("Writing a non-empty string")
    {
        INFO("Want to: Write 'Hello' to an ostream");
        MyString str("Hello");
        std::ostringstream oss;
        oss << str;
        REQUIRE(oss.str() == "Hello");
        INFO("Result after writing: \'" << oss.str() << "\'");
    }

    SECTION("Writing an empty string")
    {
        INFO("Want to: Write an empty string to an ostream");
        MyString str;
        std::ostringstream oss;
        oss << str;
        REQUIRE(oss.str() == "");
        INFO("Result after writing: \'" << oss.str() << "\'");
    }

    SECTION("Chaining multiple writes")
    {
        INFO("Want to: Chain write 'Part1' and 'Part2' to an ostream");
        MyString str1("Part1");
        MyString str2("Part2");
        std::ostringstream oss;
        oss << str1 << " " << str2;
        REQUIRE(oss.str() == "Part1 Part2");
        INFO("Result after writing: \'" << oss.str() << "\'");
    }
}

// Test cases for friend istream &operator>>(istream &is, MyString &str);
TEST_CASE("operator>> reads MyString from istream", "[MyString]")
{
    SECTION("Reading a non-empty string")
    {
        INFO("Want to: Read a non-empty string from an istream");
        MyString str;
        std::istringstream iss("InputString");
        iss >> str;
        REQUIRE(str == "InputString");
        INFO("Result after reading: \'" << str << "\'");
    }

    SECTION("Reading an empty string")
    {
        INFO("Want to: Read an empty string from an istream");
        MyString str("Previous");
        std::istringstream iss("");
        iss >> str;
        REQUIRE(str == "");
        INFO("Result after reading: \'" << str << "\'");
    }

    SECTION("Chaining multiple reads")
    {
        INFO("Want to: Chain read 'Part1', 'Part2', and 'Part3' from an istream");
        MyString str1, str2, str3;
        std::istringstream iss("Part1 Part2 Part3");
        iss >> str1 >> str2 >> str3;
        REQUIRE(str1 == "Part1");
        REQUIRE(str2 == "Part2");
        REQUIRE(str3 == "Part3");
        INFO("Results after reading: \'" << str1 << "\', \'" << str2 << "\', \'" << str3 << "\'");
    }
}
#pragma endregion

#pragma endregion