/*
 * Lightweight STL
 *
 * Copyright (C) 2026 Bojan Jurca
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * ----- lstd::queue test -----
 */


#include <iostream.h>
#include <queue.h>
#include <algorithm.h>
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
  cout << "----- queue tests -----\n";

#ifdef TEST_DEFAULT_CONSTRUCTOR
  cout << "\n   1. default constructor\n";
    {
      queue<int> q;
      cout << "         " << q << endl;
    }
    {
      queue<String> q;
      cout << "         " << q << endl;
    }
#endif

#ifdef TEST_CONSTRUCTOR_WITH_ALLOCATOR
  cout << "\n   2. constructor with custom allocator\n";
    {
      queue<int, deque<int, customAllocator>> q;
      for (unsigned int i = 0; i < 10; i++)
        q.push(i);
      cout << "         " << q << endl;
    }
    {
      queue<String, deque<String, customAllocator>> q;
      q.push("-1");
      for (unsigned int i = 0; i < 10; i++)
        q.push(String(i));
      cout << "         " << q << endl;
    }
    cout << "         Destructor got tested as well\n";
#endif

#ifdef TEST_CONSTRUCTOR_WITH_DEFAULT_ELEMENTS
  cout << "\n   3. constructor with 6 default elements\n";
    {
      queue<int> q(6);
      cout << "         " << q << endl;
    }
    {
      queue<String> q(6);
      cout << "         " << q << endl;
    }
#endif

#ifdef TEST_CONSTRUCTOR_WITH_ELEMENTS
  cout << "\n   4. constructor with 2 elements of value 6\n";
    {
      queue<int> q(2, 6);
      for (auto e : q)
        cout << "         " << e << endl;
    }
    {
      queue<String> q(2, "six");
      for (auto e : q)
        cout << "         " << e << endl;
    }    
    cout << "         iterator got tested as well\n";
#endif

#ifdef TEST_COPY_CONSTRUCTOR
  cout << "\n   5. copy constructor\n";
    {
      queue<int> q1 ( { 1, 2, 3 } );
      queue<int> q2 = q1;
      cout << "         " << q2 << endl;
      if (q2 == q1)
        cout << "         == operator got tested as well\n";
      else
        cout << "         SOMETHING WENT WRONG\n";
    }
    {
      queue<String> q1 ( { String("one"), String("two"), String("three") } );
      queue<String> q2 = q1;
      cout << "         " << q2 << endl;
      if (q2 == q1)
        cout << "         == operator got tested as well\n";
      else
        cout << "         SOMETHING WENT WRONG\n";
    }
#endif

#ifdef TEST_MOVE_CONSTRUCTOR
  cout << "\n   6. move constructor\n";
    {
      queue<int> q1({ 4, 5, 6 });
      queue<int> q2(move(q1));
      cout << "         " << q1 << endl;
      cout << "         " << q2 << endl;
    }
    {
      queue<String> q1({ String("four"), String("five"), String("six") });
      queue<String> q2(move(q1));
      cout << "         " << q1 << endl;
      cout << "         " << q2 << endl;
    }
#endif

#ifdef TEST_CONSTRUCTOR_FROM_INITIALIZER_LIST
  cout << "\n   7. constructor from initializer list\n";
    {
      queue<int> q({1, 1, 2, 3, 5, 8, 13, 21});
      cout << "         " << q << endl;
    }
    {
      queue<String> q({String("one"), String("one"), String("two"), String("three"), String("five"), String("eight"), String("thirteen"), String("twenty one")});
      cout << "         " << q << endl;
    }
    {
      queue<String> q({"one", "one", "two", "three", "five", "eight", "thirteen", "twenty one"});
      cout << "         " << q << endl;
    }
    cout << "         at function got tested as well\n";
#endif

#ifdef TEST_COPY_ASSIGNMENT
  cout << "\n   8. copy assignment\n";
    {
      queue<int> q1({ 7, 8, 9 });
      q1.pop();
      q1.push(10);
      queue<int> q2;
      q2 = q1;
      cout << "         " << q1 << endl;
      cout << "         " << q2 << endl;
    }
    {
      queue<String> q1({"seven", "eight", "nine" });
      queue<String> q2;
      q1.pop();
      q1.push("ten");
      q2 = q1;
      cout << "         " << q1 << endl;
      cout << "         " << q2 << endl;
    }
