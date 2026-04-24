// a2.cpp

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
// original work, I have provided citations in the comments with enough detail
// so that someone can see the exact source and extent of the borrowed work.
//
// In addition, I have not shared this work with anyone else, and I have not
// seen solutions from other students, tutors, websites, books, etc.
//
/////////////////////////////////////////////////////////////////////////

//
// These are the only permitted includes: don't include anything else.
//

#include "cmpt_error.h"
#include <algorithm>
#include <cassert>
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

// str_vec
// A simplified vector-like dynamic array of strings.
// Manages its own dynamic memory using new[] and delete[].
// Supports resizing, copying, and various mutating/non-mutating operations.

class str_vec
{
  string *data; // dynamically allocated array of strings
  size_t sz;    // number of elements currently stored
  size_t cap;   // size of the underlying allocated array

public:
  // Default constructor
  // Creates an empty str_vec with capacity 10.
  str_vec()
  {
    sz = 0;
    cap = 10;
    data = new string[cap];
  }

  str_vec(string *d, size_t s, size_t c) : data(new string[c]), sz(s), cap(c)
  {
    if (d != nullptr)
    {
      for (size_t i = 0; i < s; i++)
      {
        data[i] = d[i];
      }
    }
  }

  // Fill constructor
  // Creates a str_vec of size n where each element is s.
  // Throws an error if n < 1.
  str_vec(int n, const string &s)
  {
    if (n < 1)
    {
      cmpt::error("str_vec(n, s): n must be at least 1");
    }

    sz = n;
    cap = n;
    data = new string[cap];
    for (int i = 0; i < n; i++)
    {
      data[i] = s;
    }
  }

  // Copy constructor
  // Creates a deep copy of another str_vec.
  str_vec(const str_vec &other)
  {
    sz = other.sz;
    cap = other.cap;
    data = new string[cap];
    for (size_t i = 0; i < sz; i++)
    {
      data[i] = other.data[i];
    }
  }

  // Array constructor
  // Creates a str_vec from a const char* array of size n.

  str_vec(const char *arr[], int n)
  {
    if (n < 1)
    {
      cmpt::error("str_vec(arr, n): n must be at least 1");
    }
    sz = n;
    cap = n;
    data = new string[cap];
    for (int i = 0; i < sz; i++)
    {
      data[i] = arr[i];
    }
  }

  string join(const string &sep) const
  {
    if (sz == 0)
    {
      return "";
    }
    string result = "{";
    for (size_t i = 0; i < sz; i++)
    {
      result += "\"";
      result += data[i];
      result += "\"";
      if (i + 1 < sz)
      {
        result += sep;
      }
    }
    result += "}";
    return result;
  }

  string to_str() const
  {
    if (sz == 0)
    {
      return "";
    }
    string result = "{";
    for (size_t i = 0; i < sz; i++)
    {
      result += "\"";
      result += data[i];
      result += "\"";
      if (i + 1 < sz)
      {
        result += ", ";
      }
    }
    result += "}";
    return result;
  }

  void print() const
  {
    cout << to_str();
  }

  void println() const
  {
    cout << to_str() << "\n";
  }

  // ===== Accessor Methods (const) =====

  size_t size() const
  {
    return sz;
  }

  size_t length() const
  {
    return sz;
  }

  size_t capacity() const
  {
    return cap;
  }

  string get(int i) const
  {
    if (i < 0 || i >= static_cast<int>(sz))
    {
      cmpt::error("get(i): index out of bounds");
    }
    return data[i];
  }

  void set(int i, const string &s)
  {
    if (i < 0 || i >= static_cast<int>(sz))
    {
      cmpt::error("set(i, s): index out of bounds");
    }
    data[i] = s;
  }

  double pct_used() const
  {
    if (cap == 0)
    {
      return 0.0;
    }
    return static_cast<double>(sz) / cap;
  }

  void append(const string &s)
  {
    if (sz >= cap)
    {
      cap *= 2;
      string *newData = new string[cap];
      for (size_t i = 0; i < sz; i++)
      {
        newData[i] = data[i];
      }
      delete[] data;
      data = newData;
    }
    data[sz] = s;
    sz++;
  }

