/*
 * Lightweight STL
 *
 * Copyright (C) 2026 Bojan Jurca
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * ----- lstd::circular_buffer test -----
 */


#include <iostream.h>
#include <circular_buffer.h>
#include <algorithm.h>
using namespace lstd;


// Select which tests to run.

#define TEST_DEFAULT_CONSTRUCTOR
#define TEST_CONSTRUCTOR_WITH_ALLOCATOR
// #define TEST_CONSTRUCTOR_WITH_DEFAULT_ELEMENTS
#define TEST_CONSTRUCTOR_WITH_ELEMENTS
#define TEST_CONSTRUCTOR_FROM_INITIALIZER_LIST
#define TEST_COPY_CONSTRUCTOR
#define TEST_MOVE_CONSTRUCTOR
#define TEST_COPY_ASSIGNMENT
#define TEST_MOVE_ASSIGNMENT
#define TEST_ASSIGNMENT_FROM_INITIALIZER_LIST
#define TEST_PUSH_POP
// #define TEST_INSERT_ERASE
#define TEST_PERFORMANCE
#define TEST_TRIVIAL_OPTIMIZATION
#define TEST_AGORITHM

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


void setup() {
  cout << "----- circular_buffer tests -----\n";

#ifdef TEST_DEFAULT_CONSTRUCTOR
  cout << "\n   1. default constructor\n";
    {
      circular_buffer<int> cb(10);
      cout << "         " << cb << endl;
    }
    {
      circular_buffer<String> cb(10);
      cout << "         " << cb << endl;
    }
#endif

#ifdef TEST_CONSTRUCTOR_WITH_ALLOCATOR
  cout << "\n   2. constructor with custom allocator\n";
    {
      circular_buffer<int, customAllocator> cb(10);
      for (unsigned int i = 0; i < 20; i++)
        cb.push_back(i);
      cb.push_front(-2);
      cout << "         " << cb << endl;
    }
    {
      circular_buffer<String, customAllocator> cb(10);
      cb.push_back("-1");
      for (unsigned int i = 0; i < 20; i++)
        cb.push_back(String(i));
      cb.push_front("-2");
      cout << "         " << cb << endl;
    }
    cout << "         Destructor got tested as well\n";
#endif

#ifdef TEST_CONSTRUCTOR_WITH_DEFAULT_ELEMENTS
// not available
#endif

#ifdef TEST_CONSTRUCTOR_WITH_ELEMENTS
  cout << "\n   4. constructor with 7 elements of value 3\n";
    {
      circular_buffer<int> cb(7, 3);
      for (auto e : cb)
        cout << "         " << e << endl;
    }
    {
      circular_buffer<String> cb(7, "three");
      for (auto e :cb)
        cout << "         " << e << endl;
    }    
    cout << "         iterator got tested as well\n";
#endif

#ifdef TEST_COPY_CONSTRUCTOR
  cout << "\n   5. copy constructor\n";
    {
      circular_buffer<int> cb1 ( { 1, 2, 3 } );
      circular_buffer<int> cb2 = cb1;
      cout << "         " << cb2 << endl;
      if (cb2 == cb1)
        cout << "         == operator got tested as well\n";
      else
        cout << "         SOMETHING WENT WRONG\n";
    }
    {
      circular_buffer<String> cb1 ( { String("one"), String("two"), String("three") } );
      circular_buffer<String> cb2 = cb1;
      cout << "         " << cb2 << endl;
      if (cb2 == cb1)
        cout << "         == operator got tested as well\n";
      else
        cout << "         SOMETHING WENT WRONG\n";
    }
#endif

#ifdef TEST_MOVE_CONSTRUCTOR
  cout << "\n   6. move constructor\n";
    {
      circular_buffer<int> cb1({ 4, 5, 6 });
      circular_buffer<int> cb2(move(cb1));
      cout << "         " << cb1 << endl;
      cout << "         " << cb2 << endl;
    }
    {
      circular_buffer<String> cb1({ String("four"), String("five"), String("six") });
      circular_buffer<String> cb2(move(cb1));
      cout << "         " << cb1 << endl;
      cout << "         " << cb2 << endl;
    }
#endif

#ifdef TEST_CONSTRUCTOR_FROM_INITIALIZER_LIST
  cout << "\n   7. constructor from initializer list\n";
    {
      circular_buffer<int> cb({1, 1, 2, 3, 5, 8, 13, 21});
      cout << "         " << cb << endl;
    }
    {
      circular_buffer<String> cb({String("one"), String("one"), String("two"), String("three"), String("five"), String("eight"), String("thirteen"), String("twenty one")});
      cout << "         " << cb << endl;
    }
    {
      circular_buffer<String> cb({"one", "one", "two", "three", "five", "eight", "thirteen", "twenty one"});
      cout << "         " << cb << endl;
    }
    cout << "         at function got tested as well\n";
#endif

#ifdef TEST_COPY_ASSIGNMENT
  cout << "\n   8. copy assignment\n";
    {
      circular_buffer<int> cb1({ 7, 8, 9 });
      cb1.pop_front();
      cb1.push_back(10);
      circular_buffer<int> cb2(3);
      cb2 = cb1;
      cout << "         " << cb1 << endl;
      cout << "         " << cb2 << endl;
    }
    {
      circular_buffer<String> cb1({"seven", "eight", "nine" });
      circular_buffer<String> cb2(3);
      cb1.pop_front();
      cb1.push_back("ten");
      cb2 = cb1;
      cout << "         " << cb1 << endl;
      cout << "         " << cb2 << endl;
    }
#endif

#ifdef TEST_MOVE_ASSIGNMENT
  cout << "\n   9. move assignment\n";
    {
      circular_buffer<int> cb1({10, 11, 12});
      cb1.pop_back();
      cb1.push_front(9);
      circular_buffer<int> cb2(3);
      cb2 = move(cb1);
      cout << "         " << cb1 << endl;
      cout << "         " << cb2 << endl;
    }
    {
      circular_buffer<String> cb1({String("ten"), String("eleven"), String("twelve")});
      cb1.pop_back();
      cb1.push_front("nine");
      circular_buffer<String> cb2(3);
      cb2 = move(cb1);
      cout << "         " << cb1 << endl;
      cout << "         " << cb2 << endl;
    }    
#endif

#ifdef TEST_ASSIGNMENT_FROM_INITIALIZER_LIST
  cout << "\n   10. assignment from initializer list\n";
    {
      circular_buffer<int> cb(4);
      cb = { 21, 34, 55, 89 };
      cout << "         " << cb << endl;
    }
    {
      circular_buffer<String> cb(4);
      cb = { String("twenty one"), String("thirty four"), String("fifty five"), String("eighty nine") };
      cout << "         " << cb << endl;
    }
#endif

#ifdef TEST_PUSH_POP
  {
    cout << "\n   11. push, pop, front, back\n";
      circular_buffer<int> cb({1, 2, 3, 4});     cout << "         " << cb << endl;
      cb.pop_front();                  cout << "         " << cb << endl;
      cb.push_back(5);                 cout << "         " << cb << endl;
      cb.pop_front();                  cout << "         " << cb << endl;
      cb.push_back(6);                 cout << "         " << cb << endl;
      cb.pop_front();                  cout << "         " << cb << endl;
      cb.push_back(7);                 cout << "         " << cb << endl;
      cb.pop_front();                  cout << "         " << cb << endl;
      cb.push_back(8);                 cout << "         " << cb << endl;
      cb.pop_front();                  cout << "         " << cb << endl;
      cb.push_back(1);                 cout << "         " << cb << endl;
      cb.pop_front();                  cout << "         " << cb << endl;
      cb.push_back(2);                 cout << "         " << cb << endl;
      cb.pop_front();                  cout << "         " << cb << endl;
      cb.push_back(3);                 cout << "         " << cb << endl;

      cout << "       front: " << cb.front() << endl;
      cout << "       back:  " << cb.back() << endl;

      cb.pop_front();                  cout << "         " << cb << endl;
      cb.push_back(4);                 cout << "         " << cb << endl;
      
      cb = {1, 2, 3, 4};               cout << "         " << cb << endl;
      cb.pop_back();                   cout << "         " << cb << endl;
      cb.push_front(5);                cout << "         " << cb << endl;
      cb.pop_back();                   cout << "         " << cb << endl;
      cb.push_front(6);                cout << "         " << cb << endl;
      cb.pop_back();                   cout << "         " << cb << endl;
      cb.push_front(7);                cout << "         " << cb << endl;
      cb.pop_back();                   cout << "         " << cb << endl;
      cb.push_front(8);                cout << "         " << cb << endl;
      cb.pop_back();                   cout << "         " << cb << endl;
      cb.push_front(1);                cout << "         " << cb << endl;
      cb.pop_back();                   cout << "         " << cb << endl;
      cb.push_front(2);                cout << "         " << cb << endl;
      cb.pop_back();                   cout << "         " << cb << endl;
      cb.push_front(3);                cout << "         " << cb << endl;
      cb.pop_back();                   cout << "         " << cb << endl;
      cb.push_front(4);                cout << "         " << cb << endl;
  }
  {
    cout << "\n   11. push, pop, front, back\n";
      circular_buffer<String> cb({"one", "two", "tree", "four"});  cout << "         " << cb << endl;
      cb.pop_front();                                    cout << "         " << cb << endl;
      cb.push_back("five");                              cout << "         " << cb << endl;
      cb.pop_front();                                    cout << "         " << cb << endl;
      cb.push_back("six");                               cout << "         " << cb << endl;
      cb.pop_front();                                    cout << "         " << cb << endl;
      cb.push_back("seven");                             cout << "         " << cb << endl;
      cb.pop_front();                                    cout << "         " << cb << endl;
      cb.push_back("eight");                             cout << "         " << cb << endl;
      cb.pop_front();                                    cout << "         " << cb << endl;
      cb.push_back("one");                               cout << "         " << cb << endl;
      cb.pop_front();                                    cout << "         " << cb << endl;
      cb.push_back("two");                               cout << "         " << cb << endl;
      cb.pop_front();                                    cout << "         " << cb << endl;
      cb.push_back("three");                             cout << "         " << cb << endl;

      cout << "       front: " << cb.front() << endl;
      cout << "       back:  " << cb.back() << endl;

      cb.pop_front();                                    cout << "         " << cb << endl;
      cb.push_back("four");                              cout << "         " << cb << endl;
  
      cb = {"one", "two", "tree", "four"};               cout << "         " << cb << endl;
      cb.pop_back();                                     cout << "         " << cb << endl;
      cb.push_front("five");                             cout << "         " << cb << endl;
      cb.pop_back();                                     cout << "         " << cb << endl;
      cb.push_front("six");                              cout << "         " << cb << endl;
      cb.pop_back();                                     cout << "         " << cb << endl;
      cb.push_front("seven");                            cout << "         " << cb << endl;
      cb.pop_back();                                     cout << "         " << cb << endl;
      cb.push_front("eight");                            cout << "         " << cb << endl;
      cb.pop_back();                                     cout << "         " << cb << endl;
      cb.push_front("one");                              cout << "         " << cb << endl;
      cb.pop_back();                                     cout << "         " << cb << endl;
      cb.push_front("two");                              cout << "         " << cb << endl;
      cb.pop_back();                                     cout << "         " << cb << endl;
      cb.push_front("three");                            cout << "         " << cb << endl;
      cb.pop_back();                                     cout << "         " << cb << endl;
      cb.push_front("four");                             cout << "         " << cb << endl;
  }  
#endif

#ifdef TEST_INSERT_ERASE
// not available
#endif

#ifdef TEST_PERFORMANCE
  cout << "\n   15. Performance testing\n";
    {
      unsigned long startMillis = millis();
      circular_buffer<int> cb(10);
      for (int i = 0; i < 1000; i++)
        if (cb.push_back(i) != err_ok)
          break;
      unsigned long endMillis = millis();
      cout << "         " << 1000 << " ints pushed_back in " << endMillis - startMillis << " ms\n";
    }
    {
      unsigned long startMillis = millis();
      circular_buffer<String> cb(10);
      for (int i = 0; i < 100; i++)
        if (cb.push_back(String(i)) != err_ok)
          break;
      unsigned long endMillis = millis();
      cout << "         " << 100 << " Strings pushed_back in " << endMillis - startMillis << " ms\n";
    }    
#endif

#ifdef TEST_TRIVIAL_OPTIMIZATION
  cout << "\n   16. Trivial data type optimization testing\n";
    {

      unsigned long startMillis = millis();

      struct point_t {
        float x;
        float y;

        // let the lstd library know this struct is trivially copyable
        using lstd_trivially_copyable __attribute__((unused)) = void;
      };

      point_t point({1, 2});
      circular_buffer<point_t> cb(10); // point_nt is already marked as move constructible
      for (int i = 0; i < 300; i++)
        if (cb.push_back(point) != err_ok)
          break;
      unsigned long endMillis = millis();
      cout << "         " << 300 << " points pushed_back in " << endMillis - startMillis << " ms with trivially copying\n";
    }
    {
      unsigned long startMillis = millis();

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

      point_t point({1, 2});
      circular_buffer<point_t> cb(10); // point_t is already marked as relocatable
      for (int i = 0; i < 300; i++)
        if (cb.push_back(point) != err_ok)
          break;
      unsigned long endMillis = millis();
      cout << "         " << 300 << " points pushed_back in " << endMillis - startMillis << " ms with constructors and destructors\n";
    }
#endif

#ifdef TEST_AGORITHM
    cout << "\n   17. find, sort, min, max\n";
    {
      unsigned long startMillis = millis();
      circular_buffer<int> cb(1000);
      for (int i = 0; i < 1010; i++)
        cb.push_back(random(1000));
      unsigned long endMillis = millis();
      cout << "         " << 1010 << " ints pushed back in " << endMillis - startMillis << " ms\n";

      auto it = min_element(cb.begin(), cb.end());
      if (it != cb.end())
        cout << "         min: " << *it << endl;
      else
        cout << "         not found\n";

      it = max_element(cb.begin(), cb.end());
      if (it != cb.end())
        cout << "         max: " << *it << endl;
      else
        cout << "         not found\n";

      startMillis = millis(); 
      it = find(cb.begin(), cb.end(), 500);
      endMillis = millis();
      if (it != cb.end())
        cout << "         found: " << *it << " in " << endMillis - startMillis << " ms\n";
      else
        cout << "         not found\n";

      it = find(cb.begin(), cb.end(), 1000);
      if (it != cb.end())
        cout << "         found: " << 1000 << endl;
      else
        cout << "         1000 not found\n";

      startMillis = millis(); 
      sort(cb.begin(), cb.end());
      endMillis = millis();
      cout << "         " << cb.size() << " elements sorted in " << endMillis - startMillis << " ms\n";
      cout << "         sorted: " << cb << endl;
      sort(cb.begin(), cb.end(), reverseCompare<int>());
      cout << "         reverse sorted: " << cb << endl;
    }
    {
      unsigned long startMillis = millis();
      circular_buffer<String> cb(200);
      for (int i = 0; i < 210; i++)
        cb.push_back(String(random(1000)));
      unsigned long endMillis = millis();
      cout << "         " << 210 << " Strings pushed back in " << endMillis - startMillis << " ms\n";

      auto it = min_element(cb.begin(), cb.end());
      if (it != cb.end())
        cout << "         min: " << *it << endl;
      else
        cout << "         not found\n";

      it = max_element(cb.begin(), cb.end());
      if (it != cb.end())
        cout << "         max: " << *it << endl;
      else
        cout << "         not found\n";

      startMillis = millis(); 
      it = find(cb.begin(), cb.end(), "100");
      endMillis = millis();
      if (it != cb.end())
        cout << "         found: " << *it << " in " << endMillis - startMillis << " ms\n";
      else
        cout << "         not found\n";

      it = find(cb.begin(), cb.end(), "1000");
      if (it != cb.end())
        cout << "         found: " << "1000" << endl;
      else
        cout << "         1000 not found\n";

      startMillis = millis(); 
      sort(cb.begin(), cb.end());
      endMillis = millis();
      cout << "         " << cb.size() << " elements sorted in " << endMillis - startMillis << " ms\n";
      cout << "         sorted: " << cb << endl;
      sort(cb.begin(), cb.end(), reverseCompare<String>());
      cout << "         reverse sorted: " << cb << endl;
    }
#endif
  cout << "---- end of testing -----\n";
}

void loop() {

}
