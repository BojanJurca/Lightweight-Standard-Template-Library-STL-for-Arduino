/*
 * Lightweight STL
 *
 * Bojan Jurca with Copilot and Gemini, 2026
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Exception-free implementation of lstd::algorithm
 */

#pragma once
#ifndef __ALGORITHM_H__
    #define __ALGORITHM_H__

    #include <Arduino.h>
    #include <new>

    #include "traits.h"
    #include "compare.h"

    namespace lstd {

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

        // Compile-time warning for non-trivial types
        template <typename T>
        inline typename enable_if<is_trivially_copyable<T>::value, void>::type
        __warn_if_non_trivial__() noexcept {}

        template <typename T>
        [[deprecated("Non-trivial type used in lstd algorithm: caller is responsible for ensuring all elements and arguments are validly constructed.")]]
        inline typename enable_if<!is_trivially_copyable<T>::value, void>::type
        __warn_if_non_trivial__() noexcept {}


        /*
         *   (random access) sort elements in [first, last) iterators, using random iterator
         */

        template <typename randomIterator, class Compare>
        void __insertionSort__(randomIterator first, randomIterator last, Compare comp) {
            size_t n = last - first;
            if (n <= 1) return;

            using ValueType = typename remove_reference<decltype(*first)>::type;
            for (size_t i = 1; i < n; i++) {
                ValueType key(lstd::move(first[i]));
                first[i].~ValueType();

                size_t j = i;

                while (j > 0 && comp(key, first[j - 1])) {
                    new (&first[j]) ValueType(lstd::move(first[j - 1]));
                    first[j - 1].~ValueType();
                    j--;
                }

                new (&first[j]) ValueType(lstd::move(key));
            }
        }

        template <typename randomIterator, class Compare = compare<typename randomIterator::value_type>>
        void __heapSort__(randomIterator first, randomIterator last, Compare comp) {
            int n = last - first;
            if (n <= 1) return;

            using ValueType = typename remove_reference<decltype(*first)>::type;

            // lambda function that swaps elements using only move constructor
            auto swapElements = [](ValueType& a, ValueType& b) {
                if (&a == &b) return;
                ValueType tmp(lstd::move(a));
                a.~ValueType();
                new (&a) ValueType(lstd::move(b));
                b.~ValueType();
                new (&b) ValueType(lstd::move(tmp));
            };

            // build the heap
            for (int i = n / 2 - 1; i >= 0; i--) {
                int j = i;
                do {
                    int largest = j;
                    int left = 2 * j + 1;
                    int right = 2 * j + 2;

                    if (left < n && comp(first[largest], first[left])) largest = left;
                    if (right < n && comp(first[largest], first[right])) largest = right;

                    if (largest != j) {
                        swapElements(first[j], first[largest]);
                        j = largest;
                    } else {
                        break;
                    }
                } while (true);
            }

            // move the largest element from the heap to the end
            for (--n; n > 0; n--) {
                swapElements(first[0], first[n]);

                int j = 0;
                do {
                    int largest = j;
                    int left = 2 * j + 1;
                    int right = 2 * j + 2;

                    if (left < n && comp(first[largest], first[left])) largest = left;
                    if (right < n && comp(first[largest], first[right])) largest = right;

                    if (largest != j) {
                        swapElements(first[j], first[largest]);
                        j = largest;
                    } else {
                        break;
                    }
                } while (true);
            }
        }

        template <typename randomIterator, class Compare = compare<typename randomIterator::value_type>>
        void __randomAccessSort__(randomIterator first, randomIterator last, Compare comp) {
            typedef typename lstd::iterator_traits<randomIterator>::value_type T;
            static_assert(__has_move_ctor__<T>::value, "Type T must be trivially copyable or have a move constructor for random access sort to work reliably.");

            int n = last - first;

            if (n <= 1) return;
            if (n <= 32)
                __insertionSort__(first, last, comp);
            else
                __heapSort__(first, last, comp);
        }


        /*
         *   (merge)sort list elements in [first, last) iterators, using forward iterator
         */

        #ifdef __LIST_H__
            template <typename forwardIterator, class Compare = compare<typename forwardIterator::value_type>>
            void __mergeSort__(forwardIterator first, forwardIterator last, Compare comp) {
                typedef typename forwardIterator::value_type listElementType;
                static_assert(__has_move_ctor__<listElementType>::value, "Type T must be trivially copyable or have a move constructor for list sort to work reliably.");

                // check if number of elements is <= 1 so sorting isn't necessary
                if (first.__ptr__ == last.__ptr__ || first.__ptr__->next == last.__ptr__)
                    return;

                list<listElementType> workingList[4];
                list<listElementType> *pPrimaryOutputList = &workingList[0];
                list<listElementType> *pStandbyOutputList = &workingList[1];
                list<listElementType> *pFirstInputList = &workingList[2];
                list<listElementType> *pSecondInputList = &workingList[3];

                // do the first merging from first iterator to workingList [1] and workingList [0] and locate min element meanwhile
                auto pMin = first.__ptr__;
                while (first.__ptr__->next != last.__ptr__) {
                    // 1. switch output lists if needed
                    if (pStandbyOutputList->__front__ && comp(first.__ptr__->next->value, pStandbyOutputList->back())) {
                        list<listElementType> *pTmpOutputList = pStandbyOutputList;
                        pStandbyOutputList = pPrimaryOutputList;
                        pPrimaryOutputList = pTmpOutputList;
                    }
                    // 2. is this min element so far?
                    if (comp(first.__ptr__->next->value, pMin->value))
                        pMin = first.__ptr__->next;
                    // 3. add first.__ptr__->next to the back of pStandbyOutputList and remove it from first list
                    if (pStandbyOutputList->__front__ == NULL)
                        pStandbyOutputList->__front__ = first.__ptr__->next;
                    if (pStandbyOutputList->__back__ == NULL)
                        pStandbyOutputList->__back__ = first.__ptr__->next;
                    else {
                        pStandbyOutputList->__back__->next = first.__ptr__->next;
                        pStandbyOutputList->__back__ = pStandbyOutputList->__back__->next;
                    }
                    first.__ptr__->next = first.__ptr__->next->next;
                    pStandbyOutputList->__back__->next = NULL;
                }

                // switch first iterator element with min element using only move constructor
                if (comp(pMin->value, first.__ptr__->value)) {
                    listElementType tmp(lstd::move(first.__ptr__->value));
                    first.__ptr__->value.~listElementType();
                    new (&(first.__ptr__->value)) listElementType(lstd::move(pMin->value));
                    pMin->value.~listElementType();
                    new (&(pMin->value)) listElementType(lstd::move(tmp));
                }

                // merge output lists until only one remains
                while (pStandbyOutputList->__front__) {
                    list<listElementType> *pTmpList = pPrimaryOutputList;
                    pPrimaryOutputList = pFirstInputList;
                    pFirstInputList = pStandbyOutputList;
                    pStandbyOutputList = pSecondInputList;
                    pSecondInputList = pTmpList;

                    list<listElementType> *pInputList = NULL;
                    listElementType *lastElementMerged = NULL;

                    while (pFirstInputList->__front__ || pSecondInputList->__front__) {
                        if (pFirstInputList->__front__) {
                            pInputList = pFirstInputList;
                            if (pSecondInputList->__front__) {
                                if (lastElementMerged) {
                                    if (comp(pSecondInputList->__front__->value, pFirstInputList->__front__->value) && !comp(pSecondInputList->__front__->value, *lastElementMerged)) {
                                        pInputList = pSecondInputList;
                                    }
                                } else {
                                    if (comp(pSecondInputList->__front__->value, pFirstInputList->__front__->value)) {
                                        pInputList = pSecondInputList;
                                    }
                                }
                            }
                        } else {
                            pInputList = pSecondInputList;
                        }

                        if (lastElementMerged && comp(pInputList->__front__->value, *lastElementMerged)) {
                            pTmpList = pPrimaryOutputList;
                            pPrimaryOutputList = pStandbyOutputList;
                            pStandbyOutputList = pTmpList;
                        } 

                        auto pTmp = pInputList->__front__->next;
                        pInputList->__front__->next = NULL;
                        if (pPrimaryOutputList->__front__ == NULL)
                            pPrimaryOutputList->__front__ = pInputList->__front__;
                        if (pPrimaryOutputList->__back__ != NULL)
                            pPrimaryOutputList->__back__->next = pInputList->__front__;
                        pPrimaryOutputList->__back__ = pInputList->__front__;

                        pInputList->__front__ = pTmp;
                        if (pInputList->__front__ == NULL)
                            pInputList->__back__ = NULL;

                        lastElementMerged = &(pPrimaryOutputList->__back__->value);
                    }
                }

                // move all elements from primaryOutputList back to front iterator
                pPrimaryOutputList->__back__ = last.__ptr__;
                first.__ptr__->next = pPrimaryOutputList->__front__;
                pPrimaryOutputList->__front__ = NULL;
            }
        #endif


        // Sort dispatchers
        #ifdef __LIST_H__
            template<typename Iterator, typename Compare>
            void __sortDispatch__(Iterator first, Iterator last, Compare comp, forward_iterator_tag) {
                __mergeSort__(first, last, comp);
            }
        #endif

        template<typename Iterator, typename Compare>
        void __sortDispatch__(Iterator first, Iterator last, Compare comp, random_access_iterator_tag) {
            __randomAccessSort__(first, last, comp);
        }

        // Public sort entry
        template<typename Iterator, typename Compare = compare<typename iterator_traits<Iterator>::value_type>>
        void sort(Iterator first, Iterator last, Compare comp = Compare()) {
            typedef typename iterator_traits<Iterator>::value_type T;
            __warn_if_non_trivial__<T>();

            __sortDispatch__(first, last, comp, typename iterator_traits<Iterator>::iterator_category());
        }


        /*
         *   find element in [first, last) iterators, using forward iterator
         */

        template <typename forwardIterator, typename T>
        forwardIterator find(forwardIterator first, forwardIterator last, const T& value) {
            typedef typename iterator_traits<forwardIterator>::value_type ElemType;
            __warn_if_non_trivial__<ElemType>();
            __warn_if_non_trivial__<T>();

            while (first != last) {
                if (*first == value)
                    return first;
                ++first;
            }
            return last; // not found
        }


        /*
         *   find_if element in [first, last) iterators, using forward iterator
         */

        template <typename ForwardIterator, typename Predicate>
        ForwardIterator find_if(ForwardIterator first, ForwardIterator last, Predicate pred) {
            typedef typename iterator_traits<ForwardIterator>::value_type ElemType;
            __warn_if_non_trivial__<ElemType>();

            while (first != last) {
                if (pred(*first))
                    return first;
                ++first;
            }
            return last;
        }


        /*
         *   find min element in [first, last) iterators, using forward iterator
         */

        template <typename forwardIterator, class Compare>
        forwardIterator min_element(forwardIterator first, forwardIterator last, Compare comp) {
            typedef typename iterator_traits<forwardIterator>::value_type ElemType;
            __warn_if_non_trivial__<ElemType>();

            if (first == last) return last;
            forwardIterator smallest = first;
            ++first;
            for (; first != last; ++first) {
                if (comp(*first, *smallest)) {
                    smallest = first;
                }
            }
            return smallest;
        }

        template <typename forwardIterator>
        inline forwardIterator min_element(forwardIterator first, forwardIterator last) {
            typedef typename lstd::iterator_traits<forwardIterator>::value_type T;
            return lstd::min_element(first, last, lstd::compare<T>());
        }


        /*
         *   find max element in [first, last) iterators, using forward iterator
         */

        template <typename forwardIterator, class Compare>
        forwardIterator max_element(forwardIterator first, forwardIterator last, Compare comp) {
            typedef typename iterator_traits<forwardIterator>::value_type ElemType;
            __warn_if_non_trivial__<ElemType>();

            if (first == last) return last;
            forwardIterator largest = first;
            ++first;
            for (; first != last; ++first) {
                if (comp(*largest, *first)) {
                    largest = first;
                }
            }
            return largest;
        }

        template <typename forwardIterator>
        inline forwardIterator max_element(forwardIterator first, forwardIterator last) {
            typedef typename lstd::iterator_traits<forwardIterator>::value_type T;
            return lstd::max_element(first, last, lstd::compare<T>());
        }

    } // namespace lstd

#endif