  void append(const str_vec &sv)
  {
    if (sv.sz == 0)
    {
      return;
    }
    size_t oldSize = sz;
    while (sz + sv.sz > cap)
    {
      cap *= 2;
    }
    string *newData = nullptr;
    if (cap != oldSize)
    {
      newData = new string[cap];
      for (size_t i = 0; i < oldSize; i++)
      {
        newData[i] = data[i];
      }
      delete[] data;
      data = newData;
    }
    for (size_t i = 0; i < sv.sz; i++)
    {
      data[oldSize + i] = sv.data[i];
    }
    sz += sv.sz;
  }

  void pluralize_all()
  {
    for (size_t i = 0; i < sz; i++)
    {
      string &s = data[i];
      if (s.empty())
      {
        continue;
      }
      char last = s[s.size() - 1];
      if (last == 's')
      {
        continue;
      }
      else if (last == 'y')
      {
        s.pop_back();
        s += "ies";
      }
      else
      {
        s += "s";
      }
    }
  }

  void remove_first(const string &s)
  {
    int index = -1;
    for (size_t i = 0; i < sz; i++)
    {
      if (data[i] == s)
      {
        index = static_cast<int>(i);
        break;
      }
    }
    if (index == -1)
    {
      return;
    }
    for (size_t i = index; i + 1 < sz; i++)
    {
      data[i] = data[i + 1];
    }
    sz--;
  }

  void remove_if_in(const str_vec &other)
  {
    if (other.sz == 0 || sz == 0)
    {
      return;
    }
    size_t write = 0;
    for (size_t read = 0; read < sz; read++)
    {
      bool found = false;
      for (size_t j = 0; j < other.sz; j++)
      {
        if (data[read] == other.data[j])
        {
          found = true;
          break;
        }
      }
      if (!found)
      {
        data[write] = data[read];
        write++;
      }
    }
    sz = write;
  }

  void compress()
  {
    if (cap == sz)
    {
      return;
    }
    string *newData = new string[sz];
    for (int i = 0; i < sz; i++)
    {
      newData[i] = data[i];
    }
    delete[] data;
    data = newData;
    cap = sz;
  }

  void sort()
  {
    std::sort(data, data + sz);
  }

  void clear()
  {
    sz = 0;
  }

  // Destructor
  // Deallocates the dynamic memory used by the str_vec.
  ~str_vec()
  {
    delete[] data;
  }

}; // class str_vec

// ===== Non-member Operators =====

bool operator==(const str_vec &a, const str_vec &b)
{
  if (a.size() != b.size())
  {
    return false;
  }
  for (int i = 0; i < a.size(); i++)
  {
    if (a.get(i) != b.get(i))
    {
      return false;
    }
  }
  return true;
}

bool operator!=(const str_vec &a, const str_vec &b)
{
  return !(a == b);
}

// ... put test functions here ...

void testStrVecConstructor()
{
  str_vec sv(nullptr, 0, 10);
  assert(sv.size() == 0);
  assert(sv.capacity() == 10);
  cout << "testStrVecConstructor: \n"
       << "size = " << sv.size() << "\n"
       << "capacity = " << sv.capacity() << "\n";
}

void testDestructor()
{
  str_vec strVr = str_vec(nullptr, 0, 10);
  cout << "testDestructor() completed (check with valgrind)\n";
}

void testFillConstructor()
{
  str_vec v1(5, "cat");
  assert(v1.size() == 5);
  assert(v1.capacity() >= 5);

  str_vec v2(3, "a");
  for (int i = 0; i < v2.size(); i++)
  {
    assert(v2.get(i) == "a");
  }

  str_vec v3(2, "hello world");
  assert(v3.get(0) == "hello world");
  assert(v3.get(1) == "hello world");

  str_vec v4(4, "xxxxx");
  for (int i = 0; i < 4; i++)
  {
    assert(v4.get(i) == "xxxxx");
  }

  // str_vec v5(0, "empty");

  cout << "testFillConstructor() passed\n";
}

