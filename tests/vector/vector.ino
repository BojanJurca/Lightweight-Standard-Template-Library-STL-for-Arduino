/*
 * Lightweight STL
 * Copyright (C) 2026 Bojan Jurca
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * ----- lstd::vector test -----
 */


#include <iostream.h>
#include <vector.h>
#include <Cstring.h>
using namespace lstd;


// Select which tests to run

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
#define TEST_WITH_SDT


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
    #include <vector>
  #endif
#endif

void setup() {
  cout << "----- vector tests -----\n";

#ifdef TEST_DEFAULT_CONSTRUCTOR
  cout << "\n   1. default constructor\n";
    {
      // trivially copyable data types
      vector<int> v;
      cout << "         " << v << endl;
    }
    {
      // non-trivially copyable data types
      vector<String> v;
      cout << "         " << v << endl;
    }
    {
      // vector of vectors
      vector<vector<String>> v;
      cout << "         " << v << endl;
    }
#endif

#ifdef TEST_CONSTRUCTOR_WITH_ALLOCATOR
  cout << "\n   2. constructor with custom allocator\n";
    {
      // trivially copyable data types
      vector<int, customAllocator> v;
      for (unsigned int i = 0; i < 10; i++)
        v.push_back(i);
      cout << "         " << v << endl;
    }
    {
      // non-trivially copyable data types
      vector<String, customAllocator> v;
      v.push_back("-1");
      for (unsigned int i = 0; i < 10; i++)
        v.push_back(String(i));
      cout << "         " << v << endl;
    }
    cout << "         Destructor got tested as well\n";
#endif

#ifdef TEST_CONSTRUCTOR_WITH_DEFAULT_ELEMENTS
  cout << "\n   3. constructor with 8 default elements\n";
    {
      // trivially copyable data types
      vector<int> v(8);
      cout << "         " << v << endl;
    }
    {
      // non-trivially copyable data types
      vector<String> v(8);
      cout << "         " << v << endl;
    }
#endif

#ifdef TEST_CONSTRUCTOR_WITH_ELEMENTS
  cout << "\n   4. constructor with 2 elements of value 8\n";
    {
      // trivially copyable data types
      vector<int> v(2, 8);
      for (auto e : v)
        cout << "         " << e << endl;
    }
    {
      // non-trivially copyable data types
      vector<String> v(2, "eight");
      for (auto e : v)
        cout << "         " << e << endl;
    }    
    cout << "         iterator got tested as well\n";
#endif

#ifdef TEST_COPY_CONSTRUCTOR
  cout << "\n   5. copy constructor\n";
    {
      // trivially copyable data types
      vector<int> v1 ( { 1, 2, 3 } );
      vector<int> v2 = v1;
      cout << "         " << v2 << endl;
      if (v2 == v1)
        cout << "         == operator got tested as well\n";
      else
        cout << "         SOMETHING WENT WRONG\n";
    }
    {
      // non-trivially copyable data types
      vector<String> v1 ( { String("one"), String("two"), String("three") } );
      vector<String> v2 = v1;
      cout << "         " << v2 << endl;
      if (v2 == v1)
        cout << "         == operator got tested as well\n";
      else
        cout << "         SOMETHING WENT WRONG\n";
    }
#endif

#ifdef TEST_MOVE_CONSTRUCTOR
  cout << "\n   6. move constructor\n";
    {
      // trivially copyable data types
      vector<int> v1({ 4, 5, 6 });
      vector<int> v2(move(v1));
      cout << "         " << v1 << endl;
      cout << "         " << v2 << endl;
    }
    {
      // non-trivially copyable data types
      vector<String> v1({ String("four"), String("five"), String("eight") });
      vector<String> v2(move(v1));
      cout << "         " << v1 << endl;
      cout << "         " << v2 << endl;
    }
#endif

#ifdef TEST_CONSTRUCTOR_FROM_INITIALIZER_LIST
  cout << "\n   7. constructor from initializer_list\n";
    {
      // trivially copyable data types
      vector<int> v({1, 1, 2, 3, 5, 8, 13, 21});
      cout << "         " << v << endl;
    }
    {
      // non-trivially copyable data types
      vector<String> v({"one", "one", "two", "three", "five", "eight", "thirteen", "twenty one"});
      cout << "         " << v << endl;
    }
    {
      // vector of vectors
      vector<vector<String>> v({{"one", "one"}, {"two", "three", "five"}, {"eight"}, {"thirteen", "twenty one"}});
      cout << "         " << v << endl;
    }
    cout << "         at function got tested as well\n";
#endif

#ifdef TEST_COPY_ASSIGNMENT
  cout << "\n   8. copy assignment\n";
    {
      // trivially copyable data types
      vector<int> v1({ 7, 8, 9 });
      v1.push_back(10);
      vector<int> v2;
      v2 = v1;
      cout << "         " << v1 << endl;
      cout << "         " << v2 << endl;
    }
    {
      // non-trivially copyable data types
      vector<String> v1({"seven", "eight", "nine" });
      vector<String> v2;
      v1.push_back("ten");
      v2 = v1;
      cout << "         " << v1 << endl;
      cout << "         " << v2 << endl;
    }
#endif

#ifdef TEST_MOVE_ASSIGNMENT
  cout << "\n   9. move assignment\n";
    {
      // trivially copyable data types
      vector<int> v1({10, 11, 12});
      v1.pop_back();
      vector<int> v2;
      v2 = move(v1);
      cout << "         " << v1 << endl;
      cout << "         " << v2 << endl;
    }
    {
      // non-trivially copyable data types
      vector<String> v1({String("ten"), String("eleven"), String("twelve")});
      v1.pop_back();
      vector<String> v2;
      v2 = move(v1);
      cout << "         " << v1 << endl;
      cout << "         " << v2 << endl;
    }    
#endif
#ifdef TEST_ASSIGNMENT_FROM_INITIALIZER_LIST
  cout << "\n   10. assignment from initializer_list\n";
    {
      // trivially copyable data types
      vector<int> v;
      v = { 21, 34, 55, 89 };
      cout << "         " << v << endl;
    }
    {
      // non-trivially copyable data types
      vector<String> v;
      v = { String("twenty one"), String("thirty four"), String("fifty five"), String("eighty nine") };
      cout << "         " << v << endl;
    }
#endif

#ifdef TEST_PUSH_POP
  {
    cout << "\n   11. push, pop, front, back\n";
      vector<int> v({1, 2, 3, 4});    cout << "         " << v << endl;
      v.pop_back();                   cout << "         " << v << endl;
      v.push_back(5);                 cout << "         " << v << endl;
      v.push_back(6);                 cout << "         " << v << endl;
      v.push_back(7);                 cout << "         " << v << endl;
      v.push_back(8);                 cout << "         " << v << endl;

      v.reserve(15);                  cout << "         " << v << endl;

      v.push_back(1);                 cout << "         " << v << endl;

      cout << "       front: " << v.front() << endl;
      cout << "       back:  " << v.back() << endl;

      v.push_back(4);                 cout << "         " << v << endl;

      cout << "       shrink_to_fit\n";
      v.shrink_to_fit();
      cout << "         " << v << endl;
  }
  {
      cout << "\n   11. push, pop, front, back\n";
      vector<String> v({"one", "two", "tree", "four"}); cout << "         " << v << endl;
      v.push_back("eight");                               cout << "         " << v << endl;
      v.push_back("seven");                             cout << "         " << v << endl;
      v.push_back("eight");                             cout << "         " << v << endl;
      
      v.reserve(15);                                     cout << "         " << v << endl;
      
      v.push_back("one");                               cout << "         " << v << endl;

      cout << "       front: " << v.front() << endl;
      cout << "       back:  " << v.back() << endl;

      v.push_back("four");                              cout << "         " << v << endl;
      
      cout << "       shrink_to_fit\n";
      v.shrink_to_fit();
      cout << "         " << v << endl;
  }  
#endif

#ifdef TEST_INSERT_ERASE
  {
    cout << "\n   12. insert\n";
      vector<int> v({1});
      v.erase(0);
      v.insert(0, 1);   cout << "         " << v << endl;
      v.insert(1, 3);   cout << "         " << v << endl;
      v.insert(1, 2);   cout << "         " << v << endl;

    cout << "\n   13. erase\n";
      v.erase(1);       cout << "         " << v << endl;
      v.erase(1);       cout << "         " << v << endl;
      v.erase(0);       cout << "         " << v << endl;
  }
  {
    cout << "\n   12. insert\n";
      vector<String> v({"one"});
      v.erase(0);
      v.insert(0, "one");   cout << "         " << v << endl;
      v.insert(1, "three"); cout << "         " << v << endl;
      v.insert(1, "two");   cout << "         " << v << endl;

    cout << "\n   13. erase\n";
      v.erase(1);           cout << "         " << v << endl;
      v.erase(1);           cout << "         " << v << endl;
      v.erase(0);           cout << "         " << v << endl;
  }
#endif

#ifdef TEST_PERFORMANCE
  cout << "\n   14. Performance testing\n";
    {
      unsigned long startMillis = millis();
      #ifdef ESP32
        size_t startHeap = ESP.getFreeHeap();
      #endif
      vector<int> v;
      for (int i = 0; i < 1000; i++)
        if (v.push_back(i) != err_ok)
          break;
      unsigned long endMillis = millis();
      #ifdef ESP32
        size_t endHeap = ESP.getFreeHeap();
      #endif
      cout << "         " << v.size() << " ints pushed_back in " << endMillis - startMillis << " ms";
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
      vector<String> v;
      for (int i = 0; i < 1000; i++)
        if (v.push_back(String(i)) != err_ok)
          break;
      unsigned long endMillis = millis();
      #ifdef ESP32
        size_t endHeap = ESP.getFreeHeap();
      #endif
      cout << "         " << v.size() << " Strings pushed_back in " << endMillis - startMillis << " ms";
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
      vector<Cstring<15>> v;
      for (int i = 0; i < 1000; i++)
        if (v.push_back(Cstring<15>(i)) != err_ok)
          break;
      unsigned long endMillis = millis();
      #ifdef ESP32
        size_t endHeap = ESP.getFreeHeap();
      #endif
      cout << "         " << v.size() << " Cstrings pushed_back in " << endMillis - startMillis << " ms";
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
      vector<point_t> v;
      for (int i = 0; i < 1000; i++)
        if (v.push_back(point) != err_ok)
          break;
      unsigned long endMillis = millis();
      cout << "         " << v.size() << " points pushed_back in " << endMillis - startMillis << " ms with trivially copying\n";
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
      point_t point; point.x = 1; point.y = 2;
      vector<point_t> v;
      for (int i = 0; i < 1000; i++)
        if (v.push_back(point) != err_ok)
          break;
      unsigned long endMillis = millis();
      cout << "         " << v.size() << " points pushed_back in " << endMillis - startMillis << " ms with constructors and destructors\n";
    }   
#endif

#ifdef TEST_AGORITHM
    cout << "\n   16. find, sort, min, max\n";
    {
      unsigned long startMillis = millis();
      vector<int> v;
      for (int i = 0; i < 1000; i++)
        if (v.push_back(random(1000)) != err_ok)
          break;
      unsigned long endMillis = millis();
      cout << "         " << v.size() << " ints pushed_back in " << endMillis - startMillis << " ms\n";

      auto it = min_element(v.begin(), v.end());
      if (it != v.end())
        cout << "         min: " << *it << endl;
      else
        cout << "         not found";

      it = max_element(v.begin(), v.end());
      if (it != v.end())
        cout << "         max: " << *it << endl;
      else
        cout << "         not found\n";

      startMillis = millis(); 
      it = find(v.begin(), v.end(), 500);
      endMillis = millis();
      if (it != v.end())
        cout << "         found: " << *it << " in " << endMillis - startMillis << " ms\n";
      else
        cout << "         not found\n";

      it = find(v.begin(), v.end(), 1000);
      if (it != v.end())
        cout << "         found: " << 1000 << endl;
      else
        cout << "         1000 not found\n";

      startMillis = millis(); 
      sort(v.begin(), v.end());
      endMillis = millis();
      cout << "         " << v.size() << " ints sorted in " << endMillis - startMillis << " ms\n";
      cout << "         sorted: " << v << endl;
      sort(v.begin(), v.end(), reverseCompare<int>());
      cout << "         reverse sorted: " << v << endl;
    }
    {
      unsigned long startMillis = millis();
      vector<String> v;
      for (int i = 0; i < 200; i++)
        if (v.push_back(String(random(i))) != err_ok)
          break;
      unsigned long endMillis = millis();
      cout << "         " << v.size() << " Strings pushed_back in " << endMillis - startMillis << " ms\n";

      auto it = min_element(v.begin(), v.end());
      if (it != v.end())
        cout << "         min: " << *it << endl;
      else
        cout << "         not found";

      it = max_element(v.begin(), v.end());
      if (it != v.end())
        cout << "         max: " << *it << endl;
      else
        cout << "         not found\n";

      startMillis = millis(); 
      it = find(v.begin(), v.end(), String("100"));
      endMillis = millis();
      if (it != v.end())
        cout << "         found: " << *it << " in " << endMillis - startMillis << " ms\n";
      else
        cout << "         not found\n";

      it = find(v.begin(), v.end(), "200");
      if (it != v.end())
        cout << "         found: " << "200" << endl;
      else
        cout << "         200 not found\n";

      startMillis = millis(); 
      sort(v.begin(), v.end());
      endMillis = millis();
      cout << "         " << v.size() << " Strings sorted in " << endMillis - startMillis << " ms\n"; 
    }
    {
      unsigned long startMillis = millis();
      vector<Cstring<15>> v;
      for (int i = 0; i < 200; i++)
        if (v.push_back(Cstring<15>(random(i))) != err_ok)
          break;
      unsigned long endMillis = millis();
      cout << "         " << v.size() << " Cstrings pushed_back in " << endMillis - startMillis << " ms\n";

      auto it = min_element(v.begin(), v.end());
      if (it != v.end())
        cout << "         min: " << *it << endl;
      else
        cout << "         not found";

      it = max_element(v.begin(), v.end());
      if (it != v.end())
        cout << "         max: " << *it << endl;
      else
        cout << "         not found\n";

      startMillis = millis(); 
      it = find(v.begin(), v.end(), Cstring<15>("100"));
      endMillis = millis();
      if (it != v.end())
        cout << "         found: " << *it << " in " << endMillis - startMillis << " ms\n";
      else
        cout << "         not found\n";

      it = find(v.begin(), v.end(), "200");
      if (it != v.end())
        cout << "         found: " << "200" << endl;
      else
        cout << "         200 not found\n";

      startMillis = millis(); 
      sort(v.begin(), v.end());
      endMillis = millis();
      cout << "         " << v.size() << " Cstrings sorted in " << endMillis - startMillis << " ms\n"; 
    }
    {
      vector<const char*> v = {"one", "two", "three"};
      sort(v.begin(), v.end(), [](const char* a, const char* b) { return strcmp(a, b) < 0; });
      cout << "         " << v.size() << " const chars* sorted: " << v << endl;
    }   
#endif

#ifdef TEST_WITH_SDT
  #ifdef ESP32
    cout << "\n   17. std-lstd comparison, please wait ...\n";
    {
      std::vector<int> stdVector;
      lstd::vector<int> lstdVector;

      randomSeed(1);
      for (long i = 0; i < 100000; i++) {
        int r = random(5);
        switch (r) {
          case 0: {
                  int v = random(1000);
                  stdVector.push_back(v);
                  lstdVector.push_back(v);
                  break;
                  }
          case 1: 
                  if (stdVector.size() > 0)
                    stdVector.pop_back();
                  if (lstdVector.size() > 0)
                    lstdVector.pop_back();
                  break;
          case 2: {
                    int idx = random(stdVector.size());
                    int v = random(1000);
                    if (lstdVector.size() > 0) {
                      stdVector.insert(stdVector.begin() + idx, v);
                      lstdVector.insert(lstdVector.begin() + idx, v);
                    }
                    break;
                  }
          case 3: {
                    int idx = random(stdVector.size());
                    if (stdVector.size() > 0) {
                      auto it = std::find(stdVector.begin(), stdVector.end(), stdVector[idx]);
                      if (it != stdVector.end()) {
                        stdVector.erase(it);
                      } else {
                      }
                    }
                    if (lstdVector.size() > 0) {
                      auto it = lstd::find(lstdVector.begin(), lstdVector.end(), lstdVector[idx]);
                      if (it != lstdVector.end()) {
                        lstdVector.erase(it);
                      }
                    }
                    break;
                  }
          case 4:
                  stdVector.shrink_to_fit();
                  lstdVector.shrink_to_fit();
                  break;
        }

        auto vectorsAreEqual = [](const auto& a, const auto& b) {
          if (a.size() != b.size())
            return false;
          for (size_t i = 0; i < a.size(); i++)
            if (!(a[i] == b[i]))
              return false;
          return true;
        };

        if (!vectorsAreEqual(stdVector, lstdVector)) {
          cout << "         vectors are different:\n";
          cout << "         stdVector:  ["; for (size_t  i = 0; i < stdVector.size(); i++) { if (i) cout << ","; cout << stdVector[i];} cout << "]\n";
          cout << "         lstdVector: " << lstdVector << endl;
          return;
        }
      }

      cout << "         vectors are equal: " << lstdVector << endl;
    }
    {
      std::vector<String> stdVector;
      lstd::vector<String> lstdVector;

      randomSeed(0);
      for (long i = 0; i < 100000; i++) {
        int r = random(5);
        switch (r) {
          case 0: {
                  String v = String(random(1000));
                  // cout << "                  push_back " << v << endl;
                  stdVector.push_back(v);
                  lstdVector.push_back(v);
                  break;
                  }
          case 1: // cout << "                  pop_back " << endl;
                  if (stdVector.size() > 0)
                    stdVector.pop_back();
                  if (lstdVector.size() > 0)
                    lstdVector.pop_back();
                  break;
          case 2: {
                    int idx = random(stdVector.size());
                    String v = String(random(1000));
                    // cout << "                  insert " << idx << ", " << v << endl;
                    if (lstdVector.size() > 0) {
                      stdVector.insert(stdVector.begin() + idx, v);
                      lstdVector.insert(lstdVector.begin() + idx, v);
                    }
                    break;
                  }
          case 3: {
                    int idx = random(stdVector.size());
                    // cout << "                  erase " ;
                    if (stdVector.size() > 0) {
                      auto it = std::find(stdVector.begin(), stdVector.end(), stdVector[idx]);
                      if (it != stdVector.end()) {
                        // cout << it - stdVector.begin();
                        stdVector.erase(it);
                      } else {
                        // cout << "not found\n";
                      }
                    } else {
                      // cout << endl;
                    }
                    if (lstdVector.size() > 0) {
                      auto it = lstd::find(lstdVector.begin(), lstdVector.end(), lstdVector[idx]);
                      if (it != lstdVector.end()) {
                        // cout << it - lstdVector.begin();
                        lstdVector.erase(it);
                      } else {
                        // cout << "not found\n";
                      }
                    } else {
                      // cout << endl;
                    }
                    break;
                  }
          case 4: // cout << "                  shrink_to_fit\n";
                  stdVector.shrink_to_fit();
                  lstdVector.shrink_to_fit();
                  break;
        }

        auto vectorsAreEqual = [](const auto& a, const auto& b) {
          if (a.size() != b.size())
            return false;
          for (size_t i = 0; i < a.size(); i++)
            if (!(a[i] == b[i]))
              return false;
          return true;
        };

        if (!vectorsAreEqual(stdVector, lstdVector)) {
          cout << "         vectors are different:\n";
          cout << "         stdVector:  ["; for (size_t  i = 0; i < stdVector.size(); i++) { if (i) cout << ","; cout << stdVector[i];} cout << "]\n";
          cout << "         lstdVector: " << lstdVector << endl;
          return;
        }
      }

      cout << "         vectors are equal: " << lstdVector << endl;
    }
  cout << "\n   18. Performance testing with std:::vector\n";
    {
      unsigned long startMillis = millis();
      #ifdef ESP32
        size_t startHeap = ESP.getFreeHeap();
      #endif
      std::vector<int> v;
      for (int i = 0; i < 1000; i++)
        v.push_back(i);
      unsigned long endMillis = millis();
      #ifdef ESP32
        size_t endHeap = ESP.getFreeHeap();
      #endif
      cout << "         " << v.size() << " ints pushed_back in " << endMillis - startMillis << " ms";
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
      std::vector<String> v;
      for (int i = 0; i < 1000; i++)
        v.push_back(String(i));
      unsigned long endMillis = millis();
      #ifdef ESP32
        size_t endHeap = ESP.getFreeHeap();
      #endif
      cout << "         " << v.size() << " Strings pushed_back in " << endMillis - startMillis << " ms";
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
      std::vector<Cstring<15>> v;
      for (int i = 0; i < 1000; i++)
        v.push_back(Cstring<15>(i));
      unsigned long endMillis = millis();
      #ifdef ESP32
        size_t endHeap = ESP.getFreeHeap();
      #endif
      cout << "         " << v.size() << " Cstrings pushed_back in " << endMillis - startMillis << " ms";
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
         1000 ints pushed_back in 3 ms using 4016 B
         1000 Strings pushed_back in 356 ms using 16016 B
         1000 Cstrings pushed_back in 20 ms using 18016 B

    18. Performance testing with std:::vector
         1000 ints pushed_back in 1 ms using 4112 B
         1000 Strings pushed_back in 18 ms using 16400 B
         1000 Cstrings pushed_back in 19 ms using 18448 B

    15. Trivial data type optimization testing
         1000 points pushed_back in 2 ms with trivially copying
         1000 points pushed_back in 18 ms with constructors and destructors

    16. find, sort, min, max
         1000 ints sorted in 4 ms
         200 Strings sorted in 24 ms
         200 Cstrings sorted in 6 ms

*/

void loop() {

}
