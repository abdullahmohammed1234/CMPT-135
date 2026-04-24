// a4.cpp

/////////////////////////////////////////////////////////////////////////
//
// Student Info
// ------------
//
// Name : Abdalla Elboraei
// St.# : 301641695
// Email: ame16@sfu.ca
//
//
// Statement of Originality
// ------------------------
//
// All the code and comments below are my own original work. For any non-
// original work, I have provided citations in the comments with enough
// detail so that someone can see the exact source and extent of the
// borrowed work.
//
// In addition, I have not shared this work with anyone else, and I have
// not seen solutions from other students, tutors, websites, books,
// etc.
//
/////////////////////////////////////////////////////////////////////////

#include "a4.h" // no other includes are allowed!

using namespace std;

//
// Put your implementations of the functions specified in "a4.h" here.
//

// Returns 1^2 + 2^2 + ... + n^2 using recursion
int sum_of_squares(int n)
{
    if (n == 0) // base case: sum of squares of first 0 numbers is 0
    {
        return 0;
    }
    else
    {
        return n * n + sum_of_squares(n - 1); // recursive case: n^2 + sum of squares of first n-1 numbers
    }
}

void sum_of_squares_test()
{
    cout << "sum_of_squares_test() called ... ";
    assert(sum_of_squares(0) == 0);
    assert(sum_of_squares(1) == 1);              // 1²
    assert(sum_of_squares(2) == 1 + 4);          // 5
    assert(sum_of_squares(3) == 1 + 4 + 9);      // 14
    assert(sum_of_squares(4) == 1 + 4 + 9 + 16); // 30
    assert(sum_of_squares(5) == 55);
    cout << "done: all tests passed\n";
}

// Returns nth term of sequence: 3, 7, 15, 31, ...
int strange_seq(int n)
{
    if (n == 1) // base case: the first number of the sequence is 3
    {
        return 3;
    }
    else
    {
        return 2 * strange_seq(n - 1) + 1; // recursive case: nth number is twice the (n-1)th number plus 1
    }
}

void strange_seq_test()
{
    cout << "strange_seq_test() called ... ";
    assert(strange_seq(1) == 3);
    assert(strange_seq(2) == 7);
    assert(strange_seq(3) == 15);
    assert(strange_seq(4) == 31);
    assert(strange_seq(5) == 63);
    cout << "done: all tests passed\n";
}

// Returns true if s is a string of only '0', '1', and '2' characters, false otherwise
bool is_ternary(const string &s)
{
    if (s == "") // base case: empty string is considered a ternary string
    {
        return true;
    }
    else
    {
        char first = s[0];
        if (first != '0' && first != '1' && first != '2')
        {
            return false; // if the first character is not '0', '1', or '2', return false
        }
        else
        {
            return is_ternary(s.substr(1)); // recursive case: check the rest of the string
        }
    }
}

void is_ternary_test()
{
    cout << "is_ternary_test() called ... ";
    assert(is_ternary("") == true);
    assert(is_ternary("0") == true);
    assert(is_ternary("1") == true);
    assert(is_ternary("2") == true);
    assert(is_ternary("2011120") == true);
    assert(is_ternary(" ") == false);
    assert(is_ternary("o") == false);
    assert(is_ternary("x") == false);
    assert(is_ternary(" 2") == false);
    assert(is_ternary("2011 120") == false);
    assert(is_ternary("3") == false);
    cout << "done: all tests passed\n";
}

// Helper function that checks if a string consists of only digits
bool is_digits(const string &s)
{
    if (s == "") // base case: empty string is considered to consist of only digits
    {
        return true;
    }
    if (s[0] < '0' || s[0] > '9')
    {
        return false; // if the first character is not a digit, return false
    }
    return is_digits(s.substr(1)); // recursive case: check the rest of the string
}

// Returns true if s is a string that represents an integer (e.g., "123", "-45"), false otherwise
bool is_int(const string &s)
{
    if (s == "") // base case: empty string cannot represent an integer
    {
        return false;
    }
    if (s[0] == '-') // if the first character is a minus sign, check if the rest of the string consists of digits
    {
        if (s.size() == 1)
        {
            return false; // if the string is just a minus sign, it cannot represent an integer
        }
        return is_digits(s.substr(1)); // recursive case: check the rest of the string after the minus sign
    }
    return is_digits(s);
}