void testCopyConstructor()
{
  str_vec a(5, "cat");
  str_vec b(a);
  assert(b.size() == a.size());
  assert(b.capacity() == a.capacity());
  for (int i = 0; i < 5; i++)
  {
    assert(b.get(i) == a.get(i));
    assert(b.get(i) == "cat");
  }
  a.get(0) = "dog";
  assert(b.get(0) == "cat");
  cout << "testCopyConstructor() passed\n";
}

void testArrayConstructor()
{
  const char *arr1[] = {"apple", "banana", "cherry"};
  str_vec v1(arr1, 3);
  assert(v1.size() == 3);
  assert(v1.get(0) == "apple");
  assert(v1.get(1) == "banana");
  assert(v1.get(2) == "cherry");

  const char *arr2[] = {"a"};
  str_vec v2(arr2, 1);
  assert(v2.size() == 1);
  assert(v2.get(0) == "a");

  const char *arr3[] = {""};
  str_vec v3(arr3, 1);
  assert(v3.get(0) == "");

  const char *arr4[] = {"hello world", "cmpt 135"};
  str_vec v4(arr4, 2);
  assert(v4.get(0) == "hello world");
  assert(v4.get(1) == "cmpt 135");

  const char *arr5[] = {"cat", "dog"};
  str_vec v5(arr5, 2);
  arr5[0] = "mouse";
  assert(v5.get(0) == "cat");

  cout << "testArrayConstructor() passed\n";
}

void testSizeLength()
{
  str_vec a;
  assert(a.size() == 0);
  assert(a.length() == 0);

  str_vec b(10, "dog");
  assert(b.size() == 10);
  assert(b.length() == 10);

  cout << "testSizeLength() passed\n";
}

void testCapacityUsed()
{
  str_vec a;
  assert(a.capacity() == 10);

  str_vec b(3, "cat");
  assert(b.capacity() >= 3);

  const char *arr[] = {"a", "b", "c", "d"};
  str_vec c(arr, 4);
  assert(c.capacity() >= 4);

  cout << "testCapacityUsed() passed\n";
}

void testPctUsed()
{
  str_vec a;
  assert(a.pct_used() == 0.0);

  str_vec b(5, "cat");
  assert(b.pct_used() == 1.0);

  const char *arr[] = {"a", "b", "c"};
  str_vec c(arr, 3);
  assert(c.pct_used() == 1.0);

  cout << "testPctUsed() passed\n";
}

void testJoin()
{
  str_vec a;
  assert(a.join(", ") == "");

  const char *arr1[] = {"cat", "dog", "owl"};
  str_vec b(arr1, 3);
  assert(b.join(", ") == "{\"cat\", \"dog\", \"owl\"}");
  assert(b.join(" ") == "{\"cat\" \"dog\" \"owl\"}");
  assert(b.join("--") == "{\"cat\"--\"dog\"--\"owl\"}");

  assert(b.join("") == "{\"cat\"\"dog\"\"owl\"}");

  str_vec c(1, "cat");
  assert(c.join(", ") == "{\"cat\"}");

  cout << "testJoin() passed\n";
}

void testToStr()
{

  str_vec a;
  assert(a.to_str() == "");

  str_vec b(1, "cat");
  assert(b.to_str() == "{\"cat\"}");

  const char *arr[] = {"red", "white", "yellow"};
  str_vec c(arr, 3);
  assert(c.to_str() == "{\"red\", \"white\", \"yellow\"}");

  const char *arr2[] = {"hello world", "cmpt 135"};
  str_vec d(arr2, 2);
  assert(d.to_str() == "{\"hello world\", \"cmpt 135\"}");

  cout << "testToStr() passed\n";
}

void testGet()
{
  str_vec a(3, "car");
  assert(a.get(0) == "car");
  assert(a.get(1) == "car");
  assert(a.get(2) == "car");

  a.set(1, "bus");
  assert(a.get(1) == "bus");

  // a.get(-1);
  // a.get(4);

  cout << "testGet() passed\n";
}

void testSet()
{
  str_vec a(3, "cat");

  a.set(0, "dog");
  assert(a.get(0) == "dog");

  a.set(2, "owl");
  assert(a.get(2) == "owl");

  a.set(1, "");
  assert(a.get(1) == "");

  a.set(1, "hello world");
  assert(a.get(1) == "hello world");

  // a.set(-1, "bad");
  // a.set(3, "bad");

  cout << "testSet() passed\n";
}

