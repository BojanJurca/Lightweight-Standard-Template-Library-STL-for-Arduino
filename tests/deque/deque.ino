/*
 * Lightweight STL
 *
 * Copyright (C) 2026 Bojan Jurca
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * ----- lsdt::deque test -----
 */


#include <iostream.h>
#include <deque.h>
#include <Cstring.h>
using namespace lstd;


// Select which tests to run.
#define TEST_DEFAULT_CONSTRUCTOR
#define TEST_CONSTRUCTOR_WITH_ALLOCATOR
#define TEST_CONSTRUCTOR_WITH_DEFAULT_ELEMENTS
#define TEST_CONSTRUCTOR_WITH_ELEMENTS
#define TEST_CONSTRUCTOR_FROM_INITIALIZER_LIST
#define TEST_COPY_CONSTRUCTOR
#define TEST_MOVE_CONSTRUCTOR
#define TEST_COPY_ASSIGNMENT
#define TEST_MOVE_ASSIGNMENT
#define TEST_ASSIGNMENT_FROM_INITIALIZER_LIST
#define TEST_PUSH_POP
#define TEST_INSERT_ERASE
#define TEST_PERFORMANCE
#define TEST_TRIVIAL_OPTIMIZATION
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
  #include <algorithm.h>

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
    #include <deque>
  #endif
#endif