void is_int_test()
{
    cout << "is_int_test() called ... ";
    assert(is_int("911") == true);
    assert(is_int("-23") == true);
    assert(is_int("0") == true);
    assert(is_int("000") == true);
    assert(is_int("-007") == true);
    assert(is_int("19346") == true);
    assert(is_int("") == false);
    assert(is_int("-") == false);
    assert(is_int("--") == false);
    assert(is_int("0 ") == false);
    assert(is_int(" 911") == false);
    assert(is_int("24e5") == false);
    assert(is_int("782 2") == false);
    assert(is_int("+32") == false);
    assert(is_int("3.14") == false);
    cout << "done: all tests passed\n";
}

// Returns a copy of s with leading and trailing spaces removed
string strip(const string &s)
{
    if (s == "") // base case: empty string remains empty after stripping
    {
        return "";
    }
    if (s[0] == ' ') // if the first character is a space, remove it and recursively strip the rest of the string
    {
        return strip(s.substr(1));
    }
    if (s[s.size() - 1] == ' ')
    {
        return strip(s.substr(0, s.size() - 1)); // if the last character is a space, remove it and recursively strip the rest of the string
    }
    return s; // if the first and last characters are not spaces, return the string as is
}

void strip_test()
{
    cout << "strip_test() called ... ";
    assert(strip("") == "");
    assert(strip(" ") == "");
    assert(strip("     ") == "");
    assert(strip("abc") == "abc");
    assert(strip(" abc") == "abc");
    assert(strip("abc ") == "abc");
    assert(strip("  abc  ") == "abc");
    assert(strip("  ab c  d ") == "ab c  d");
    cout << "done: all tests passed\n";
}

// Helper function that sums negative numbers in vector recursively
int sum_neg_helper(const vector<int> &v, int i)
{
    if (i == v.size()) // base case: if we've reached the end of the vector, return 0
    {
        return 0;
    }
    if (v[i] < 0)
    {
        return v[i] + sum_neg_helper(v, i + 1); // if the current number is negative, add it to the sum of negative numbers in the rest of the vector
    }
    return sum_neg_helper(v, i + 1); // if the current number is not negative, just continue checking the rest of the vector
}

// Returns the sum of all negative numbers in the vector v
int sum_neg(const vector<int> &v)
{
    return sum_neg_helper(v, 0); // start the recursive helper function with index 0
}

void sum_neg_test()
{
    cout << "sum_neg_test() called ... ";
    vector<int> v1 = {};
    assert(sum_neg(v1) == 0);
    vector<int> v2 = {1, 2, 3};
    assert(sum_neg(v2) == 0);
    vector<int> v3 = {-1, -2, -3};
    assert(sum_neg(v3) == -6);
    vector<int> v4 = {1, -2, 3, -4, 5};
    assert(sum_neg(v4) == -6);
    vector<int> v5 = {0, -1, 2, -3, 0};
    assert(sum_neg(v5) == -4);
    cout << "done: all tests passed\n";
}

// Helper function that fills result vector recursively
void max_vec_helper(const vector<int> &a, const vector<int> &b, int i, vector<int> &result)
{
    if (i == a.size()) // base case: if we've reached the end of the vectors, return
    {
        return;
    }
    if (a[i] > b[i]) // if the current element of vector a is greater than the corresponding element of vector b, add it to the result vector
    {
        result.push_back(a[i]);
    }
    else
    {
        result.push_back(b[i]); // if the current element of vector b is greater than or equal to the corresponding element of vector a, add it to the result vector
    }
    max_vec_helper(a, b, i + 1, result); // recursive case: continue checking the rest of the vectors
}

// Returns a vector where each element is the maximum of the corresponding elements in vectors a and b
vector<int> max_vec(const vector<int> &a, const vector<int> &b)
{
    assert(a.size() == b.size());
    assert(a.size() > 0);
    vector<int> result;
    result.reserve(a.size());
    max_vec_helper(a, b, 0, result); // start the recursive helper function with index 0 and an empty result vector
    return result;
}

void max_vec_test()
{
    cout << "max_vec_test() called ... ";
    vector<int> a1 = {3, 4, 1};
    vector<int> b1 = {2, 5, 2};
    vector<int> r1 = {3, 5, 2};
    assert(max_vec(a1, b1) == r1);
    vector<int> a2 = {1};
    vector<int> b2 = {9};
    vector<int> r2 = {9};
    assert(max_vec(a2, b2) == r2);
    vector<int> a3 = {-1, -5, 3};
    vector<int> b3 = {-2, -3, 2};
    vector<int> r3 = {-1, -3, 3};
    assert(max_vec(a3, b3) == r3);
    cout << "done: all tests passed\n";
}

