/*
 * Lightweight STL
 *
 * Bojan Jurca with Copilot and Gemini, 2026
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Exception-free implementation of lstd::map
 */

#pragma once
#ifndef __MAP_H__
	#define __MAP_H__

    #include <Arduino.h>

	#ifdef __ALGORITHM_H__
		#pragma message("Please include map.h prior to including algorithm.h")
	#endif

    // ----- TUNING PARAMETERS -----

    #define __MAP_MAX_STACK_SIZE__ 32   // statically allocated stack needed for iterating through elements,
                                        // the capacity of AVL tree is at least N(h) = 1 + N(h-1) + N(h-2) and 2^h - 1 at most
                                        // the way insert checks are implemented here we stop one level sooner so 
                                        // guaranteed capacity is even lower - at least 5.702.885 pairs and at most 4.294.967.295 pairs

    #include <new>
    #include "compare.h"
    #include "allocator.h"
    #include "traits.h"

	// Missing std::initializer_list
	#ifdef ARDUINO_ARCH_AVR
		#ifndef __LSTD_INITIALIZER_LIST_DEFINED__
			#define __LSTD_INITIALIZER_LIST_DEFINED__
			namespace std {
					template<class T>
					class initializer_list {
					public:
							using value_type      = T;
							using reference       = const T&;
							using const_reference = const T&;
							using size_type       = size_t;
							using iterator        = const T*;
							using const_iterator  = const T*;

					private:
							iterator _M_array;
							size_type _M_len;

							// Compiler expects:
							constexpr initializer_list(const_iterator a, size_type l) noexcept
									: _M_array(a), _M_len(l) {}

					public:
							constexpr initializer_list() noexcept : _M_array(nullptr), _M_len(0) {}
							constexpr size_type size() const noexcept { return _M_len; }
							constexpr const_iterator begin() const noexcept { return _M_array; }
							constexpr const_iterator end() const noexcept { return _M_array + _M_len; }
					};
			}
		#endif
	#else
			#include <initializer_list>
	#endif

	namespace lstd {

        // Error codes
        #define err_ok              ((signed char) 0b00000000)  //    0 - no error
        #define err_bad_alloc       ((signed char) 0b10000001)  // -127 - out of memory
        #define err_not_found       ((signed char) 0b10000100)  // -124 - key is not found
        #define err_not_unique      ((signed char) 0b10001000)  // -120 - key is not unique

		// Missing std::move function
		#ifdef ARDUINO_ARCH_AVR
			#ifndef __LSTD_MOVE_DEFINED__
				#define __LSTD_MOVE_DEFINED__
				template<typename T>
				inline typename remove_reference<T>::type&& move(T&& obj) noexcept {
					return static_cast<typename remove_reference<T>::type&&>(obj);
				}
			#endif
		#else
			using std::move;
		#endif

        // Validity checking helper
        template <typename U>
        inline typename enable_if<is_trivially_copyable<U>::value, bool>::type
        __is_valid__(const U&) noexcept {
            return true;
        }

        template <typename U>
        inline typename enable_if<!is_trivially_copyable<U>::value, bool>::type
        __is_valid__(const U& member) noexcept {
            return static_cast<bool>(member);
        }

        // Pair
        template <typename T1, typename T2>
        struct pair {
                T1 first;
                T2 second;

            public:

                // true if first and second are valid
                explicit operator bool() const noexcept {
                    return __is_valid__(first) && __is_valid__(second);
                }            

                // Default constructor
                pair() : first(), second() {}

                // Constructor with values
                pair(const T1& a, const T2& b) : first(a), second(b) {}

                // Copy constructor
                template <typename U1, typename U2>
                pair(const pair<U1, U2>& pr) : first(pr.first), second(pr.second) {}

                // Move constructor that does not fail
                pair(pair&& other) noexcept : first(move(other.first)), second(move(other.second)) {
                    static_assert(is_trivially_copyable<T1>::value || __has_move_ctor__<T1>::value,
                                "First type T1 in lstd::pair must be trivially copyable or have a move constructor.");
                    static_assert(is_trivially_copyable<T2>::value || __has_move_ctor__<T2>::value,
                                "Second type T2 in lstd::pair must be trivially copyable or have a move constructor.");
                }

                pair& operator=(const pair& other) = default; 
                pair(const pair&) = default;
                pair& operator=(pair&&) = default;

                ~pair() = default;

                // Pair comparison
                bool operator==(const pair& other) const {
                    return first == other.first && second == other.second;
                }

                bool operator<(const pair& other) const {
                    if (first < other.first)
                        return true;
                    if (other.first < first)
                        return false;
                    return second < other.second;
                }

                #ifdef __OSTREAM_H__
                    // Print pair to ostream for debugging purposes
                    friend ostream& operator << (ostream& os, const pair& pr) {
                        return os << "{" << pr.first << "," << pr.second << "}";
                    }
                #endif
        };

        // Let the lstd library know if pair is trivially copyable
        template <typename T1, typename T2>
        struct is_trivially_copyable<pair<T1, T2>> {
            static const bool value = is_trivially_copyable<T1>::value && is_trivially_copyable<T2>::value;
        };

        // Let the lstd library know if pair has a move constructor
        template <typename T1, typename T2>
        struct __has_move_ctor__<pair<T1, T2>> {
            static const bool value = (is_trivially_copyable<T1>::value || __has_move_ctor__<T1>::value) &&
                                      (is_trivially_copyable<T2>::value || __has_move_ctor__<T2>::value);
        };

        template <typename T1, typename T2>
        pair<T1, T2> make_pair(const T1& first, const T2& second) {

            static_assert(
                is_trivially_copyable<T1>::value,
                "\n\n"
                "make_pair() is allowed only for relocatable T1.\n"
                "Non-relocatable types may require memory allocation during copying.\n"
                "Construct pair<T1,T2> explicitly instead.\n"
            );

            static_assert(
                is_trivially_copyable<T2>::value,
                "\n\n"
                "make_pair() is allowed only for relocatable T2.\n"
                "Non-relocatable types may require memory allocation during copying.\n"
                "Construct pair<T1,T2> explicitly instead.\n"
            );

            return { first, second };
        }

        template<class Key, class T, typename Compare = compare<const Key>, template<typename> class Allocator = allocator>
        class map {

            private: 

                mutable signed char __errorFlags__ = err_ok;

                // Helper to reset __dummyValue1__ to __dummyValue2__ without using operator= on non-trivial types
                template <bool IsTrivial = is_trivially_copyable<T>::value>
                typename enable_if<IsTrivial, T&>::type
                __reset_dummy__ () const {
                    __dummyValue1__ = __dummyValue2__;
                    return __dummyValue1__;
                }

                template <bool IsTrivial = is_trivially_copyable<T>::value>
                typename enable_if<!IsTrivial, T&>::type
                __reset_dummy__ () const {
                    __dummyValue1__.T::~T();
                    new (&__dummyValue1__) T(__dummyValue2__);
                    return __dummyValue1__;
                }

            public:

                signed char errorFlags() const { return __errorFlags__ & 0b01111111; }
                void clearErrorFlags() { __errorFlags__ = err_ok; }
                // bool operator that tells if construction succeeded
                explicit operator bool() const noexcept { return (errorFlags() & err_bad_alloc) == err_ok; }

                /*
                    Default constructor
                */
                map() {}

                /*
                    Constructor from brace enclosed initializer list.
                    Sets the error flags if error occurs.
                    Example: map<int, String> mpB = { {1, "one"}, {2, "two"} };
                */
                map(std::initializer_list<pair<const Key, T>> ilist) {
                    for (const auto& pr : ilist) {
                        if (!pr) {
                            __clear__(&__root__);
                            __errorFlags__ = err_bad_alloc;
                            return;
                        }

                        node_t *pInserted = nullptr; 
                        signed char h = __insert__(&__root__, 0, pr.first, pr.second, &pInserted);
                        if (h >= 0) {
                            __height__ = h;
                        } else if (h == err_bad_alloc) {
                            __clear__(&__root__);
                            __errorFlags__ = err_bad_alloc;
                            return;
                        }
                    }
                }

                /*
                    Copy constructor.
                    Sets the error flag in case of an error.
                    Example: map<int, int> m2 = m1;
                */
                map(const map& other) {
                    __errorFlags__ = (other.errorFlags() & err_bad_alloc) ? err_bad_alloc : err_ok;

                    for (const auto& pr : other) {
                        node_t *pInserted = nullptr; 
                        signed char h = __insert__(&__root__, 0, pr.first, pr.second, &pInserted);
                        if (h < 0) {
                            if (h == err_bad_alloc) {
                                __clear__(&__root__);
                                __errorFlags__ = err_bad_alloc;
                                return;
                            }
                        } else {
                            __height__ = h;
                        }
                    }                
                }

                /*
                    Move constructor.
                    Sets the error flag in case of an error.
                    Example: map<int, int> m2(move(m1));
                         or: map<int, int> m2 = move(m1);
                */
                map(map&& other) {
                    __root__ = other.__root__;
                    __size__ = other.__size__;
                    __height__ = other.__height__;
                    __errorFlags__ = (other.errorFlags() & err_bad_alloc) ? err_bad_alloc : err_ok;
                    other.__root__ = nullptr;
                    other.__size__ = 0;
                    other.__height__ = 0;
                    other.__errorFlags__ = err_ok;
                }

                /*
                    Copy assignment.
                    Sets the error flag in case of an error.
                    Example: m1 = m2;
                */
                map& operator=(const map& other) {
                    if (this == &other)
                        return *this;

                    map tmp(other);
                    if (tmp.errorFlags() != err_ok) {
                        __errorFlags__ |= tmp.errorFlags();
                        return *this;
                    }

                    *this = move(tmp);
                    return *this;
                }

                /*
                    Move assignment.
                    Sets the error flag in case of an error.
                    Example: m2 = move(m1);
                */
                map& operator=(map&& other) {
                    if (this == &other)
                        return *this;

                    clear();

                    __root__ = other.__root__;
                    __size__ = other.__size__;
                    __height__ = other.__height__;
                    __errorFlags__ = (other.errorFlags() & err_bad_alloc) ? err_bad_alloc : err_ok;
                    other.__root__ = nullptr;
                    other.__size__ = 0;
                    other.__height__ = 0;
                    other.__errorFlags__ = err_ok;

                    return *this;
                }

                /*
                    Assigns map from an initializer list.
                    Sets the error flag in case of an error.
                    Example: m = {{1,"one"}, {2,"two"}, {3,"three"}};
                */
                map& operator=(std::initializer_list<pair<const Key, T>> ilist) {
                    map tmp(ilist);
                    if (tmp.errorFlags()) {
                        __errorFlags__ |= tmp.errorFlags();
                        return *this;
                    }
                    
                    *this = move(tmp);
                    return *this;
                }

                /*
                    Destructor
                */
                ~map() { __clear__(&__root__); }

                /*
                    Returns the number of pairs.
                */
                size_t size() const { return __size__; }

                /*
                    Returns the height of balanced binary search tree.
                */
                signed char height() const { return __height__; }

                /*
                    Checks if there are no pairs.
                */
                bool empty() const { return __size__ == 0; }

                /*
                    Clears all the pairs.
                */
                void clear() { 
                    __clear__(&__root__); 
                    clearErrorFlags();
                    __root__ = nullptr;
                    __size__ = 0;
                    __height__ = 0;
                } 

                /*
                    [] operator enables map elements to be conveniently addressed by their keys like:
                        value = mp [key];
                           or
                        mp [key] = value;
                */

                // mp [key] = value version of [] operator
                T &operator [] (const Key& key) {
                    if (!__is_valid__(key)) {
                        __errorFlags__ |= err_bad_alloc;
                        return __reset_dummy__();
                    }

                    pair<const Key, T>* p = find(key);
                    if (p)
                        return p->second;

                    // else - not found, insert a new pair
                    node_t *pInserted = nullptr; 
                    signed char h = __insert__(&__root__, 0, key, __dummyValue2__, &pInserted);
                    if (h >= 0) {
                        __height__ = h;
                        return pInserted->pr.second;
                    }

                    return __reset_dummy__();
                }

                // value = mp [key] version of [] operator (similar as above, but without inserting a key)
                const T &operator [] (const Key& key) const {
                    if (!__is_valid__(key)) {
                        __errorFlags__ |= err_bad_alloc;
                        return __reset_dummy__();
                    }

                    node_t *p = __root__;
                    while (p != nullptr) {
                        if (Compare()(key, p->pr.first)) 
                            p = p->leftSubtree;
                        else if (Compare()(p->pr.first, key)) 
                            p = p->rightSubtree;
                        else {
                            return p->pr.second;
                        }
                    }

                    return __reset_dummy__();
                }

                /*
                    Erases the pair identified by key from the tree
                    Returns the number of pairs erased: 0 or 1
                */
                size_t erase(const Key& key) {
                    if (!__is_valid__(key)) {
                        __errorFlags__ |= err_bad_alloc;
                        return 0;
                    }

                    signed char h = __erase__(&__root__, key, false); 
                    if (h >= 0) {
                        __height__ = h;
                        __size__--;
                        return 1;
                    }
                    return 0;
                }

                /*
                    Inserts a new pair.
                    Returns pointer to this pair and success (bool)
                */
                pair<pair<const Key, T>*, bool> insert(const pair<const Key, T>& pr) {
                    return emplace(pr.first, pr.second);
                }

                /*
                    Inserts a new pair.
                    Returns pointer to this pair and success (bool)
                */
                pair<pair<const Key, T>*, bool> emplace(const Key& key, const T& value) {
                    if (!__is_valid__(key) || !__is_valid__(value)) {
                        __errorFlags__ |= err_bad_alloc;
                        return {nullptr, false};
                    }

                    node_t *pInserted = nullptr;
                    signed char h = __insert__(&__root__, 0, key, value, &pInserted);
                    if (h < 0)
                        return {nullptr, false};
                            
                    __height__ = h;

                    if (pInserted == nullptr) {
                        __errorFlags__ |= err_bad_alloc;
                        return {nullptr, false};
                    }                
                    return { &(pInserted->pr), true };                
                }

                /*
                    Iterator
                */
            private:
                struct node_t;

            public:
                class iterator {
                    public:
                        // Helpers for algorithm.h
                        typedef bidirectional_iterator_tag iterator_category;
                        typedef pair<const Key, T> value_type;

                        iterator(const map* mp, bool pointToFirstPair) {
                            __mp__ = mp;

                            if (!pointToFirstPair || __mp__->size() == 0)
                                return;

                            map::node_t* p = mp->__root__;
                            while (p) {
                                __stack__[++__stackPointer__] = p;                      
                                p = p->leftSubtree;
                            }
                            __lastVisitedPair__ = __stack__[__stackPointer__];
                        }

                        iterator(Key key, map* mp) {
                            __mp__ = mp;

                            if (__mp__->size() == 0)
                                return;

                            map::node_t* p = mp->__root__;
                            while (p) {
                                __stack__[++__stackPointer__] = p;            

                                if (Compare()(key, p->pr.first)) 
                                    p = p->leftSubtree;
                                else if (Compare()(p->pr.first, key)) 
                                    p = p->rightSubtree;
                                else {
                                    __lastVisitedPair__ = __stack__[__stackPointer__];
                                    return;
                                }
                            }

                            __stackPointer__ = -1;
                            __lastVisitedPair__ = nullptr;
                        }

                        pair<const Key, T>& operator *() { return (__lastVisitedPair__->pr); }
                        pair<const Key, T>* operator -> () { return &(__lastVisitedPair__->pr); }

                        iterator& operator ++ () { 
                            if (__stack__[__stackPointer__]->rightSubtree != nullptr) {
                                map::node_t* p = __stack__[__stackPointer__]->rightSubtree;
                                if (p && p != __stack__[__stackPointer__ + 1]) {
                                    while (p) {
                                        __stack__[++__stackPointer__] = p;
                                        p = p->leftSubtree;
                                    }
                                    __lastVisitedPair__ = __stack__[__stackPointer__];
                                    return *this;
                                }
                            }
                            {
                                int8_t i = __stackPointer__;
                                if (--__stackPointer__ >= 0)
                                    while (__stackPointer__ >= 0 && Compare()(__stack__[__stackPointer__]->pr.first, __stack__[i]->pr.first)) 
                                        __stackPointer__--;

                                if (__stackPointer__ >= 0)
                                    __lastVisitedPair__ = __stack__[__stackPointer__];
                                else
                                    __lastVisitedPair__ = nullptr;

                                return *this;
                            }
                        }  

                        iterator& operator -- () { 
                            if (__lastVisitedPair__ == nullptr) {
                                if (__mp__->size() == 0) return *this;
                
                                map::node_t* p = __mp__->__root__;
                                while (p) {
                                    __stack__[++__stackPointer__] = p;                      
                                    p = p->rightSubtree;
                                }
                                __lastVisitedPair__ = __stack__[__stackPointer__];
                                return *this;
                            }

                            if (__stack__[__stackPointer__]->leftSubtree != nullptr) {
                                map::node_t* p = __stack__[__stackPointer__]->leftSubtree;
                                if (p && p != __stack__[__stackPointer__ + 1]) {
                                    while (p) {
                                        __stack__[++__stackPointer__] = p;
                                        p = p->rightSubtree;
                                    }
                                    __lastVisitedPair__ = __stack__[__stackPointer__];
                                    return *this; 
                                }
                            }
                            {
                                int8_t i = __stackPointer__;
                                if (--__stackPointer__ >= 0)
                                    while (__stackPointer__ >= 0 && Compare()(__stack__[i]->pr.first, __stack__[__stackPointer__]->pr.first)) 
                                        __stackPointer__--;

                                if (__stackPointer__ >= 0)
                                    __lastVisitedPair__ = __stack__[__stackPointer__];
                                else
                                    __lastVisitedPair__ = nullptr;

                                return *this;
                            }
                        }

                        friend bool operator != (const iterator& a, const iterator& b) { return a.__lastVisitedPair__ != b.__lastVisitedPair__; }
                        friend bool operator == (const iterator& a, const iterator& b) { return a.__lastVisitedPair__ == b.__lastVisitedPair__; }

                        explicit operator bool () const noexcept { return __lastVisitedPair__ != nullptr; }
                
                    private:
                        const map* __mp__ = nullptr;
                        map::node_t *__stack__[__MAP_MAX_STACK_SIZE__] = {};
                        int8_t __stackPointer__ = -1;
                        map::node_t *__lastVisitedPair__ = nullptr;
                };      

                iterator begin() { return iterator(this, true); }
                iterator end()   { return iterator(this, false); }

                const iterator begin() const { return iterator(this, true); }
                const iterator end() const { return iterator(this, false); }

                /*
                    Finds a pair with given key.
                    Returns pointer to this pair or nullptr if not found
                */
                pair<const Key, T>* find(const Key& key) {
                    if (!__is_valid__(key)) {
                        __errorFlags__ |= err_bad_alloc;
                        return nullptr;
                    }

                    node_t *p = __root__;
                    while (p != nullptr) {
                        if (Compare()(key, p->pr.first)) 
                            p = p->leftSubtree;
                        else if (Compare()(p->pr.first, key)) 
                            p = p->rightSubtree;
                        else {
                            return &(p->pr);
                        }
                    }

                    return nullptr;
                }

                const pair<const Key, T>* find(const Key& key) const {
                    return const_cast<map*>(this)->find(key);
                } 

                #ifdef __OSTREAM_H__
                    friend ostream& operator << (ostream& os, const map& m) {
                        os << "{ error:";
                        if (!m.errorFlags())
                            os << " err_ok";
                        if (m.errorFlags() & err_bad_alloc)
                            os << " err_bad_alloc";
                        if (m.errorFlags() & err_not_found)
                            os << " err_not_found";
                        if (m.errorFlags() & err_not_unique)
                            os << " err_not_unique";
                        os << ", size:" << m.size() << ", height:" << m.height() << ", pairs:[";
                        bool first = true;
                        for (const auto& pr : m) {
                            if (!first)
                                os << ",";
                            first = false;
                            os << pr;
                        }
                        os << "] }";
                        return os;
                    }

                    public:
                        void printTree() const {
                            cout << "\nTREE:\n";
                            __printTree__(__root__, "", true);
                            cout << endl;
                        }
                        void printTree(node_t* p) const {
                            cout << "\nSUBTREE:\n";
                            __printTree__(p, "", true);
                            cout << endl;
                        }

                    private:
                        void __printTree__(node_t *p, const char *prefix, bool isLeft) const {
                            if (p == nullptr)
                                return;
                            cout << prefix;
                            cout << (isLeft ? "├── " : "└── ");
                            cout << p->pr.first << " [L=" << int(p->leftSubtreeHeight) << ",R=" << int(p->rightSubtreeHeight) << "]\n";
                            
                            char nextPrefix[80];
                            strcpy(nextPrefix, prefix);
                            strcat(nextPrefix, isLeft ? "│   " : "    ");

                            if (p->leftSubtree || p->rightSubtree) {
                                if (p->leftSubtree)
                                    __printTree__(p->leftSubtree, nextPrefix, true);
                                else
                                    cout << nextPrefix << "├── nullptr\n";

                                if (p->rightSubtree)
                                    __printTree__(p->rightSubtree, nextPrefix, false);
                                else
                                    cout << nextPrefix << "└── nullptr\n";
                            }
                        }

                    public:
                        bool checkTree() const {
                            bool ok = true;
                            signed char h = __checkTree__(__root__, nullptr, nullptr, ok);
                            cout << "checkTree(): " << (ok ? "OK" : "ERROR") << ", height=" << int(h) << endl;
                            return ok;
                        }

                    private:
                        signed char __checkTree__(node_t *p, const Key *minKey, const Key *maxKey, bool& ok) const {
                            if (p == nullptr)
                                return 0;

                            if (minKey && !Compare()(*minKey, p->pr.first)) {
                                cout << "BST ERROR at node " << p->pr.first << endl;
                                ok = false;
                            }
                            if (maxKey && !Compare()(p->pr.first, *maxKey)) {
                                cout << "BST ERROR at node " << p->pr.first << endl;
                                ok = false;
                            }

                            signed char leftHeight = __checkTree__(p->leftSubtree, minKey, &(p->pr.first), ok);
                            signed char rightHeight = __checkTree__(p->rightSubtree, &(p->pr.first), maxKey, ok);

                            if (leftHeight != p->leftSubtreeHeight) {
                                cout << "HEIGHT ERROR at node " << p->pr.first << " left stored=" << int(p->leftSubtreeHeight) << " real=" << int(leftHeight) << endl;
                                ok = false;
                            }
                            if (rightHeight != p->rightSubtreeHeight) {
                                cout << "HEIGHT ERROR at node " << p->pr.first << " right stored=" << int(p->rightSubtreeHeight) << " real=" << int(rightHeight) << endl;
                                ok = false;
                            }

                            int balance = leftHeight - rightHeight;
                            if (balance < -1 || balance > 1) {
                                cout << "AVL ERROR at node " << p->pr.first << " balance=" << balance << endl;
                                ok = false;
                            }

                            return max(leftHeight, rightHeight) + 1;
                        }
                #endif

            private:
                
                struct node_t {
                    pair<const Key, T> pr;
                    node_t *leftSubtree;
                    node_t *rightSubtree;
                    int8_t leftSubtreeHeight;
                    int8_t rightSubtreeHeight;

                    node_t(const Key& key, const T& value) : pr(key, value), leftSubtree(nullptr), rightSubtree(nullptr), leftSubtreeHeight(0), rightSubtreeHeight(0) {}

                    #ifdef __OSTREAM_H__
                        friend ostream& operator << (ostream& os, const node_t& node) {
                            os << "{ " << node.pr;
                            os << " left:"; 
                            if (node.leftSubtree) cout << "->" << node.leftSubtree->pr; else cout << "_"; os << " h:" << node.leftSubtreeHeight;
                            os << " right:"; 
                            if (node.rightSubtree) cout << "->" << node.rightSubtree->pr; else cout << "_"; os << " h:" << node.rightSubtreeHeight;                        
                            return os << " }";
                        }
                    #endif
                };

                node_t *__root__ = nullptr; 
                size_t __size__ = 0;
                signed char __height__ = 0;

                mutable T __dummyValue1__ = {};
                mutable T __dummyValue2__ = {};

                void __checkAndRotateRight__(node_t **p) {
                    if ((*p)->leftSubtreeHeight - (*p)->rightSubtreeHeight <= 1)
                        return;

                    node_t *y = *p;
                    if (y == nullptr || y->leftSubtree == nullptr)
                        return;

                    node_t *x = y->leftSubtree;

                    if (x->rightSubtreeHeight > x->leftSubtreeHeight) {
                        node_t *b = x->rightSubtree;
                        x->rightSubtree = b->leftSubtree;
                        x->rightSubtreeHeight = b->leftSubtreeHeight;
                        b->leftSubtree = x;
                        b->leftSubtreeHeight = max(x->leftSubtreeHeight, x->rightSubtreeHeight) + 1;
                        y->leftSubtree = b;
                        y->leftSubtreeHeight = max(b->leftSubtreeHeight, b->rightSubtreeHeight) + 1;
                        x = y->leftSubtree;
                    }

                    y->leftSubtree = x->rightSubtree;
                    y->leftSubtreeHeight = x->rightSubtreeHeight;
                    x->rightSubtree = y;
                    x->rightSubtreeHeight = max(y->leftSubtreeHeight, y->rightSubtreeHeight) + 1;
                    *p = x;
                }

                void __checkAndRotateLeft__(node_t **p) {
                    if ((*p)->rightSubtreeHeight - (*p)->leftSubtreeHeight <= 1)
                        return;

                    node_t *x = *p;
                    if (x == nullptr || x->rightSubtree == nullptr)
                        return;

                    node_t *y = x->rightSubtree;

                    if (y->leftSubtreeHeight > y->rightSubtreeHeight) {
                        node_t *b = y->leftSubtree;
                        y->leftSubtree = b->rightSubtree;
                        y->leftSubtreeHeight = b->rightSubtreeHeight;
                        b->rightSubtree = y;
                        b->rightSubtreeHeight = max(y->leftSubtreeHeight, y->rightSubtreeHeight) + 1;
                        x->rightSubtree = b;
                        x->rightSubtreeHeight = max(b->leftSubtreeHeight, b->rightSubtreeHeight) + 1;
                        y = x->rightSubtree;
                    }

                    x->rightSubtree = y->leftSubtree;
                    x->rightSubtreeHeight = y->leftSubtreeHeight;
                    y->leftSubtree = x;
                    y->leftSubtreeHeight = max(x->leftSubtreeHeight, x->rightSubtreeHeight) + 1;
                    *p = y;
                }

                signed char __insert__(node_t **p, int8_t currentHeight, const Key& key, const T& value, node_t **pInserted) {
                    if (currentHeight > __MAP_MAX_STACK_SIZE__ - 1) {
                        __errorFlags__ |= err_bad_alloc;
                        return err_bad_alloc;
                    }

                    if ((*p) == nullptr) {
                        node_t *n = Allocator<node_t>().allocate(1);
                        if (n == nullptr) {
                            __errorFlags__ |= err_bad_alloc;
                            return err_bad_alloc;
                        }
                        new (n) node_t(key, value);
                        if (!n->pr) {
                            if (!is_trivially_copyable<pair<const Key, T>>::value)
                                n->~node_t();
                            Allocator<node_t>().deallocate(n, 1);
                            __errorFlags__ |= err_bad_alloc;
                            return err_bad_alloc;
                        }

                        *pInserted = n;
                        *p = n;
                        __size__++;
                        return 1;
                    }
                    
                    if (Compare()(key, (*p)->pr.first)) {
                        signed char h = __insert__(&((*p)->leftSubtree), currentHeight + 1, key, value, pInserted);
                        if (h < 0) 
                            return h;
                        (*p)->leftSubtreeHeight = h;

                        __checkAndRotateRight__(p);

                        return max((*p)->leftSubtreeHeight, (*p)->rightSubtreeHeight) + 1;
                    }             
        
                    if (!Compare()((*p)->pr.first, key)) {
                        __errorFlags__ |= err_not_unique;
                        return err_not_unique;
                    }
            
                    signed char h = __insert__(&((*p)->rightSubtree), currentHeight + 1, key, value, pInserted);
                    if (h < 0) 
                        return h;
                    (*p)->rightSubtreeHeight = h;

                    __checkAndRotateLeft__(p);

                    return max((*p)->leftSubtreeHeight, (*p)->rightSubtreeHeight) + 1;
                }

                signed char __erase__(node_t **p, const Key& key, bool findInorderSucessor) {
                    if ((*p) == nullptr) {
                        __errorFlags__ |= err_not_found;
                        return err_not_found; 
                    }
                            
                    if (Compare()(key, (*p)->pr.first)) {
                        signed char h = __erase__(&((*p)->leftSubtree), key, findInorderSucessor);
                        if (h < 0) 
                            return h;
                        (*p)->leftSubtreeHeight = h;

                        __checkAndRotateLeft__(p);

                        return max((*p)->leftSubtreeHeight, (*p)->rightSubtreeHeight) + 1;
                    }
        
                    if (!Compare()((*p)->pr.first, key)) {
                        if ((*p)->leftSubtree == nullptr && (*p)->rightSubtree == nullptr) {
                            if (!findInorderSucessor) {
                                if (!is_trivially_copyable<pair<const Key, T>>::value)
                                    (*p)->~node_t();
                                Allocator<node_t>().deallocate((*p), 1);
                            }
                            (*p) = nullptr;
                            return 0;
                        }

                        if ((*p)->rightSubtree == nullptr) {
                            node_t *tmp = (*p);
                            (*p) = (*p)->leftSubtree;
                            if (!is_trivially_copyable<pair<const Key, T>>::value)
                                tmp->~node_t();
                            Allocator<node_t>().deallocate(tmp, 1);
                            return max((*p)->leftSubtreeHeight, (*p)->rightSubtreeHeight) + 1;
                        }

                        if ((*p)->leftSubtree == nullptr) {
                            node_t *tmp = (*p);
                            (*p) = (*p)->rightSubtree;
                            if (!findInorderSucessor) {
                                if (!is_trivially_copyable<pair<const Key, T>>::value)
                                    tmp->~node_t();
                                Allocator<node_t>().deallocate(tmp, 1);
                            }
                            return max((*p)->leftSubtreeHeight, (*p)->rightSubtreeHeight) + 1;
                        }

                        node_t *q = (*p)->rightSubtree; 
                        while (q->leftSubtree) q = q->leftSubtree;

                        if (q == (*p)->rightSubtree) {
                            q->leftSubtree = (*p)->leftSubtree;
                            q->leftSubtreeHeight = (*p)->leftSubtreeHeight;
                            if (!is_trivially_copyable<pair<const Key, T>>::value)
                                (*p)->~node_t();
                            Allocator<node_t>().deallocate((*p), 1);
                            *p = q;
                        } else {
                            (*p)->rightSubtreeHeight = __erase__(&((*p)->rightSubtree), q->pr.first, true);

                            q->leftSubtree = (*p)->leftSubtree;
                            q->leftSubtreeHeight = (*p)->leftSubtreeHeight;
                            q->rightSubtree = (*p)->rightSubtree;
                            q->rightSubtreeHeight = (*p)->rightSubtreeHeight;

                            if (!is_trivially_copyable<pair<const Key, T>>::value)
                                (*p)->~node_t();
                            Allocator<node_t>().deallocate((*p), 1);
                            *p = q;
                        }

                        __checkAndRotateRight__(p);
                        return max((*p)->leftSubtreeHeight, (*p)->rightSubtreeHeight) + 1;
                    }
                            
                    signed char h = __erase__(&((*p)->rightSubtree), key, findInorderSucessor);
                    if (h < 0) 
                        return h;
                    (*p)->rightSubtreeHeight = h;

                    __checkAndRotateRight__(p);

                    return max((*p)->leftSubtreeHeight, (*p)->rightSubtreeHeight) + 1;
                }
        
                void __clear__(node_t **p) {
                    if ((*p) == nullptr) return;
                    __clear__(&(*p)->rightSubtree);
                    __clear__(&(*p)->leftSubtree);

                    if (!is_trivially_copyable<pair<const Key, T>>::value)
                        (*p)->~node_t();
                    Allocator<node_t>().deallocate((*p), 1);

                    (*p) = nullptr;
                    __size__--;
                }

            public:

                /*
                    Compares two maps.
                    Example: if (m1 == m2) Serial.println ("Maps are equal");
                */
                bool operator==(const map& other) const {
                    if (size() != other.size())
                        return false;

                    auto p = begin();
                    auto q = other.begin();
                    while (p != end()) {
                        if (!(*p == *q))
                            return false;
                        ++p;
                        ++q;
                    }
                    return true;
                }

                bool operator!=(const map& other) const {
                    return !(*this == other);
                }

        };

    } // namespace lstd

#endif
