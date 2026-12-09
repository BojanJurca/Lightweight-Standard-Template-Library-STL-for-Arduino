/*
 * Lightweight STL
 *
 * Copyright (C) 2026 Bojan Jurca
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * lstd::list test
 */


#include <iostream.h>
#include <list.h>
#include <Cstring.h>
#include <algorithm.h>
using namespace lstd;


// Select which tests to run.

#define TEST_DEFAULT_CONSTRUCTOR
#define TEST_CONSTRUCTOR_WITH_ALLOCATOR
// #define TEST_CONSTRUCTOR_WITH_DEFAULT_ELEMENTS
// #define TEST_CONSTRUCTOR_WITH_ELEMENTS
#define TEST_CONSTRUCTOR_FROM_INITIALIZER_LIST
#define TEST_COPY_CONSTRUCTOR
#define TEST_MOVE_CONSTRUCTOR
#define TEST_COPY_ASSIGNMENT
#define TEST_MOVE_ASSIGNMENT
#define TEST_ASSIGNMENT_FROM_INITIALIZER_LIST
#define TEST_PUSH_POP
#define TEST_INSERT_ERASE
#define TEST_PERFORMANCE
// #define TEST_TRIVIAL_OPTIMIZATION
#define TEST_AGORITHM
#define TEST_WITH_STD

#ifdef TEST_CONSTRUCTOR_WITH_ALLOCATOR
template<typename T>
class customAllocator {
public:

  T* allocate(size_t n) {
    cout << "         Allocating " << n * sizeof(T) << " bytes for " << n << " elements ...\n";
    void* p = malloc(n * sizeof(T));
    return static_cast<T*>(p);
  }

  void deallocate(T* ptr, size_t n) {
    cout << "         Deallocating memory of " << n << " elements ...\n";
    free(ptr);
  }

  T* reallocate(T* ptr, size_t n) {
    cout << "         Reallocating memory for " << n << " elements ...\n";
    void* p = realloc(ptr, n * sizeof(T));
    return static_cast<T*>(p);
  }
};
#endif

#ifdef TEST_AGORITHM
template<typename T>
struct reverseCompare {
  bool operator()(const T& a,
                  const T& b) const {
    return a > b;
  }
};
#endif

#ifdef TEST_WITH_STD
#ifndef ARDUINO_ARCH_AVR
#include <list>
#endif
#endif


