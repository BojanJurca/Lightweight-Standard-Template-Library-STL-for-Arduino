/*
 * Lightweight STL

 * Copyright (C) 2026 Bojan Jurca
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * ----- lstd::aray test and C array test -----
 */


#include <iostream.h>
#include <array.h>
using namespace lstd;


// Select which tests to run.

#define TEST_DEFAULT_CONSTRUCTOR
// #define TEST_CONSTRUCTOR_WITH_ALLOCATOR
// #define TEST_CONSTRUCTOR_WITH_DEFAULT_ELEMENTS
// #define TEST_CONSTRUCTOR_WITH_ELEMENTS
#define TEST_CONSTRUCTOR_FROM_INITIALIZER_LIST
// #define TEST_COPY_CONSTRUCTOR
// #define TEST_MOVE_CONSTRUCTOR
// #define TEST_COPY_ASSIGNMENT
// #define TEST_MOVE_ASSIGNMENT
// #define TEST_ASSIGNMENT_FROM_INITIALIZER_LIST
// #define TEST_PUSH_POP
// #define TEST_INSERT_ERASE
#define TEST_PERFORMANCE
//#define TEST_TRIVIAL_OPTIMIZATION
#define TEST_AGORITHM

#ifdef TEST_AGORITHM
  #include <algorithm.h>
  template<typename T>
  struct reverseCompare {
      bool operator()(const T& a,
                      const T& b) const {
          return a > b;
      }
  };
#endif


void setup() {
  cout << "----- array tests -----\n";

#ifdef TEST_DEFAULT_CONSTRUCTOR
  cout << "\n   1. default constructor\n";
    {
      array<int, 3> a;
      cout << "         " << a << endl;
    }
    {
      array<String, 3> a;
      cout << "         " << a << endl;
    }
#endif

#ifdef TEST_CONSTRUCTOR_WITH_ALLOCATOR
// not available
#endif

#ifdef TEST_CONSTRUCTOR_WITH_DEFAULT_ELEMENTS
// not available
#endif

#ifdef TEST_CONSTRUCTOR_WITH_ELEMENTS
// not available
#endif

#ifdef TEST_COPY_CONSTRUCTOR
// not available
#endif

#ifdef TEST_MOVE_CONSTRUCTOR
// not available
#endif

#ifdef TEST_CONSTRUCTOR_FROM_INITIALIZER_LIST
  cout << "\n   7. constructor from initializer list\n";
    {
      array<int, 8> a({1, 1, 2, 3, 5, 8, 13, 21});
      for (auto e : a)
        cout << "         " << e << endl;
    }
    {
      array<String, 8> a({"one", "one", "two", "three", "five", "eight", "thirteen", "twenty one"});   
      for (auto e : a)
        cout << "         " << e << endl;
    }
    cout << "         iterator got tested as well\n";
#endif

#ifdef TEST_COPY_ASSIGNMENT
// not available
#endif

#ifdef TEST_MOVE_ASSIGNMENT
// not available
#endif

#ifdef TEST_ASSIGNMENT_FROM_INITIALIZER_LIST
// not available
#endif

#ifdef TEST_PUSH_POP
// not available
#endif

#ifdef TEST_INSERT_ERASE
// not available
#endif

#ifdef TEST_PERFORMANCE
  cout << "\n   15. Performance testing\n";
    {
      unsigned long startMillis = millis();
      array<int, 1000> a;
      for (int i = 0; i < 1000; i++)
        a[i] = i;
      unsigned long endMillis = millis();
      cout << "         " << a.size() << " ints assigned in " << endMillis - startMillis << " ms\n";
    }
    {
      unsigned long startMillis = millis();
      array<String, 100> a;
      for (int i = 0; i < 100; i++)
        a[i] = String(i);
      unsigned long endMillis = millis();
      cout << "         " << 100 << " Strings assigned in " << endMillis - startMillis << " ms\n";
    }    
#endif

#ifdef TEST_TRIVIAL_OPTIMIZATION
// not available
#endif

#ifdef TEST_AGORITHM
    cout << "\n   17. find, sort, min, max\n";
    {
      unsigned long startMillis = millis();
      array<int, 1000> a;
      for (int i = 0; i < 1000; i++)
        a[i] = random(1000);
      unsigned long endMillis = millis();
      cout << "         " << a.size() << " ints assigned in " << endMillis - startMillis << " ms\n";

      auto it = min_element(a.begin(), a.end());
      if (it != a.end())
        cout << "         min: " << *it << endl;
      else
        cout << "         not found\n";

      it = max_element(a.begin(), a.end());
      if (it != a.end())
        cout << "         max: " << *it << endl;
      else
        cout << "         not found\n";

      startMillis = millis(); 
      it = find(a.begin(), a.end(), 500);
      endMillis = millis();
      if (it != a.end())
        cout << "         found: " << *it << " in " << endMillis - startMillis << " ms\n";
      else
        cout << "         not found\n";

      it = find(a.begin(), a.end(), 1000);
      if (it != a.end())
        cout << "         found: " << 1000 << endl;
      else
        cout << "         1000 not found\n";

      startMillis = millis(); 
      sort(a.begin(), a.end());
      endMillis = millis();
      cout << "         " << a.size() << " ints sorted in " << endMillis - startMillis << " ms\n";
      cout << "         sorted: " << a << endl;
      sort(a.begin(), a.end(), reverseCompare<int>());
      cout << "         reverse sorted: " << a << endl;
    }
    {
      unsigned long startMillis = millis();
      array<String, 100> a;
      for (int i = 0; i < 100; i++)
        a[i] = String(random(1000));
      unsigned long endMillis = millis();
      cout << "         " << a.size() << " Strings assigned in " << endMillis - startMillis << " ms\n";
      auto it = min_element(a.begin(), a.end());
      if (it != a.end())
        cout << "         min: " << *it << endl;
      else
        cout << "         not found";

      it = max_element(a.begin(), a.end());
      if (it != a.end())
        cout << "         max: " << *it << endl;
      else
        cout << "         not found\n";

      startMillis = millis(); 
      it = find(a.begin(), a.end(), "100");
      endMillis = millis();
      if (it != a.end())
        cout << "         found: " << *it << " in " << endMillis - startMillis << " ms\n";
      else
        cout << "         not found\n";

      it = find(a.begin(), a.end(), "200");
      if (it != a.end())
        cout << "         found: " << "200" << endl;
      else
        cout << "         200 not found\n";

      startMillis = millis(); 
      sort(a.begin(), a.end());
      endMillis = millis();
      cout << "         " << a.size() << " Strings sorted in " << endMillis - startMillis << " ms\n";
      cout << "         sorted: " << a << endl;
      sort(a.begin(), a.end(), reverseCompare<String>());
      cout << "         reverse sorted: " << a << endl;
    }
#endif

  cout << "---- end of testing -----\n";
}

void loop() {

}