// Helper function that counts occurrences of s in vector v recursively
int count_helper(const vector<string> &v, const string &s, int i)
{
    if (i == v.size()) // base case: if we've reached the end of the vector, return 0
    {
        return 0;
    }
    if (v[i] == s)
    {
        return 1 + count_helper(v, s, i + 1); // if the current element of the vector is equal to s, add 1 to the count of occurrences in the rest of the vector
    }
    return count_helper(v, s, i + 1); // if the current element of the vector is not equal to s, just continue checking the rest of the vector
}

// Returns the number of occurrences of string s in vector v
int count(const vector<string> &v, const string &s)
{
    return count_helper(v, s, 0); // start the recursive helper function with index 0
}

void count_test()
{
    cout << "count_test() called ... ";
    vector<string> v1 = {};
    assert(count(v1, "a") == 0);
    vector<string> v2 = {"a", "b", "c"};
    assert(count(v2, "a") == 1);
    assert(count(v2, "x") == 0);
    vector<string> v3 = {"a", "a", "a"};
    assert(count(v3, "a") == 3);
    vector<string> v4 = {"hi", "hello", "hi", "test"};
    assert(count(v4, "hi") == 2);
    cout << "done: all tests passed\n";
}

// Helper function that zips two strings together recursively
vector<string> zip_helper(const string &s, const string &t, int i)
{
    if (i == s.size()) // base case: if we've reached the end of the strings, return an empty vector
    {
        return {};
    }
    vector<string> result;
    string pair = string(1, s[i]) + string(1, t[i]);
    result.push_back(pair);
    vector<string> rest = zip_helper(s, t, i + 1); // recursive case: create a pair of the current characters from both strings and add it to the result vector, then continue zipping the rest of the strings
    result.insert(result.end(), rest.begin(), rest.end());
    return result;
}

// Returns a vector of strings where each element is a pair of corresponding characters from strings s and t (e.g., zip("abc", "xyz") returns {"ax", "by", "cz"})
vector<string> zip(const string &s, const string &t)
{
    assert(s.size() == t.size());
    return zip_helper(s, t, 0); // start the recursive helper function with index 0
}

void zip_test()
{
    cout << "zip_test() called ... ";
    vector<string> r1 = zip("abc", "xyz");
    vector<string> expected1 = {"ax", "by", "cz"};
    assert(r1 == expected1);
    vector<string> r2 = zip("", "");
    vector<string> expected2 = {};
    assert(r2 == expected2);
    vector<string> r3 = zip("a", "b");
    vector<string> expected3 = {"ab"};
    assert(r3 == expected3);
    vector<string> r4 = zip("hi", "yo");
    vector<string> expected4 = {"hy", "io"};
    assert(r4 == expected4);
    cout << "done: all tests passed\n";
}

// Helper function that joins strings in vector v with separator sep recursively
string join_helper(const vector<string> &v, const string &sep, int i)
{
    if (i == v.size()) // base case: if we've reached the end of the vector, return an empty string
    {
        return "";
    }
    if (i == v.size() - 1)
    {
        return v[i];
    }
    return v[i] + sep + join_helper(v, sep, i + 1); // recursive case: join the current string with the separator and the result of joining the rest of the vector
}

// Returns a string that is the result of joining all the strings in vector v with separator sep (e.g., join({"a", "b", "c"}, ", ") returns "a, b, c")
string join(const vector<string> &v, const string &sep)
{
    return join_helper(v, sep, 0); // start the recursive helper function with index 0
}

void join_test()
{
    cout << "join_test() called ... ";
    vector<string> v1 = {};
    assert(join(v1, ", ") == "");
    vector<string> v2 = {"one"};
    assert(join(v2, ", ") == "one");
    vector<string> v3 = {"up", "dog"};
    assert(join(v3, ", ") == "up, dog");
    vector<string> v4 = {"cat", "dog", "house"};
    assert(join(v4, ", ") == "cat, dog, house");
    vector<string> v5 = {"he", "we", "see"};
    assert(join(v5, "-") == "he-we-see");
    assert(join(v5, "") == "hewesee");
    cout << "done: all tests passed\n";
}

//
// Don't put main() in this file. It goes in a4_main.cpp. This file should be
// separately compiled and then linked using the makefile.
//