void setup() {
  cout << "----- list tests -----\n";

#ifdef TEST_DEFAULT_CONSTRUCTOR
  cout << "\n   1. default constructor\n";
  {
    // trivially copyable data types
    list<int> l;
    cout << "         " << l << endl;
  }
  {
    // non-trivially copyable data types
    list<String> l;
    cout << "         " << l << endl;
  }
  {
    // list of lists
    list<list<String>> v;
    cout << "         " << v << endl;
  }
#endif

#ifdef TEST_CONSTRUCTOR_WITH_ALLOCATOR
  cout << "\n   2. constructor with custom allocator\n";
  {
    // trivially copyable data types
    list<int, customAllocator> l;
    for (int i = 0; i < 5; i++)
      l.push_back(i);
    for (int i = -1; i > -5; i--)
      l.push_front(i);
    cout << "         " << l << endl;
  }
  {
    // non-trivially copyable data types
    list<String, customAllocator> l;
    for (int i = 0; i < 5; i++)
      l.push_back(String(i));
    for (int i = -1; i > -5; i--)
      l.push_front(String(i));
    cout << "         " << l << endl;
  }
  cout << "         Destructor got tested as well\n";
#endif

#ifdef TEST_CONSTRUCTOR_WITH_DEFAULT_ELEMENTS
  // not available
#endif

#ifdef TEST_CONSTRUCTOR_WITH_ELEMENTS
  // not available
#endif

#ifdef TEST_COPY_CONSTRUCTOR
  cout << "\n   5. copy constructor\n";
  {
    // trivially copyable data types
    list<int> l1({ 1, 2, 3 });
    list<int> l2 = l1;
    cout << "         " << l2 << endl;
    if (l2 == l1)
      cout << "         == operator got tested as well\n";
    else
      cout << "         SOMETHING WENT WRONG\n";
  }
  {
    // non-trivially copyable data types
    list<String> l1({ "one", "two", "three" });
    list<String> l2 = l1;
    cout << "         " << l2 << endl;
    if (l2 == l1)
      cout << "         == operator got tested as well\n";
    else
      cout << "         SOMETHING WENT WRONG\n";
  }
#endif

#ifdef TEST_MOVE_CONSTRUCTOR
  cout << "\n   6. move constructor\n";
  {
    // trivially copyable data types
    list<int> l1({ 4, 5, 6 });
    list<int> l2(move(l1));
    cout << "         " << l1 << endl;
    cout << "         " << l2 << endl;
  }
  {
    // non-trivially copyable data types
    list<String> l1({ String("four"), String("five"), String("eight") });
    list<String> l2(move(l1));
    cout << "         " << l1 << endl;
    cout << "         " << l2 << endl;
  }
#endif

#ifdef TEST_CONSTRUCTOR_FROM_INITIALIZER_LIST
  cout << "\n   7. constructor from initializer list\n";
  {
    // trivially copyable data types
    list<int> l({ 1, 1, 2, 3, 5 });
    cout << "         " << l << endl;
  }
  {
    // non-trivially copyable data types
    list<String> l({ "one", "one", "two", "three", "five", "eight", "thirteen", "twenty one" });
    cout << "         " << l << endl;
  }
  {
    // list of lists
    list<list<String>> l({ { "one", "one" }, { "two", "three", "five" }, { "eight" }, { "thirteen", "twenty one" } });
    cout << "         " << l << endl;
  }
#endif

#ifdef TEST_COPY_ASSIGNMENT
  cout << "\n   8. copy assignment\n";
  {
    // trivially copyable data types
    list<int> l1({ 7, 8, 9 });
    l1.push_back(10);
    list<int> l2;
    l2 = l1;
    cout << "         " << l1 << endl;
    cout << "         " << l2 << endl;
  }
  {
    // non-trivially copyable data types
    list<String> l1({ "seven", "eight", "nine" });
    list<String> l2;
    l1.push_back("ten");
    l2 = l1;
    cout << "         " << l1 << endl;
    cout << "         " << l2 << endl;
  }
#endif

#ifdef TEST_MOVE_ASSIGNMENT
  cout << "\n   9. move assignment\n";
  {
    // trivially copyable data types
    list<int> l1({ 10, 11, 12 });
    // l1.pop_back();
    list<int> l2;
    l2 = move(l1);
    cout << "         " << l1 << endl;
    cout << "         " << l2 << endl;
  }
  {
    // trivially copyable data types
    list<String> l1({ String("ten"), String("eleven"), String("twelve") });
    // l1.pop_back();
    list<String> l2;
    l2 = move(l1);
    cout << "         " << l1 << endl;
    cout << "         " << l2 << endl;
  }
#endif

#ifdef TEST_ASSIGNMENT_FROM_INITIALIZER_LIST
  cout << "\n   10. assignment from initializer list\n";
  {
    // trivially copyable data types
    list<int> l;
    l = { 21, 34, 55, 89 };
    cout << "         " << l << endl;
  }
  {
    // non-trivially copyable data types
    list<String> l;
    l = { String("twenty one"), String("thirty four"), String("fifty five"), String("eighty nine") };
    cout << "         " << l << endl;
  }
#endif

#ifdef TEST_PUSH_POP
  {
    // trivially copyable data types
    cout << "\n   11. push, pop, front, back\n";
    list<int> l;
    cout << "         " << l << endl;

    l.push_back(5);
    cout << "         " << l << endl;
    l.push_back(6);
    cout << "         " << l << endl;
    l.push_back(7);
    cout << "         " << l << endl;
    l.push_back(8);
    cout << "         " << l << endl;

    l.pop_front();
    cout << "         " << l << endl;
    l.pop_front();
    cout << "         " << l << endl;
    l.pop_front();
    cout << "         " << l << endl;
    l.pop_front();
    cout << "         " << l << endl;
    l.pop_front();
    cout << "         " << l << endl;

    l.push_front(5);
    cout << "         " << l << endl;
    l.push_front(6);
    cout << "         " << l << endl;
    l.push_front(7);
    cout << "         " << l << endl;
    l.push_front(8);
    cout << "         " << l << endl;

    l.pop_back();
    cout << "         " << l << endl;
    l.pop_back();
    cout << "         " << l << endl;
    l.pop_back();
    cout << "         " << l << endl;
    l.pop_back();
    cout << "         " << l << endl;
    l.pop_back();
    cout << "         " << l << endl;
  }
  {
    // non-trivially copyable data types
    cout << "\n   11. push, pop, front, back\n";
    list<String> l;
    cout << "         " << l << endl;

    l.push_back("five");
    cout << "         " << l << endl;
    l.push_back("six");
    cout << "         " << l << endl;
    l.push_back("seven");
    cout << "         " << l << endl;
    l.push_back("eight");
    cout << "         " << l << endl;

    l.pop_front();
    cout << "         " << l << endl;
    l.pop_front();
    cout << "         " << l << endl;
    l.pop_front();
    cout << "         " << l << endl;
    l.pop_front();
    cout << "         " << l << endl;
    l.pop_front();
    cout << "         " << l << endl;

    l.push_front("five");
    cout << "         " << l << endl;
    l.push_front("six");
    cout << "         " << l << endl;
    l.push_front("seven");
    cout << "         " << l << endl;
    l.push_front("eight");
    cout << "         " << l << endl;

    l.pop_back();
    cout << "         " << l << endl;
    l.pop_back();
    cout << "         " << l << endl;
    l.pop_back();
    cout << "         " << l << endl;
    l.pop_back();
    cout << "         " << l << endl;
    l.pop_back();
    cout << "         " << l << endl;
  }
#endif

#ifdef TEST_INSERT_ERASE
  {
    // trivially copyable data types
    cout << "\n   12. erase\n";
    list<int> l({ 1, 2, 3 });

    auto it = find(l.begin(), l.end(), 2);
    if (it != l.end()) {
      cout << "         found: " << *it << endl;
      l.erase(it);
      cout << "         erased: " << l << endl;
    } else {
      cout << "         not found\n";
    }

    it = find(l.begin(), l.end(), 1);
    if (it != l.end()) {
      cout << "         found: " << *it << endl;
      l.erase(it);
      cout << "         erased: " << l << endl;
    } else {
      cout << "         not found\n";
    }

    it = find(l.begin(), l.end(), 3);
    if (it != l.end()) {
      cout << "         found: " << *it << endl;
      l.erase(it);
      cout << "         erased: " << l << endl;
    } else {
      cout << "         not found\n";
    }
  }
  {
    // non-trivially copyable data types
    cout << "\n   13. erase\n";
    list<String> l({ "one", "two", "tree" });

    auto it = find(l.begin(), l.end(), "two");
    if (it != l.end()) {
      cout << "         found: " << *it << endl;
      l.erase(it);
      cout << "         erased: " << l << endl;
    } else {
      cout << "         not found\n";
    }

    it = find(l.begin(), l.end(), "one");
    if (it != l.end()) {
      cout << "         found: " << *it << endl;
      l.erase(it);
      cout << "         erased: " << l << endl;
    } else {
      cout << "         not found\n";
    }

    it = find(l.begin(), l.end(), "tree");
    if (it != l.end()) {
      cout << "         found: " << *it << endl;
      l.erase(it);
      cout << "         erased: " << l << endl;
    } else {
      cout << "         not found\n";
    }
  }
#endif

#ifdef TEST_PERFORMANCE
  cout << "\n   14. Performance testing\n";
  {
    // trivially copyable data types
    unsigned long startMillis = millis();
#ifdef ESP32
    size_t startHeap = ESP.getFreeHeap();
#endif
    list<int> l;
    for (int i = 0; i < 1000; i++)
      if (l.push_back(i) != err_ok)
        break;
    unsigned long endMillis = millis();
#ifdef ESP32
    size_t endHeap = ESP.getFreeHeap();
#endif
    cout << "         " << l.size() << " ints pushed_back in " << endMillis - startMillis << " ms";
#ifdef ESP32
    cout << " using " << startHeap - endHeap << " B\n";
#else
    cout << endl;
#endif
    cout << "         " << l << endl;
  }
  {
    // non-trivially copyable data types
    unsigned long startMillis = millis();
#ifdef ESP32
    size_t startHeap = ESP.getFreeHeap();
#endif
    list<String> l;
    for (int i = 0; i < 1000; i++)
      if (l.push_back(String(i)) != err_ok)
        break;
    unsigned long endMillis = millis();
#ifdef ESP32
    size_t endHeap = ESP.getFreeHeap();
#endif
    cout << "         " << l.size() << " Strings pushed_back in " << endMillis - startMillis << " ms";
#ifdef ESP32
    cout << " using " << startHeap - endHeap << " B\n";
#else
    cout << endl;
#endif
    cout << "         " << l << endl;
  }
  {
    unsigned long startMillis = millis();
#ifdef ESP32
    size_t startHeap = ESP.getFreeHeap();
#endif
    list<Cstring<15>> l;
    for (int i = 0; i < 1000; i++)
      if (l.push_back(Cstring<15>(i)) != err_ok)
        break;
    unsigned long endMillis = millis();
#ifdef ESP32
    size_t endHeap = ESP.getFreeHeap();
#endif
    cout << "         " << l.size() << " Cstrings pushed_back in " << endMillis - startMillis << " ms";
#ifdef ESP32
    cout << " using " << startHeap - endHeap << " B\n";
#else
    cout << endl;
#endif
    cout << "         " << l << endl;
  }
#endif

#ifdef TEST_TRIVIAL_OPTIMIZATION
// not available
#endif


#ifdef TEST_AGORITHM
  cout << "\n   16. find, sort, min, max\n";
  {
    // trivially copyable data types
    unsigned long startMillis = millis();
    list<int> l;
    for (int i = 0; i < 1000; i++)
      if (l.push_back(i) != err_ok)
        break;
    unsigned long endMillis = millis();
    cout << "         " << l.size() << " ints pushed_back in " << endMillis - startMillis << " ms\n";

    auto it = min_element(l.begin(), l.end());
    if (it != l.end())
      cout << "         min: " << *it << endl;
    else
      cout << "         not found";

    it = max_element(l.begin(), l.end());
    if (it != l.end())
      cout << "         max: " << *it << endl;
    else
      cout << "         not found\n";

    startMillis = millis();
    it = find(l.begin(), l.end(), 500);
    endMillis = millis();
    if (it != l.end())
      cout << "         found: " << *it << " in " << endMillis - startMillis << " ms\n";
    else
      cout << "         not found\n";

    it = find(l.begin(), l.end(), 1000);
    if (it != l.end())
      cout << "         found: " << 1000 << endl;
    else
      cout << "         1000 not found\n";

    startMillis = millis();
    sort(l.begin(), l.end());
    endMillis = millis();
    cout << "         " << l.size() << " ints sorted in " << endMillis - startMillis << " ms\n";
    cout << "         sorted: " << l << endl;
    sort(l.begin(), l.end(), reverseCompare<int>());
    cout << "         reverse sorted: " << l << endl;
  }
  {
    // non-trivially copyable data types
    unsigned long startMillis = millis();
    list<String> l;
    for (int i = 0; i < 200; i++)
      if (l.push_back(String(i)) != err_ok)
        break;
    unsigned long endMillis = millis();
    cout << "         " << l.size() << " Strings pushed_back in " << endMillis - startMillis << " ms\n";

    auto it = min_element(l.begin(), l.end());
    if (it != l.end())
      cout << "         min: " << *it << endl;
    else
      cout << "         not found";

    it = max_element(l.begin(), l.end());
    if (it != l.end())
      cout << "         max: " << *it << endl;
    else
      cout << "         not found\n";

    startMillis = millis();
    it = find(l.begin(), l.end(), "100");
    endMillis = millis();
    if (it != l.end())
      cout << "         found: " << *it << " in " << endMillis - startMillis << " ms\n";
    else
      cout << "         not found\n";

    it = find(l.begin(), l.end(), "200");
    if (it != l.end())
      cout << "         found: "
           << "200" << endl;
    else
      cout << "         200 not found\n";

    startMillis = millis();
    sort(l.begin(), l.end());
    endMillis = millis();
    cout << "         " << l.size() << " Strings sorted in " << endMillis - startMillis << " ms\n";
  }
  {
    unsigned long startMillis = millis();
    list<Cstring<15>> l;
    for (int i = 0; i < 200; i++)
      if (l.push_back(Cstring<15>(i)) != err_ok)
        break;
    unsigned long endMillis = millis();
    cout << "         " << l.size() << " Cstrings pushed_back in " << endMillis - startMillis << " ms\n";

    auto it = min_element(l.begin(), l.end());
    if (it != l.end())
      cout << "         min: " << *it << endl;
    else
      cout << "         not found";

    it = max_element(l.begin(), l.end());
    if (it != l.end())
      cout << "         max: " << *it << endl;
    else
      cout << "         not found\n";

    startMillis = millis();
    it = find(l.begin(), l.end(), "100");
    endMillis = millis();
    if (it != l.end())
      cout << "         found: " << *it << " in " << endMillis - startMillis << " ms\n";
    else
      cout << "         not found\n";

    it = find(l.begin(), l.end(), "200");
    if (it != l.end())
      cout << "         found: "
           << "200" << endl;
    else
      cout << "         200 not found\n";

    startMillis = millis();
    sort(l.begin(), l.end());
    endMillis = millis();
    cout << "         " << l.size() << " Cstrings sorted in " << endMillis - startMillis << " ms\n";
  }
  {
    list<const char*> l = { "one", "two", "three" };
    sort(l.begin(), l.end(), [](const char* a, const char* b) {
      return strcmp(a, b) < 0;
    });
    cout << "         " << l.size() << " const chars sorted: " << l << endl;
  }
#endif

#ifdef TEST_WITH_STD
#ifdef ESP32
  cout << "\n   17. std-lstd comparison\n";
  {

    std::list<int> stdList;
    lstd::list<int> lstdList;

    randomSeed(1);
    for (long i = 0; i < 100000; i++) {
      int r = random(6);
      switch (r) {
        case 0:
          {
            int v = random(100);
            stdList.push_back(v);
            lstdList.push_back(v);
            break;
          }
        case 1:
          {
            int v = random(100);
            stdList.push_front(v);
            lstdList.push_front(v);
            break;
          }
        case 2:
          if (stdList.size() > 0)
            stdList.pop_back();
          if (lstdList.size() > 0)
            lstdList.pop_back();
          break;
        case 3:
          if (stdList.size() > 0)
            stdList.pop_front();
          if (lstdList.size() > 0)
            lstdList.pop_front();
          break;
        case 4:
          {
            int v = random(100);
            {
              auto it = std::find(stdList.begin(), stdList.end(), v);
              if (it != stdList.end())
                stdList.insert(it, v);
            }
            {
              auto it = lstd::find(lstdList.begin(), lstdList.end(), v);
              if (it != lstdList.end())
                lstdList.insert(it, v);
            }
            break;
          }
        case 5:
          {
            int v = random(100);
            {
              auto it = std::find(stdList.begin(), stdList.end(), v);
              if (it != stdList.end())
                stdList.erase(it);
            }
            {
              auto it = lstd::find(lstdList.begin(), lstdList.end(), v);
              if (it != lstdList.end())
                lstdList.erase(it);
            }
            break;
          }
      }

      auto listsAreEqual = [](const auto& a, const auto& b) {
        if (a.size() != b.size())
          return false;
        auto ia = a.begin();
        auto ib = b.begin();
        while (ia != a.end()) {
          if (!(*ia == *ib))
            return false;
          ++ia;
          ++ib;
        }
        return true;
      };

      if (!listsAreEqual(stdList, lstdList)) {
        cout << "         lists are different:\n";
        cout << "         stdList:  (front)->";
        for (auto e : stdList) { cout << e << "->"; }
        cout << "(null)]\n";
        cout << "         lstdList: " << lstdList << endl;
        return;
      }
    }
    cout << "         lists are equal: " << lstdList << endl;
  }

  cout << "\n   18. Performance testing with std:::list\n";
  {
    unsigned long startMillis = millis();
#ifdef ESP32
    size_t startHeap = ESP.getFreeHeap();
#endif
    std::list<int> l;
    for (int i = 0; i < 1000; i++)
      l.push_back(i);
    unsigned long endMillis = millis();
#ifdef ESP32
    size_t endHeap = ESP.getFreeHeap();
#endif
    cout << "         " << l.size() << " ints pushed_back in " << endMillis - startMillis << " ms";
#ifdef ESP32
    cout << " using " << startHeap - endHeap << " B\n";
#else
    cout << endl;
#endif
  }
  {
    unsigned long startMillis = millis();
#ifdef ESP32
    size_t startHeap = ESP.getFreeHeap();
#endif
    std::list<String> l;
    for (int i = 0; i < 1000; i++)
      l.push_back(String(i));
    unsigned long endMillis = millis();
#ifdef ESP32
    size_t endHeap = ESP.getFreeHeap();
#endif
    cout << "         " << l.size() << " Strings pushed_back in " << endMillis - startMillis << " ms";
#ifdef ESP32
    cout << " using " << startHeap - endHeap << " B\n";
#else
    cout << endl;
#endif
  }
  {
    unsigned long startMillis = millis();
#ifdef ESP32
    size_t startHeap = ESP.getFreeHeap();
#endif
    std::list<Cstring<15>> l;
    for (int i = 0; i < 1000; i++)
      l.push_back(Cstring<15>(i));
    unsigned long endMillis = millis();
#ifdef ESP32
    size_t endHeap = ESP.getFreeHeap();
#endif
    cout << "         " << l.size() << " Cstrings pushed_back in " << endMillis - startMillis << " ms";
#ifdef ESP32
    cout << " using " << startHeap - endHeap << " B\n";
#else
    cout << endl;
#endif
  }
#else
  cout << "----- std not available on AVR -----\n";
#endif
#endif

  cout << "---- end of testing -----\n";
}

/*
    ESP32 80 MHz

    14. Performance testing
         1000 ints pushed_back in 28 ms using 24000 B
         1000 Strings pushed_back in 54 ms using 35996 B
         1000 Cstrings pushed_back in 62 ms using 39984 B

    18. Performance testing with std:::list
         1000 ints pushed_back in 34 ms using 28000 B
         1000 Strings pushed_back in 58 ms using 39984 B
         1000 Cstrings pushed_back in 65 ms using 44000 B

    16. find, sort, min, max
         1000 ints pushed_back in 28 ms
         1000 ints sorted in 1 ms
         200 Strings pushed_back in 7 ms
         200 Strings sorted in 2 ms
         200 Cstrings pushed_back in 8 ms
         200 Cstrings sorted in 2 ms
*/

void loop() {
}