#endif

#ifdef TEST_MOVE_ASSIGNMENT
  cout << "\n   9. move assignment\n";
    {
      queue<int> q1({10, 11, 12});
      q1.pop();
      q1.push(9);
      queue<int> q2;
      q2 = move(q1);
      cout << "         " << q1 << endl;
      cout << "         " << q2 << endl;
    }
    {
      queue<String> q1({String("ten"), String("eleven"), String("twelve")});
      q1.pop();
      q1.push("nine");
      queue<String> q2;
      q2 = move(q1);
      cout << "         " << q1 << endl;
      cout << "         " << q2 << endl;
    }    
#endif

#ifdef TEST_ASSIGNMENT_FROM_INITIALIZER_LIST
  cout << "\n   10. assignment from initializer list\n";
    {
      queue<int> q;
      q = { 21, 34, 55, 89 };
      cout << "         " << q << endl;
    }
    {
      queue<String> q;
      q = { String("twenty one"), String("thirty four"), String("fifty five"), String("eighty nine") };
      cout << "         " << q << endl;
    }
#endif

#ifdef TEST_PUSH_POP
  {
    cout << "\n   11. push, pop, front, back\n";
      queue<int> q({1, 2, 3, 4});     cout << "         " << q << endl;
      q.pop();                  cout << "         " << q << endl;
      q.push(5);                 cout << "         " << q << endl;
      q.pop();                  cout << "         " << q << endl;
      q.push(6);                 cout << "         " << q << endl;
      q.pop();                  cout << "         " << q << endl;
      q.push(7);                 cout << "         " << q << endl;
      q.pop();                  cout << "         " << q << endl;
      q.push(8);                 cout << "         " << q << endl;
      q.reserve(5);                   cout << "         " << q << endl;
      q.pop();                  cout << "         " << q << endl;
      q.push(1);                 cout << "         " << q << endl;
      q.pop();                  cout << "         " << q << endl;
      q.push(2);                 cout << "         " << q << endl;
      q.pop();                  cout << "         " << q << endl;
      q.push(3);                 cout << "         " << q << endl;

      cout << "       front: " << q.front() << endl;
      cout << "       back:  " << q.back() << endl;

      q.pop();                  cout << "         " << q << endl;
      q.push(4);                 cout << "         " << q << endl;
      
      cout << "       shrink_to_fit\n";
      q.shrink_to_fit();
      cout << "         " << q << endl;
  }
  {
    cout << "\n   11. push, pop, front, back\n";
      queue<String> q({"one", "two", "tree", "four"});  cout << "         " << q << endl;
      q.pop();                                    cout << "         " << q << endl;
      q.push("five");                              cout << "         " << q << endl;
      q.pop();                                    cout << "         " << q << endl;
      q.push("six");                               cout << "         " << q << endl;
      q.pop();                                    cout << "         " << q << endl;
      q.push("seven");                             cout << "         " << q << endl;
      q.pop();                                    cout << "         " << q << endl;
      q.push("eight");                             cout << "         " << q << endl;
      q.reserve(5);                                     cout << "         " << q << endl;
      q.pop();                                    cout << "         " << q << endl;
      q.push("one");                               cout << "         " << q << endl;
      q.pop();                                    cout << "         " << q << endl;
      q.push("two");                               cout << "         " << q << endl;
      q.pop();                                    cout << "         " << q << endl;
      q.push("three");                             cout << "         " << q << endl;

      cout << "       front: " << q.front() << endl;
      cout << "       back:  " << q.back() << endl;

      q.pop();                                    cout << "         " << q << endl;
      q.push("four");                              cout << "         " << q << endl;
      
      cout << "       shrink_to_fit\n";
      q.shrink_to_fit();
      cout << "         " << q << endl;
  }  
#endif

#ifdef TEST_INSERT_ERASE
// not supported
#endif

#ifdef TEST_PERFORMANCE
  cout << "\n   15. Performance testing\n";
    {
      unsigned long startMillis = millis();
      queue<int> q;
      for (int i = 0; i < 1000; i++)
        if (q.push(i) != err_ok)
          break;
      unsigned long endMillis = millis();
      cout << "         " << q.size() << " ints pushed in " << endMillis - startMillis << " ms\n";
    }
    {
      unsigned long startMillis = millis();
      queue<String> q;
      for (int i = 0; i < 100; i++)
        if (q.push(String(i)) != err_ok)
          break;
      unsigned long endMillis = millis();
      cout << "         " << q.size() << " Strings pushed in " << endMillis - startMillis << " ms\n";
    }    