void testAppendString()
{
  str_vec a;

  a.append("apple");
  assert(a.size() == 1);
  assert(a.get(0) == "apple");

  a.append("orange");
  assert(a.size() == 2);
  assert(a.get(1) == "orange");

  a.append("");
  assert(a.size() == 3);
  assert(a.get(2) == "");

  cout << "testAppendString() passed\n";
}

void testAppendStrVec()
{
  str_vec a;
  a.append("apple");
  a.append("orange");

  str_vec fruit;
  fruit.append("pear");
  fruit.append("banana");

  a.append(fruit);

  assert(a.size() == 4);
  assert(a.get(2) == "pear");
  assert(a.get(3) == "banana");

  a.append(a);
  assert(a.size() == 8);
  assert(a.get(4) == "apple");
  assert(a.get(7) == "banana");

  cout << "testAppendStrVec() passed\n";
}

void testPluralizeAll()
{
  const char *arr1[] = {"baby", "hat", "dogs", "27"};
  str_vec a(arr1, 4);
  a.pluralize_all();
  assert(a.get(0) == "babies");
  assert(a.get(1) == "hats");
  assert(a.get(2) == "dogs");
  assert(a.get(3) == "27s");

  const char *arr2[] = {""};
  str_vec b(arr2, 1);
  b.pluralize_all();
  assert(b.get(0) == "");

  const char *arr3[] = {"baby", "city"};
  str_vec c(arr3, 2);
  c.pluralize_all();
  assert(c.get(0) == "babies");
  assert(c.get(1) == "cities");

  const char *arr4[] = {"cats", "dogs"};
  str_vec d(arr4, 2);
  d.pluralize_all();
  assert(d.get(0) == "cats");
  assert(d.get(1) == "dogs");

  const char *arr5[] = {"a", "y", "s", "toy"};
  str_vec e(arr5, 4);
  e.pluralize_all();
  assert(e.get(0) == "as");
  assert(e.get(1) == "ies");
  assert(e.get(2) == "s");
  assert(e.get(3) == "toies");

  cout << "testPluralizeAll() passed\n";
}

void testRemoveFirst()
{

  const char *arr1[] = {"pet", "hat", "shoe", "hat"};
  str_vec a(arr1, 4);
  a.remove_first("hat");
  assert(a.size() == 3);
  assert(a.get(0) == "pet");
  assert(a.get(1) == "shoe");
  assert(a.get(2) == "hat");

  const char *arr2[] = {"cat", "dog", "owl"};
  str_vec b(arr2, 3);
  b.remove_first("cat");
  assert(b.size() == 2);
  assert(b.get(0) == "dog");
  assert(b.get(1) == "owl");

  const char *arr3[] = {"cat", "dog", "owl"};
  str_vec c(arr3, 3);
  c.remove_first("owl");
  assert(c.size() == 2);
  assert(c.get(0) == "cat");
  assert(c.get(1) == "dog");

  const char *arr4[] = {"cat", "dog"};
  str_vec d(arr4, 2);
  d.remove_first("mouse");
  assert(d.size() == 2);
  assert(d.get(0) == "cat");
  assert(d.get(1) == "dog");

  const char *arr5[] = {"a", "b", "b", "b"};
  str_vec e(arr5, 4);
  e.remove_first("b");
  assert(e.size() == 3);
  assert(e.get(0) == "a");
  assert(e.get(1) == "b");
  assert(e.get(2) == "b");

  cout << "testRemoveFirst() passed\n";
}