void setup() {
  cout << "----- deque tests -----\n";

#ifdef TEST_DEFAULT_CONSTRUCTOR
  cout << "\n   1. default constructor\n";
    {
      // trivially copyable data types
      deque<int> d;
      cout << "         " << d << endl;
    }
    {
      // non-trivially copyable data types
      deque<String> d;
      cout << "         " << d << endl;
    }
    {
      // deque of deques
      deque<deque<String>> d;
      cout << "         " << d << endl;
    }    
#endif

#ifdef TEST_CONSTRUCTOR_WITH_ALLOCATOR
  cout << "\n   2. constructor with custom allocator\n";
    {
      deque<int, customAllocator> d;
      for (unsigned int i = 0; i < 10; i++)
        d.push_back(i);
      cout << "         " << d << endl;
    }
    {
      deque<String, customAllocator> d;
      d.push_back("-1");
      for (unsigned int i = 0; i < 10; i++)
        d.push_back(String(i));
      cout << "         " << d << endl;
    }
    cout << "         Destructor got tested as well\n";
#endif

#ifdef TEST_CONSTRUCTOR_WITH_DEFAULT_ELEMENTS
  cout << "\n   3. constructor with 6 default elements\n";
    {
      deque<int> d(6);
      cout << "         " << d << endl;
    }
    {
      deque<String> d(6);
      cout << "         " << d << endl;
    }
#endif

#ifdef TEST_CONSTRUCTOR_WITH_ELEMENTS
  cout << "\n   4. constructor with 2 elements of value 6\n";
    {
      deque<int> d(2, 6);
      d.push_front(5);
      for (auto e : d)
        cout << "         " << e << endl;
    }
    {
      deque<String> d(2, "six");
      d.push_front("five");
      for (auto e : d)
        cout << "         " << e << endl;
    }    
    cout << "         iterator got tested as well\n";
#endif

#ifdef TEST_COPY_CONSTRUCTOR
  cout << "\n   5. copy constructor\n";
    {
      deque<int> d1 ( { 1, 2, 3 } );
      deque<int> d2 = d1;
      cout << "         " << d2 << endl;
      if (d2 == d1)
        cout << "         == operator got tested as well\n";
      else
        cout << "         SOMETHING WENT WRONG\n";
    }
    {
      deque<String> d1 ( { String("one"), String("two"), String("three") } );
      deque<String> d2 = d1;
      cout << "         " << d2 << endl;
      if (d2 == d1)
        cout << "         == operator got tested as well\n";
      else
        cout << "         SOMETHING WENT WRONG\n";
    }
#endif

#ifdef TEST_MOVE_CONSTRUCTOR
  cout << "\n   6. move constructor\n";
    {
      deque<int> d1({ 4, 5, 6 });
      deque<int> d2(move(d1));
      cout << "         " << d1 << endl;
      cout << "         " << d2 << endl;
    }
    {
      deque<String> d1({ String("four"), String("five"), String("six") });
      deque<String> d2(move(d1));
      cout << "         " << d1 << endl;
      cout << "         " << d2 << endl;
    }
#endif

#ifdef TEST_CONSTRUCTOR_FROM_INITIALIZER_LIST
  cout << "\n   7. constructor from initializer list\n";
    {
      deque<int> d({1, 1, 2, 3, 5, 8, 13, 21});
      cout << "         " << d << endl;
    }
    {
      deque<String> d({String("one"), String("one"), String("two"), String("three"), String("five"), String("eight"), String("thirteen"), String("twenty one")});
      cout << "         " << d << endl;
    }
    {
      deque<String> d({"one", "one", "two", "three", "five", "eight", "thirteen", "twenty one"});
      cout << "         " << d << endl;
    }
    cout << "         at function got tested as well\n";
#endif

#ifdef TEST_COPY_ASSIGNMENT
  cout << "\n   8. copy assignment\n";
    {
      deque<int> d1({ 7, 8, 9 });
      d1.pop_front();
      d1.push_back(10);
      deque<int> d2;
      d2 = d1;
      cout << "         " << d1 << endl;
      cout << "         " << d2 << endl;
    }
    {
      deque<String> d1({"seven", "eight", "nine" });
      deque<String> d2;
      d1.pop_front();
      d1.push_back("ten");
      d2 = d1;
      cout << "         " << d1 << endl;
      cout << "         " << d2 << endl;
    }
#endif

#ifdef TEST_MOVE_ASSIGNMENT
  cout << "\n   9. move assignment\n";
    {
      deque<int> d1({10, 11, 12});
      d1.pop_back();
      d1.push_front(9);
      deque<int> d2;
      d2 = move(d1);
      cout << "         " << d1 << endl;
      cout << "         " << d2 << endl;
    }
    {
      deque<String> d1({String("ten"), String("eleven"), String("twelve")});
      d1.pop_back();
      d1.push_front("nine");
      deque<String> d2;
      d2 = move(d1);
      cout << "         " << d1 << endl;
      cout << "         " << d2 << endl;
    }    
#endif

#ifdef TEST_ASSIGNMENT_FROM_INITIALIZER_LIST
  cout << "\n   10. assignment from initializer list\n";
    {
      deque<int> d;
      d = { 21, 34, 55, 89 };
      cout << "         " << d << endl;
    }
    {
      deque<String> d;
      d = { String("twenty one"), String("thirty four"), String("fifty five"), String("eighty nine") };
      cout << "         " << d << endl;
    }
#endif

#ifdef TEST_PUSH_POP
  {
    cout << "\n   11. push, pop, front, back\n";
      deque<int> d({1, 2, 3, 4});     cout << "         " << d << endl;
      d.pop_front();                  cout << "         " << d << endl;
      d.push_back(5);                 cout << "         " << d << endl;
      d.pop_front();                  cout << "         " << d << endl;
      d.push_back(6);                 cout << "         " << d << endl;
      d.pop_front();                  cout << "         " << d << endl;
      d.push_back(7);                 cout << "         " << d << endl;
      d.pop_front();                  cout << "         " << d << endl;
      d.push_back(8);                 cout << "         " << d << endl;
      d.reserve(5);                   cout << "         " << d << endl;
      d.pop_front();                  cout << "         " << d << endl;
      d.push_back(1);                 cout << "         " << d << endl;
      d.pop_front();                  cout << "         " << d << endl;
      d.push_back(2);                 cout << "         " << d << endl;
      d.pop_front();                  cout << "         " << d << endl;
      d.push_back(3);                 cout << "         " << d << endl;

      cout << "       front: " << d.front() << endl;
      cout << "       back:  " << d.back() << endl;

      d.pop_front();                  cout << "         " << d << endl;
      d.push_back(4);                 cout << "         " << d << endl;
      
      d = {1, 2, 3, 4};               cout << "         " << d << endl;
      d.pop_back();                   cout << "         " << d << endl;
      d.push_front(5);                cout << "         " << d << endl;
      d.pop_back();                   cout << "         " << d << endl;
      d.push_front(6);                cout << "         " << d << endl;
      d.pop_back();                   cout << "         " << d << endl;
      d.push_front(7);                cout << "         " << d << endl;
      d.pop_back();                   cout << "         " << d << endl;
      d.push_front(8);                cout << "         " << d << endl;
      d.reserve(5);                   cout << "         " << d << endl;
      d.pop_back();                   cout << "         " << d << endl;
      d.push_front(1);                cout << "         " << d << endl;
      d.pop_back();                   cout << "         " << d << endl;
      d.push_front(2);                cout << "         " << d << endl;
      d.pop_back();                   cout << "         " << d << endl;
      d.push_front(3);                cout << "         " << d << endl;
      d.pop_back();                   cout << "         " << d << endl;
      d.push_front(4);                cout << "         " << d << endl;

      cout << "       shrink_to_fit\n";
      d.shrink_to_fit();
      cout << "         " << d << endl;
  }
  {
    cout << "\n   11. push, pop, front, back\n";
      deque<String> d({"one", "two", "tree", "four"});  cout << "         " << d << endl;
      d.pop_front();                                    cout << "         " << d << endl;
      d.push_back("five");                              cout << "         " << d << endl;
      d.pop_front();                                    cout << "         " << d << endl;
      d.push_back("six");                               cout << "         " << d << endl;
      d.pop_front();                                    cout << "         " << d << endl;
      d.push_back("seven");                             cout << "         " << d << endl;
      d.pop_front();                                    cout << "         " << d << endl;
      d.push_back("eight");                             cout << "         " << d << endl;
      d.reserve(5);                                     cout << "         " << d << endl;
      d.pop_front();                                    cout << "         " << d << endl;
      d.push_back("one");                               cout << "         " << d << endl;
      d.pop_front();                                    cout << "         " << d << endl;
      d.push_back("two");                               cout << "         " << d << endl;
      d.pop_front();                                    cout << "         " << d << endl;
      d.push_back("three");                             cout << "         " << d << endl;

      cout << "       front: " << d.front() << endl;
      cout << "       back:  " << d.back() << endl;

      d.pop_front();                                    cout << "         " << d << endl;
      d.push_back("four");                              cout << "         " << d << endl;
      
      d = {"one", "two", "tree", "four"};               cout << "         " << d << endl;
      d.pop_back();                                     cout << "         " << d << endl;
      d.push_front("five");                             cout << "         " << d << endl;
      d.pop_back();                                     cout << "         " << d << endl;
      d.push_front("six");                              cout << "         " << d << endl;
      d.pop_back();                                     cout << "         " << d << endl;
      d.push_front("seven");                            cout << "         " << d << endl;
      d.pop_back();                                     cout << "         " << d << endl;
      d.push_front("eight");                            cout << "         " << d << endl;
      d.reserve(5);                                     cout << "         " << d << endl;
      d.pop_back();                                     cout << "         " << d << endl;
      d.push_front("one");                              cout << "         " << d << endl;
      d.pop_back();                                     cout << "         " << d << endl;
      d.push_front("two");                              cout << "         " << d << endl;
      d.pop_back();                                     cout << "         " << d << endl;
      d.push_front("three");                            cout << "         " << d << endl;
      d.pop_back();                                     cout << "         " << d << endl;
      d.push_front("four");                             cout << "         " << d << endl;

      cout << "       shrink_to_fit\n";
      d.shrink_to_fit();
      cout << "         " << d << endl;
  }  
#endif

#ifdef TEST_INSERT_ERASE
  {
    cout << "\n   12. insert\n";
      deque<int> d({1});
      d.erase(0);
      d.insert(0, 1);   cout << "         " << d << endl;
      d.insert(1, 3);   cout << "         " << d << endl;
      d.insert(1, 2);   cout << "         " << d << endl;

    cout << "\n   13. erase\n";
      d.erase(1);       cout << "         " << d << endl;
      d.erase(1);       cout << "         " << d << endl;
      d.erase(0);       cout << "         " << d << endl;
  }
  {
    cout << "\n   12. insert\n";
      deque<String> d({"one"});
      d.erase(0);
      d.insert(0, "one");   cout << "         " << d << endl;
      d.insert(1, "three"); cout << "         " << d << endl;
      d.insert(1, "two");   cout << "         " << d << endl;

    cout << "\n   13. erase\n";
      d.erase(1);           cout << "         " << d << endl;
      d.erase(1);           cout << "         " << d << endl;
      d.erase(0);           cout << "         " << d << endl;
  }
#endif

#ifdef TEST_PERFORMANCE
  cout << "\n   14. Performance testing\n";
    {
      unsigned long startMillis = millis();
      #ifdef ESP32
        size_t startHeap = ESP.getFreeHeap();
      #endif      
      deque<int> d;
      for (int i = 0; i < 1000; i++)
        if (d.push_back(i) != err_ok)
          break;
      unsigned long endMillis = millis();
      #ifdef ESP32
        size_t endHeap = ESP.getFreeHeap();
      #endif      
      cout << "         " << d.size() << " ints pushed_back in " << endMillis - startMillis << " ms";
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
      deque<String> d;
      for (int i = 0; i < 1000; i++)
        if (d.push_back(String(i)) != err_ok)
          break;
      unsigned long endMillis = millis();
      #ifdef ESP32
        size_t endHeap = ESP.getFreeHeap();
      #endif      
      cout << "         " << d.size() << " Strings pushed_back in " << endMillis - startMillis << " ms";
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
      deque<Cstring<15>> d;
      for (int i = 0; i < 1000; i++)
        if (d.push_back(Cstring<15>(i)) != err_ok)
          break;
      unsigned long endMillis = millis();
      #ifdef ESP32
        size_t endHeap = ESP.getFreeHeap();
      #endif      
      cout << "         " << d.size() << " Cstrings pushed_back in " << endMillis - startMillis << " ms";
      #ifdef ESP32
        cout << " using " << startHeap - endHeap << " B\n";
      #else
        cout << endl;
      #endif
    }    
#endif

#ifdef TEST_TRIVIAL_OPTIMIZATION
  cout << "\n   15. Trivial data type optimization testing\n";
    {

      struct point_t {
        float x;
        float y;
      };

      unsigned long startMillis = millis();
      point_t point({1, 2});
      deque<point_t> d;
      for (int i = 0; i < 300; i++)
        if (d.push_back(point) != err_ok)
          break;
      unsigned long endMillis = millis();
      cout << "         " << d.size() << " points pushed_back in " << endMillis - startMillis << " ms ms with trivially copying\n";
    }
    {

      struct point_t {
          float x;
          float y;

          // if the struct is not trivially copyable it must implement a bool operator which will tell lstd library if construction succeeded
          explicit operator bool() const noexcept { return true; }

          // if the struct is not trivially copyable it must implement a move costructor THAT DO NOT FAIL to be used by lstd library
          point_t() = default; // default constructor
          point_t(const point_t& other) = default; // copy constructor
          point_t(point_t&& other) = default; // { x = other.x; y = other.y; } // move constructor
          point_t& operator=(const point_t& other) = default; // copy assignment
      };

      unsigned long startMillis = millis();
      point_t point({1, 2});
      deque<point_t> d; // point_t is already marked as relocatable
      for (int i = 0; i < 300; i++)
        if (d.push_back(point) != err_ok)
          break;
      unsigned long endMillis = millis();
      cout << "         " << d.size() << " points pushed_back in " << endMillis - startMillis << " ms with constructors and destructors\n";
    }
#endif

#ifdef TEST_AGORITHM
    cout << "\n   16. find, sort, min, max\n";
    {
      unsigned long startMillis = millis();
      deque<int> d;
      for (int i = 0; i < 1000; i++)
        d.push_back(random(1000));
      unsigned long endMillis = millis();
      cout << "         " << d.size() << " ints pushed back in " << endMillis - startMillis << " ms\n";

      auto it = min_element(d.begin(), d.end());
      if (it != d.end())
        cout << "         min: " << *it << endl;
      else
        cout << "         not found";

      it = max_element(d.begin(), d.end());
      if (it != d.end())
        cout << "         max: " << *it << endl;
      else
        cout << "         not found\n";

      startMillis = millis(); 
      it = find(d.begin(), d.end(), 500);
      endMillis = millis();
      if (it != d.end())
        cout << "         found: " << *it << " in " << endMillis - startMillis << " ms\n";
      else
        cout << "         not found\n";

      it = find(d.begin(), d.end(), 1000);
      if (it != d.end())
        cout << "         found: " << 1000 << endl;
      else
        cout << "         1000 not found\n";

      startMillis = millis(); 
      sort(d.begin(), d.end());
      endMillis = millis();
      cout << "         " << d.size() << " ints sorted in " << endMillis - startMillis << " ms\n";
      cout << "         sorted: " << d << endl;
      sort(d.begin(), d.end(), reverseCompare<int>());
      cout << "         reverse sorted: " << d << endl;
    }
    {
      unsigned long startMillis = millis();
      deque<String> d;
      for (int i = 0; i < 200; i++)
        d.push_back(String(random(1000)));
      unsigned long endMillis = millis();
      cout << "         " << d.size() << " Strings pushed back in " << endMillis - startMillis << " ms\n";

      auto it = min_element(d.begin(), d.end());
      if (it != d.end())
        cout << "         min: " << *it << endl;
      else
        cout << "         not found";

      it = max_element(d.begin(), d.end());
      if (it != d.end())
        cout << "         max: " << *it << endl;
      else
        cout << "         not found\n";

      startMillis = millis(); 
      it = find(d.begin(), d.end(), "100");
      endMillis = millis();
      if (it != d.end())
        cout << "         found: " << *it << " in " << endMillis - startMillis << " ms\n";
      else
        cout << "         not found\n";

      it = find(d.begin(), d.end(), "1000");
      if (it != d.end())
        cout << "         found: " << "1000" << endl;
      else
        cout << "         1000 not found\n";

      startMillis = millis(); 
      sort(d.begin(), d.end());
      endMillis = millis();
      cout << "         " << d.size() << " Strings sorted in " << endMillis - startMillis << " ms\n";
      cout << "         sorted: " << d << endl;
      sort(d.begin(), d.end(), reverseCompare<String>());
      cout << "         reverse sorted: " << d << endl;
    }
    {
      unsigned long startMillis = millis();
      deque<Cstring<15>> d;
      for (int i = 0; i < 200; i++)
        d.push_back(Cstring<15>(random(1000)));
      unsigned long endMillis = millis();
      cout << "         " << d.size() << " Cstrings pushed back in " << endMillis - startMillis << " ms\n";

      auto it = min_element(d.begin(), d.end());
      if (it != d.end())
        cout << "         min: " << *it << endl;
      else
        cout << "         not found";

      it = max_element(d.begin(), d.end());
      if (it != d.end())
        cout << "         max: " << *it << endl;
      else
        cout << "         not found\n";

      startMillis = millis(); 
      it = find(d.begin(), d.end(), "100");
      endMillis = millis();
      if (it != d.end())
        cout << "         found: " << *it << " in " << endMillis - startMillis << " ms\n";
      else
        cout << "         not found\n";

      it = find(d.begin(), d.end(), "1000");
      if (it != d.end())
        cout << "         found: " << "1000" << endl;
      else
        cout << "         1000 not found\n";

      startMillis = millis(); 
      sort(d.begin(), d.end());
      endMillis = millis();
      cout << "         " << d.size() << " Cstrings sorted in " << endMillis - startMillis << " ms\n";
      cout << "         sorted: " << d << endl;
      sort(d.begin(), d.end(), reverseCompare<String>());
      cout << "         reverse sorted: " << d << endl;
    }
#endif

#ifdef TEST_WITH_STD
  #ifdef ESP32
    cout << "\n   17. std-lstd comparison\n";
    {
      std::deque<int> stdDeque;
      lstd::deque<int> lstdDeque;

      randomSeed(0);
      for (long i = 0; i < 100000; i++) {
        int r = random(6);
        switch (r) {
          case 0: {
                  int v = random(100);
                  // cout << "                  push_back " << v << endl;
                  stdDeque.push_back(v);
                  lstdDeque.push_back(v);
                  break;
                  }
          case 1: {
                  int v = random(100);
                  // cout << "                  push_front " << v << endl;
                  stdDeque.push_front(v);
                  lstdDeque.push_front(v);
                  break;
                  }
          case 2: // cout << "                  pop_back " << endl;
                  if (stdDeque.size() > 0)
                    stdDeque.pop_back();
                  if (lstdDeque.size() > 0)
                    lstdDeque.pop_back();
                  break;
          case 3: // cout << "                  pop_front " << endl;
                  if (stdDeque.size() > 0)
                    stdDeque.pop_front();
                  if (lstdDeque.size() > 0)
                    lstdDeque.pop_front();
                  break;
          case 4: {
                    int v = random(100);
                    // cout << "                  insert ...\n" ;
                    {
                      auto it = std::find(stdDeque.begin(), stdDeque.end(), v);
                      if (it != stdDeque.end())
                        stdDeque.insert(it, v);
                    }
                    {
                      auto it = lstd::find(lstdDeque.begin(), lstdDeque.end(), v);
                      if (it != lstdDeque.end())
                        lstdDeque.insert(it, v);
                    }
                    break;
                  }
          case 5: {
                    int v = random(100);
                    // cout << "                  erase ...\n" ;
                    {
                      auto it = std::find(stdDeque.begin(), stdDeque.end(), v);
                      if (it != stdDeque.end())
                        stdDeque.erase(it);
                    }
                    {
                      auto it = lstd::find(lstdDeque.begin(), lstdDeque.end(), v);
                      if (it != lstdDeque.end())
                        lstdDeque.erase(it);
                    }
                    break;
                  }
        }

        auto dequesAreEqual = [](const auto& a, const auto& b) {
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

        if (!dequesAreEqual(stdDeque, lstdDeque)) {
          cout << "         deques are different:\n";
          cout << "         stdDeque:  (front)->"; for (auto e : stdDeque) { cout << e << "->"; } cout << "(null)]\n";
          cout << "         lstdDeque: " << lstdDeque << endl;
          return;
        }
      }

      cout << "         deques are equal: " << lstdDeque << endl;
    }
    {
      std::deque<String> stdDeque;
      lstd::deque<String> lstdDeque;

      randomSeed(0);
      for (long i = 0; i < 100000; i++) {
        int r = random(6);
        switch (r) {
          case 0: {
                  String v = String(random(1009));
                  // cout << "                  push_back " << v << endl;
                  stdDeque.push_back(v);
                  lstdDeque.push_back(v);
                  break;
                  }
          case 1: {
                  String v = String(random(100));
                  // cout << "                  push_front " << v << endl;
                  stdDeque.push_front(v);
                  lstdDeque.push_front(v);
                  break;
                  }
          case 2: // cout << "                  pop_back " << endl;
                  if (stdDeque.size() > 0)
                    stdDeque.pop_back();
                  if (lstdDeque.size() > 0)
                    lstdDeque.pop_back();
                  break;
          case 3: // cout << "                  pop_front " << endl;
                  if (stdDeque.size() > 0)
                    stdDeque.pop_front();
                  if (lstdDeque.size() > 0)
                    lstdDeque.pop_front();
                  break;
          case 4: {
                    String v = String(random(100));
                    // cout << "                  insert ...\n" ;
                    {
                      auto it = std::find(stdDeque.begin(), stdDeque.end(), v);
                      if (it != stdDeque.end())
                        stdDeque.insert(it, v);
                    }
                    {
                      auto it = lstd::find(lstdDeque.begin(), lstdDeque.end(), v);
                      if (it != lstdDeque.end())
                        lstdDeque.insert(it, v);
                    }
                    break;
                  }
          case 5: {
                    String v = String(random(100));
                    // cout << "                  erase ...\n" ;
                    {
                      auto it = std::find(stdDeque.begin(), stdDeque.end(), v);
                      if (it != stdDeque.end())
                        stdDeque.erase(it);
                    }
                    {
                      auto it = lstd::find(lstdDeque.begin(), lstdDeque.end(), v);
                      if (it != lstdDeque.end())
                        lstdDeque.erase(it);
                    }
                    break;
                  }
        }

        auto dequesAreEqual = [](const auto& a, const auto& b) {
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

        if (!dequesAreEqual(stdDeque, lstdDeque)) {
          cout << "         deques are different:\n";
          cout << "         stdDeque:  (front)->"; for (auto e : stdDeque) { cout << e << "->"; } cout << "(null)]\n";
          cout << "         lstdDeque: " << lstdDeque << endl;
          return;
        }
      }

      cout << "         deques are equal: " << lstdDeque << endl;
    }
  cout << "\n   18. Performance testing with std::deque\n";
    {
      unsigned long startMillis = millis();
      #ifdef ESP32
        size_t startHeap = ESP.getFreeHeap();
      #endif      
      std::deque<int> d;
      for (int i = 0; i < 1000; i++)
        d.push_back(i);
      unsigned long endMillis = millis();
      #ifdef ESP32
        size_t endHeap = ESP.getFreeHeap();
      #endif      
            cout << "         " << d.size() << " ints pushed_back in " << endMillis - startMillis << " ms";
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
      std::deque<String> d;
      for (int i = 0; i < 1000; i++)
        d.push_back(String(i));
      unsigned long endMillis = millis();
      #ifdef ESP32
        size_t endHeap = ESP.getFreeHeap();
      #endif      
            cout << "         " << d.size() << " Strings pushed_back in " << endMillis - startMillis << " ms";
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
      std::deque<Cstring<15>> d;
      for (int i = 0; i < 1000; i++)
        d.push_back(Cstring<15>(i));
      unsigned long endMillis = millis();
      #ifdef ESP32
        size_t endHeap = ESP.getFreeHeap();
      #endif      
            cout << "         " << d.size() << " Cstrings pushed_back in " << endMillis - startMillis << " ms";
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
         1000 ints pushed_back in 4 ms using 4016 B
         1000 Strings pushed_back in 397 ms using 16016 B
         1000 Cstrings pushed_back in 20 ms using 18016 B

      18. Performance testing with std::deque
         1000 ints pushed_back in 0 ms using 4312 B
         1000 Strings pushed_back in 14 ms using 17224 B
         1000 Cstrings pushed_back in 18 ms using 19048 B

      15. Trivial data type optimization testing
         300 points pushed_back in 1 ms ms with trivially copying
         300 points pushed_back in 3 ms with constructors and destructors

      16. find, sort, min, max
         1000 ints pushed back in 5 ms
         200 Strings pushed back in 19 ms
         200 Strings sorted in 29 ms
         200 Cstrings pushed back in 5 ms
         200 Cstrings sorted in 8 ms
*/

void loop() {

}