#endif


#ifdef TEST_TRIVIAL_OPTIMIZATION
  cout << "\n   16. Trivial data type optimization testing\n";
    {      
      
      struct point_t {
        float x;
        float y;

        // let the lstd library know this struct is trivially copyable
        using lstd_trivially_copyable __attribute__((unused)) = void;
      };

      unsigned long startMillis = millis();
      point_t point({1, 2});
      queue<point_t> q;
      for (int i = 0; i < 300; i++)
        if (q.push(point) != err_ok)
          break;
      unsigned long endMillis = millis();
      cout << "         " << q.size() << " points pushed in " << endMillis - startMillis << " ms with trivially copying\n";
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
      queue<point_t> q; // point_t is already marked as relocatable
      for (int i = 0; i < 300; i++)
        if (q.push(point) != err_ok)
          break;
      unsigned long endMillis = millis();
      cout << "         " << q.size() << " points pushed in " << endMillis - startMillis << " ms with constructors and destructors\n";
    }
#endif


#ifdef TEST_AGORITHM
    cout << "\n   17. find, sort, min, max\n";
    {
      unsigned long startMillis = millis();
      queue<int> q;
      for (int i = 0; i < 1000; i++)
        q.push(random(1000));
      unsigned long endMillis = millis();
      cout << "         " << q.size() << " ints pushed in " << endMillis - startMillis << " ms\n";

      auto it = min_element(q.begin(), q.end());
      if (it != q.end())
        cout << "         min: " << *it << endl;
      else
        cout << "         not found\n";

      it = max_element(q.begin(), q.end());
      if (it != q.end())
        cout << "         max: " << *it << endl;
      else
        cout << "         not found\n";

      startMillis = millis(); 
      it = find(q.begin(), q.end(), 500);
      endMillis = millis();
      if (it != q.end())
        cout << "         found: " << *it << " in " << endMillis - startMillis << " ms\n";
      else
        cout << "         not found\n";

      it = find(q.begin(), q.end(), 1000);
      if (it != q.end())
        cout << "         found: " << 1000 << endl;
      else
        cout << "         1000 not found\n";

      startMillis = millis(); 
      sort(q.begin(), q.end());
      endMillis = millis();
      cout << "         " << q.size() << " elements sorted in " << endMillis - startMillis << " ms\n";
      cout << "         sorted: " << q << endl;
      sort(q.begin(), q.end(), reverseCompare<int>());
      cout << "         reverse sorted: " << q << endl;
    }
    {
      unsigned long startMillis = millis();
      queue<String> q;
      for (int i = 0; i < 200; i++)
        q.push(String(random(1000)));
      unsigned long endMillis = millis();
      cout << "         " << q.size() << " Strings pushed back in " << endMillis - startMillis << " ms\n";

      auto it = min_element(q.begin(), q.end());
      if (it != q.end())
        cout << "         min: " << *it << endl;
      else
        cout << "         not found\n";

      it = max_element(q.begin(), q.end());
      if (it != q.end())
        cout << "         max: " << *it << endl;
      else
        cout << "         not found\n";

      startMillis = millis(); 
      it = find(q.begin(), q.end(), "100");
      endMillis = millis();
      if (it != q.end())
        cout << "         found: " << *it << " in " << endMillis - startMillis << " ms\n";
      else
        cout << "         not found\n";

      it = find(q.begin(), q.end(), "1000");
      if (it != q.end())
        cout << "         found: " << "1000" << endl;
      else
        cout << "         1000 not found\n";

      startMillis = millis(); 
      sort(q.begin(), q.end());
      endMillis = millis();
      cout << "         " << q.size() << " elements sorted in " << endMillis - startMillis << " ms\n";
      cout << "         sorted: " << q << endl;
      sort(q.begin(), q.end(), reverseCompare<String>());
      cout << "         reverse sorted: " << q << endl;
    }
#endif
  cout << "---- end of testing -----\n";
}

void loop() {

}