void testRemoveIfIn()
{
  const char *arr1[] = {"hat", "book", "hat", "house", "book"};
  const char *arr2[] = {"house", "book"};
  str_vec a(arr1, 5);
  str_vec other(arr2, 2);

  a.remove_if_in(other);

  assert(a.size() == 2);
  assert(a.get(0) == "hat");
  assert(a.get(1) == "hat");

  const char *arr3[] = {"cat", "dog"};
  const char *arr4[] = {"mouse"};
  str_vec b(arr3, 2);
  str_vec c(arr4, 1);
  b.remove_if_in(c);
  assert(b.size() == 2);
  assert(b.get(0) == "cat");
  assert(b.get(1) == "dog");

  const char *arr5[] = {"a", "b", "c"};
  const char *arr6[] = {"a", "b", "c"};
  str_vec d(arr5, 3);
  str_vec e(arr6, 3);
  d.remove_if_in(e);
  assert(d.size() == 0);

  const char *arr7[] = {"x", "y", "z", "y"};
  const char *arr8[] = {"y", "y"};
  str_vec f(arr7, 4);
  str_vec g(arr8, 2);
  f.remove_if_in(g);
  assert(f.size() == 2);
  assert(f.get(0) == "x");
  assert(f.get(1) == "z");

  cout << "testRemoveIfIn() passed\n";
}

void testClear()
{
  str_vec arr;

  arr.append("a");
  arr.append("b");
  arr.append("c");

  arr.clear();

  assert(arr.size() == 0);
  assert(arr.capacity() == 10); // capacity unchanged

  std::cout << "testClear() passed!\n";
}

void testCompress()
{
  str_vec arr;

  arr.append("a");
  arr.append("b");

  arr.compress();

  assert(arr.size() == 2);
  assert(arr.capacity() == 2);
  assert(arr.get(0) == "a");
  assert(arr.get(1) == "b");

  std::cout << "testCompress() passed!\n";
}

void testOperatorEqual()
{
  str_vec a(3, "cat");
  str_vec b(3, "cat");

  assert(a == b); // identical

  a.set(0, "feline");

  assert(!(a == b)); // different element

  std::cout << "testOperatorEqual() passed!\n";
}

void testOperatorNotEqual()
{
  str_vec a(3, "cat");
  str_vec b(3, "cat");

  assert(!(a != b)); // identical

  a.set(1, "lion");

  assert(a != b); // now different

  std::cout << "testOperatorNotEqual() passed!\n";
}

void testSort()
{
  str_vec a;

  a.append("hat");
  a.append("dog");
  a.append("cat");
  a.append("house");

  assert(a.to_str() == "{\"hat\", \"dog\", \"cat\", \"house\"}");

  a.sort();

  assert(a.to_str() == "{\"cat\", \"dog\", \"hat\", \"house\"}");

  std::cout << "testSort() passed!\n";
}

//
// This is a test function that you can use to help test your str_vec class when
// it's done. You don't need to use it, and you can change it in any way you
// like.
//

// void austen_test()
// {
//   str_vec a("austenPride.txt");
//   a.sort();
//   cout << "\n";

//   const string correct_first_word = "\"'After";

//   if (a.get(0) != correct_first_word)
//   {
//     cout << "!!Error!!\n";
//     cout << "word return be a.get(0): " << quote(a.get(0))
//          << "\n";
//     cout << "     correct first word: " << quote(correct_first_word)
//          << "\n";
//   }
//   else
//   {
//     cout << "alphabetically first word: " << quote(a.get(0)) << "\n";
//   }

//   const int correct_word_count = 124580;
//   if (a.size() != correct_word_count)
//   {
//     cout << "!!Error!!\n";
//     cout << "word count returned by a.size(): " << a.size()
//          << "\n";
//     cout << "             correct word count: " << correct_word_count
//          << "\n";
//   }
//   else
//   {
//     cout << "word count: " << a.size() << "\n";
//   }
// }

int main()
{
  cout << "Assignment 2 ... \n";

  //
  // ... put code that calls your test functions here ...
  //
  testStrVecConstructor();
  testDestructor();
  testFillConstructor();
  testCopyConstructor();
  testArrayConstructor();
  testSizeLength();
  testCapacityUsed();
  testPctUsed();
  testJoin();
  testToStr();
  testGet();
  testSet();
  testAppendString();
  testAppendStrVec();
  testPluralizeAll();
  testRemoveFirst();
  testRemoveIfIn();
  testCompress();
  testOperatorEqual();
  testOperatorNotEqual();
  testSort();
  testClear();
}
