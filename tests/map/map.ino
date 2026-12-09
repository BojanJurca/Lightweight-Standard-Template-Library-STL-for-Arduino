/*
 * Lightweight STL
 *
 * Copyright (C) 2026 Bojan Jurca
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * ----- lstd::map test -----
 */


#include <ostream.h>
#include <map.h>
#include <vector.h>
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
// #define TEST_PUSH_POP
#define TEST_INSERT_ERASE
#define TEST_PERFORMANCE
// #define TEST_TRIVIAL_OPTIMIZATION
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

  template<typename T>
  struct reverseCompare {
      bool operator()(const T& a,
                      const T& b) const {
          return a > b;
      }
  };
#endif

#ifdef TEST_WITH_SDT
  #ifndef ARDUINO_ARCH_AVR
    #include <map>

    template <typename K, typename V>
    void printStdMap(const std::map<K, V>& m) {
        cout << "{ size:" << m.size() << ", pairs:[";

        bool first = true;
        for (const auto& p : m) {
            if (!first)
                cout << ",";
            first = false;
            cout << "{" << p.first << "," << p.second << "}";
        }
        cout << "] }" << endl;
    }

  #endif
#endif

void setup() {
  cout << "----- map tests -----\n";

#ifdef TEST_DEFAULT_CONSTRUCTOR
  cout << "\n   1. default constructor\n";
    { // trivial data types
      lstd::map<int, int> m;
      cout << "         " << m << endl;
    }
    { // not-trivial data types
      lstd::map<String, String> m;
      cout << "         " << m << endl;
    }
    { // vector of maps
      vector<lstd::map<int, String>> v = { { {1, "one"} } };
      cout << "         " << v << endl;
    }
#endif

#ifdef TEST_CONSTRUCTOR_WITH_ALLOCATOR
  cout << "\n   2. constructor with custom allocator\n";
    {
      lstd::map<int, int, reverseCompare<int>, customAllocator> m({{1, -1}, {2, -2}, {3, -3}});
      cout << "         " << m << endl;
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
      lstd::map<int, int> m1 ({{1, -1}, {2, -2}, {3, -3}});
      lstd::map<int, int> m2 = m1;
      cout << "         " << m2 << endl;
      if (m2 == m1)
        cout << "         == operator got tested as well\n";
      else
        cout << "         SOMETHING WENT WRONG\n";
    }
#endif

#ifdef TEST_MOVE_CONSTRUCTOR
  cout << "\n   6. move constructor\n";
    {
      lstd::map<int, int> m1 ({{1, -1}, {2, -2}, {3, -3}});
      lstd::map<int, int> m2(move(m1));
      cout << "         " << m1 << endl;
      cout << "         " << m2 << endl;
    }
#endif

#ifdef TEST_CONSTRUCTOR_FROM_INITIALIZER_LIST
  cout << "\n   7. constructor from initializer list\n";
    {
      lstd::map<int, int> m ({{1, -1}, {2, -2}, {3, -3}});
      cout << "         " << m << endl;
    }
#endif

#ifdef TEST_COPY_ASSIGNMENT
  cout << "\n   8. copy assignment\n";
    {
      lstd::map<int, int> m1 ({{1, -1}, {2, -2}, {3, -3}});
      lstd::map<int, int> m2;
      m2 = m1;
      cout << "         " << m1 << endl;
      cout << "         " << m2 << endl;
    }
#endif

#ifdef TEST_MOVE_ASSIGNMENT
  cout << "\n   9. move assignment\n";
    {
      lstd::map<int, int> m1 ({{1, -1}, {2, -2}, {3, -3}});
      lstd::map<int, int> m2;
      m2 = move(m1);
      cout << "         " << m1 << endl;
      cout << "         " << m2 << endl;
    }
#endif

#ifdef TEST_ASSIGNMENT_FROM_INITIALIZER_LIST
  cout << "\n   10. assignment from initializer list\n";
    {
      lstd::map<int, int> m;
      m =  {{1, -1}, {2, -2}, {3, -3}};
      cout << "         " << m << endl;
    }    
#endif

#ifdef TEST_PUSH_POP
// not available
#endif

#ifdef TEST_INSERT_ERASE
  {
    cout << "\n   12. erase\n";
      
      lstd::map<int, int> m;
      m = {{1, -1}, {2, -2}, {3, -3}};
      cout << "         " << m << endl;
      cout << "         erase(2) = " << m.erase(2) << ": " << m << endl;
      cout << "         erase(1) = " << m.erase(1) << ": " << m << endl;
      cout << "         erase(3) = " << m.erase(3) << ": " << m << endl;
      cout << "         erase(4) = " << m.erase(4) << ": " << m << endl;

      auto r = m.insert({1, -1});
      cout << "         insert ? " << r.second << ": " << m << endl;
      r = m.insert(make_pair(1, 1));
      cout << "         insert ? " << r.second << ": " << m << endl;
      r = m.emplace(2, -2);
      cout << "         emplace ? " << r.second << ": " << m << endl;
      m[3] = 3;
      cout << "         operator[] : " << m << endl;
      m[3] = -3;
      cout << "         operator[] : " << m << endl; 
  }
#endif

#ifdef TEST_PERFORMANCE
  cout << "\n   13. Performance testing\n";
    {
      unsigned long startMillis = millis();
      #ifdef ESP32
        size_t startHeap = ESP.getFreeHeap();
      #endif
      lstd::map<int, String> m;
      for (int i = 0; i < 1000; i++) {
        auto r = m.emplace(i, String(i));
        if (!r.second)
          break;
      }
      unsigned long endMillis = millis();
      #ifdef ESP32
        size_t endHeap = ESP.getFreeHeap();
      #endif
      cout << "         " << m.size() << " pairs inserted in " << endMillis - startMillis << " ms";
      #ifdef ESP32
        cout << " using " << startHeap - endHeap << " B\n";
      #else
        cout << endl;
      #endif
      cout << "         " << m << endl;
    }
#endif

#ifdef TEST_TRIVIAL_OPTIMIZATION
// not available
#endif

#ifdef TEST_AGORITHM
    cout << "\n   14. test functionalities that usually are in algorithm.h but not for maps\n";

    lstd::map<int, String> m ( {{1, "one"}, {2, "two"}, {3, "three"}} );

    // fast:
    cout << "     ----- fast operations -----\n";

    auto it = m.begin();
    if (it != m.end())
      cout << "         min pair according to the key = " << *it << endl;
    else
      cout << "         min not found\n";
    cout << "         " << m << endl; 

    it = m.end();
    -- it;
    if (it != m.end())
      cout << "         max pair according to the key = " << *it << endl;
    else
      cout << "         max not found\n";
    cout << "         " << m << endl; 

    auto p = m.find(3);
    if (p)
      cout << "         found " << p->first << " pair: " << *p << endl;
    else
      cout << "         3 not found\n";
    cout << "         " << m << endl; 

    p = m.find(4);
    if (p)
      cout << "         found " << p->first << " pair: " << *p << endl;
    else
      cout << "         4 not found\n";
    cout << "         find 2 with [] operator: " << m[2] << endl;
    cout << "         " << m << endl; 

    // slow:
    cout << "     ----- slow operations -----\n";

    it = min_element(m.begin(), m.end());
    if (it != m.end())
      cout << "         min: " << *it << endl;
    else
      cout << "         min not found\n";
    cout << "         " << m << endl; 

    it = max_element(m.begin(), m.end());
    if (it != m.end())
      cout << "         max: " << *it << endl;
    else
      cout << "         max not found\n";
    cout << "         " << m << endl; 

    #ifndef ARDUINO_ARCH_AVR
      it = lstd::find_if(m.begin(), m.end(), [](const auto& x) { return x.second == "two"; } );
      if (it != m.end())
        cout << "         found " << *it << endl;
      else
        cout << "         two not found\n";
      cout << "         " << m << endl; 
    #endif

#endif

#ifdef TEST_WITH_SDT
  #ifndef ARDUINO_ARCH_AVR

    cout << "\n   15. std-lstd comparison (please wait ...)\n";
    {

      std::map<int, String> stdMap = { {-1, "negative"}, {-2, "negative"} };
      lstd::map<int, String> lstdMap = { {-1, "negative"}, {-2, "negative"} };

      auto mapsAreEqual = [](const auto& a, const auto& b) {
          if (a.size() != b.size())
              return false;

          auto ia = a.begin();
          auto ib = b.begin();

          while (ia != a.end()) {
              if (ia->first != ib->first ||
                  ia->second != ib->second)
                  return false;

              ++ia;
              ++ib;
          }

          return true;
      };


      randomSeed(1);
      for (long i = 0; i < 100000; i++) {
        // cout << "STEP " << i << " --------------------------------------------------\n";
        int r = random(7);
        switch (r) {
          case 0: {
                  int v = random(1000);
                  stdMap.emplace(v, String(v));
                  lstdMap.emplace(v, String(v));
                  // cout << "map::emplace(" << v << ")\n";
                  break;
                  }
          case 1: {
                  int v = random(1000);
                  stdMap.insert( {v, String(v)} );
                  lstdMap.insert( {v, String(v)} );
                  // cout << "map::insert(" << v << ")\n";
                  break;
                  }
          case 2: {
                  int v = random(1000);
                  stdMap[v] = String(v);
                  lstdMap[v] = String(v);
                  // cout << "map::operator[](" << v << " = "  << v << ")\n";
                  break;
                  }
          case 3: [[fallthrough]];
          case 4: [[fallthrough]];
          case 5: {
                  int v = random(1000);
                  stdMap.erase(v);
                  lstdMap.erase(v);
                  // cout << "map::erase(" << v << ")\n";
                  break;
                  }
          case 6: {
                  int v = random(1000);
                  auto stdIt = stdMap.find(v);
                  if (stdIt != stdMap.end())
                    stdMap[r] = v;
                  auto lsdtPtr = lstdMap.find(v);
                  if (lsdtPtr) {
                    lstdMap[r] = v;
                    // cout << "map::find and map::operator[](" << r << " = "  << v << ")\n";
                  }
                  break;
                  }
        }

        /*
        if (!lstdMap.checkTree()) {
          cout << "         lstdMap is not valid at step: " << i << endl;
          // lstdMap.printTree();
          return;
        }
        */
        if (!mapsAreEqual(stdMap, lstdMap)) {
          cout << "         maps are different at step: " << i << endl;
          printStdMap(stdMap);
          cout << endl;
          cout << "         lstdMap: " << lstdMap << endl;
          return;
        }
        
      }
      
      cout << "         maps are equal: " << lstdMap << endl;
    }

    cout << "\n   16. Performance testing with std::map\n";
    {
      unsigned long startMillis = millis();
      #ifdef ESP32
        size_t startHeap = ESP.getFreeHeap();
      #endif
      std::map<int, String> m;
      for (int i = 0; i < 1000; i++) {
        auto r = m.emplace(i, String(i));
        if (!r.second)
          break;
      }
      unsigned long endMillis = millis();
      #ifdef ESP32
        size_t endHeap = ESP.getFreeHeap();
      #endif
      cout << "         " << m.size() << " pairs inserted in " << endMillis - startMillis << " ms";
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
  cout << "----- end of testing -----\n";
}

/*
    13. Performance testing
         1000 pairs inserted in 81 ms using 47992 B

    16. Performance testing with std::map
         1000 pairs inserted in 73 ms using 51992 B
*/

void loop() {

}
