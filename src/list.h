/*
 * Lightweight STL
 *
 * Bojan Jurca with Copilot and Gemini, 2026
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Exception-free implementation of lstd::list
 */

#pragma once
#ifndef __LIST_H__
	#define __LIST_H__

	#include <Arduino.h>

	#ifdef __ALGORITHM_H__
		#pragma message("Please include list.h prior to including algorithm.h")
	#endif

	#include <new>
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
		#define err_ok           ((signed char) 0b00000000) //    0 - no error 
		#define err_bad_alloc    ((signed char) 0b10000001) // -127 - out of memory
		#define err_out_of_range ((signed char) 0b10000010) // -126 - invalid index      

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

		template <typename forwardIterator, class Compare>
		void __mergeSort__(forwardIterator first, forwardIterator last, Compare comp);

		template<class T, template<typename> class Allocator = allocator>
		class list {

			// make __mergeSort__ function (algorithm.h) a friend so it can access internal list data structure
			template <typename forwardIterator, class Compare>
			friend void __mergeSort__(forwardIterator, forwardIterator, Compare);   

			private: 

				struct node_t {
					T value;
					node_t *next;
				};

				node_t *__front__ = nullptr;         // points to the first list node, initially the list has no elements
				node_t *__back__ = nullptr;          // points to the last list node, initially the list has no elements

				size_t __size__ = 0;

				mutable signed char __errorFlags__ = err_ok;

				mutable T __dummy__ {};

			public:

				signed char errorFlags() const;
				void clearErrorFlags();
				// bool operator that tells if construction succeeded
				explicit operator bool() const noexcept;

				size_t size() const;
				bool empty() const;
				void clear();

				/* 	
						Creates an empty list.
						Example: list<int> l;
				*/
				list();

				/*
					Copy constructor.
					Example: list<int> l2 = l1;
				*/
				list(const list& other);

				/*
					Move constructor.
					Sets the error flag in case of an error.
					Example: list<int> l2(move(l1));
							or: list<int> l4 = move(l3);
				*/
				list(list&& other);

				/*
					Creates a list from an initializer list.
					Sets the error flag in case of an error.
					Example: list<int> l1 = {1, 2, 3};
							or: list<int> l2({1, 2, 3});
				*/
				list(std::initializer_list<T> ilist);

				/*
					Destructor.
				*/
				~list();

				/*
					Copy assignment.
					Sets the error flag in case of an error.
					Example: l1 = l2;
				*/
				list& operator=(const list& other);

				/*
					Move assignment.
					Sets the error flag in case of an error.
					Example: l2 = move(l1);
				*/
				list& operator=(list&& other);

				/*
					Assigns list from an initializer list.
					Sets the error flag in case of an error.
					Example: l = {1, 2, 3};
				*/
				list& operator=(std::initializer_list<T> ilist);

				/*
					Returns the reference to the first element.
					Sets the error flag in case of an error.
					Example: int i = l.front();
				*/
				T& front();
				const T& front() const;

				/*
					Returns the reference to the last element.
					Sets the error flag in case of an error.
					Example: int i = l.back();
				*/
				T& back();
				const T& back() const;			

				/*
					Inserts a new element at the beginning of the list.
					Returns error code and sets the error flag in case of an error.
					Example: l.push_front(8);
				*/
				signed char push_front(const T& value);
					private:
						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<IsTrivial, signed char>::type
						__push_front_dispatch__(const T& value);

						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<!IsTrivial, signed char>::type
						__push_front_dispatch__(const T& value);
					public:

				/*
					Inserts a new element at the end of the list.
					Returns error code and sets the error flag in case of an error.
					Example: l.push_back(8);
				*/
				signed char push_back(const T& value);
					private:
						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<IsTrivial, signed char>::type
						__push_back_dispatch__(const T& value);

						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<!IsTrivial, signed char>::type
						__push_back_dispatch__(const T& value);
					public:

				/*
					Erases the first/last element from the list.
					Returns error code and sets the error flag in case of an error.
					Example: l.pop_front();
					Please note that since the list is singly-linked, pop_back requires O(N) time complexity.
				*/
				signed char pop_front();
				[[deprecated("Please note that list::pop_back() cannot be implemented efficiently for a singly linked list.")]]
				signed char pop_back();

				/*
					Compares two lists.
					Example: if (l1 == l2) Serial.println ("lists are equal");
				*/
				bool operator==(const list& other) const;
				bool operator!=(const list& other) const;

				/*
					Iterator
					Example: for (auto& e : l1) Serial.println(e);
				*/
				class iterator {

					// make __mergeSort__ function (algorithm.h) a friend so it can access internal structure
					template <typename forwardIterator, class Compare>
					friend void __mergeSort__(forwardIterator, forwardIterator, Compare);
					friend class list;

					public:

						// Helpers for algorithm.h
						typedef forward_iterator_tag iterator_category;
						typedef T value_type;

						iterator(node_t* ptr = nullptr, node_t* prev = nullptr) : __ptr__(ptr), __prev__(prev) {}

						// * operator
						T& operator*() const { return __ptr__->value; }
						// -> operator
						T* operator->() const { return &__ptr__->value; }

						// ++ (prefix) increment
						iterator& operator++() { __prev__ = __ptr__; __ptr__ = __ptr__->next; return *this; }

						// Comparison
						friend bool operator==(const iterator& a, const iterator& b) { return a.__ptr__ == b.__ptr__; }
						friend bool operator!=(const iterator& a, const iterator& b) { return !(a == b); }

					private:
						node_t* __ptr__ = nullptr;
						node_t* __prev__ = nullptr;
				};

				iterator begin() { return iterator(__front__, nullptr); }			// the first element
				iterator end() { return iterator(nullptr, __back__); }				// past the last element

				const iterator begin() const { return iterator(__front__, nullptr); }	// the first element
				const iterator end() const { return iterator(nullptr, __back__); }		// past the last element

				/*
					Inserts the element at iterator to the list.
					Sets the error flag in case of an error.
					Example: l.insert(l.begin(), 6);
				*/
				iterator insert(iterator pos, const T& value);
					private:
						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<IsTrivial, iterator>::type
						__insert_dispatch__(iterator pos, const T& value);

						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<!IsTrivial, iterator>::type
						__insert_dispatch__(iterator pos, const T& value);
					public:

				/*
					Erases the element pointed to by iterator from the list.
					Example: l.erase(it);
				*/
				iterator erase(iterator pos);

				// Outputs the whole list for debugging purposes
				#ifdef __OSTREAM_H__
					friend ostream& operator << (ostream& os, const list& l) {
						os << "{ error:";
						if (!l.errorFlags())
								os << " err_ok";
						if (l.errorFlags() & err_bad_alloc)
								os << " err_bad_alloc";
						if (l.errorFlags() & err_out_of_range)
								os << " err_out_of_range";
						os << ", size:" << l.size() << ", elements:[";
						auto it = l.begin();
						while (it != l.end()) {
								os << *it;
								++it;
								if (it != l.end())
										os << ",";
						}
						os << "], list: ";
						os << "(front)🡒";
						for (const auto& e : l)
								os << e << "🡒";
						os << "(null)";
						os << " }";
						return os;
					}
				#endif

		};

		// ----- implementation -----

		template<class T, template<typename> class Allocator>
		signed char list<T, Allocator>::errorFlags() const { 
			return __errorFlags__ & 0b01111111; 
		}

		template<class T, template<typename> class Allocator>
		void list<T, Allocator>::clearErrorFlags() { 
			__errorFlags__ = err_ok; 
		}

		// bool operator that tells if construction succeeded
		template<class T, template<typename> class Allocator>
		list<T, Allocator>::operator bool() const noexcept { 
			return (errorFlags() & err_bad_alloc) == err_ok; 
		}

		template<class T, template<typename> class Allocator>
		size_t list<T, Allocator>::size() const { 
			return __size__; 
		}

		template<class T, template<typename> class Allocator>
		bool list<T, Allocator>::empty() const {
			return __size__ == 0;
		}

		template<class T, template<typename> class Allocator>
		void list<T, Allocator>::clear() {
			node_t *p = __front__;
			while (p) {
				node_t *q = p->next;
				if (!is_trivially_copyable<T>::value)
					p->~node_t();
				Allocator<node_t>().deallocate(p, 1);
				p = q;
			}
			__front__ = nullptr;
			__back__ = nullptr;
			__size__ = 0;
			clearErrorFlags();
		}

		// --- CONSTRUCTORS ---

		// Creates an empty list.
		template<class T, template<typename> class Allocator>
		list<T, Allocator>::list() {}

		// Copy constructor.
		template<class T, template<typename> class Allocator>
		list<T, Allocator>::list(const list& other) {
			for (const auto& value : other) {
				if (this->push_back(value) != err_ok) {
					clear();
					__errorFlags__ = err_bad_alloc;
					return;
				}
			}
			__errorFlags__ |= (other.errorFlags() & err_bad_alloc) ? err_bad_alloc : err_ok;
		}

		// Move constructor.
		template<class T, template<typename> class Allocator>
		list<T, Allocator>::list(list&& other) {
			__front__ = other.__front__;
			__back__ = other.__back__;
			__size__ = other.__size__;
			__errorFlags__ = (other.errorFlags() & err_bad_alloc) ? err_bad_alloc : err_ok;

			other.__front__ = nullptr;
			other.__back__ = nullptr;
			other.__size__ = 0;
			other.__errorFlags__ = err_ok;
		}

		// Creates a list from an initializer list.
		template<class T, template<typename> class Allocator>
		list<T, Allocator>::list(std::initializer_list<T> ilist) {
			for (const T& value : ilist) {
				if (this->push_back(value) != err_ok) {
					clear();
					__errorFlags__ = err_bad_alloc;
					return;
				}
			}
		}

		// Destructor
		template<class T, template<typename> class Allocator>
		list<T, Allocator>::~list() {
			clear();
		}

		// --- ASSIGNMENT OPERATORS ---

		// Copy assignment.
		template<class T, template<typename> class Allocator>
		list<T, Allocator>& list<T, Allocator>::operator=(const list& other) {
			if (this == &other)
				return *this;

			list tmp(other);
			if (tmp.errorFlags() != err_ok) {
				__errorFlags__ |= err_bad_alloc;
				return *this;
			}

			*this = move(tmp);
			__errorFlags__ |= (other.errorFlags() & err_bad_alloc) ? err_bad_alloc : err_ok;

			return *this;
		}

		// Move assignment.
		template<class T, template<typename> class Allocator>
		list<T, Allocator>& list<T, Allocator>::operator=(list&& other) {
			if (this == &other)
				return *this;

			clear();

			__front__ = other.__front__;
			__back__ = other.__back__;
			__size__ = other.__size__;
			__errorFlags__ = (other.errorFlags() & err_bad_alloc) ? err_bad_alloc : err_ok;

			other.__front__ = nullptr;
			other.__back__ = nullptr;
			other.__size__ = 0;
			other.__errorFlags__ = err_ok;

			return *this;
		}

		// Assigns list from initializer list.
		template<class T, template<typename> class Allocator>
		list<T, Allocator>& list<T, Allocator>::operator=(std::initializer_list<T> ilist) {
			list tmp(ilist);
			if (tmp.errorFlags() != err_ok) {
				__errorFlags__ |= err_bad_alloc;
				return *this;
			}

			*this = move(tmp);
			return *this;
		}

		// --- ELEMENT ACCESS ---

		template<class T, template<typename> class Allocator>
		T& list<T, Allocator>::front() {
			if (__front__ == nullptr) {
				__errorFlags__ |= err_out_of_range;
				return __dummy__;
			}
			return __front__->value;
		}

		template<class T, template<typename> class Allocator>
		const T& list<T, Allocator>::front() const {
			if (__front__ == nullptr) {
				__errorFlags__ |= err_out_of_range;
				return __dummy__;
			}
			return __front__->value;
		}

		template<class T, template<typename> class Allocator>
		T& list<T, Allocator>::back() {
			if (__back__ == nullptr) {
				__errorFlags__ |= err_out_of_range;
				return __dummy__;
			}
			return __back__->value;
		}

		template<class T, template<typename> class Allocator>
		const T& list<T, Allocator>::back() const {
			if (__back__ == nullptr) {
				__errorFlags__ |= err_out_of_range;
				return __dummy__;
			}
			return __back__->value;
		}

		// --- PUSH FRONT & PUSH BACK ---

		template<class T, template<typename> class Allocator>
		signed char list<T, Allocator>::push_front(const T& value) {
			return this->__push_front_dispatch__(value);
		}

		// Trivially copyable data types
		template<class T, template<typename> class Allocator>
		template<bool IsTrivial>
		typename enable_if<IsTrivial, signed char>::type
		list<T, Allocator>::__push_front_dispatch__(const T& value) {
			node_t* newNode = Allocator<node_t>().allocate(1);
			if (newNode == nullptr) {
				__errorFlags__ |= err_bad_alloc;
				return err_bad_alloc;
			}

			newNode->value = value;
			newNode->next = __front__;
			__front__ = newNode;
			if (__back__ == nullptr)
				__back__ = newNode;

			__size__++;
			return err_ok;
		}

		// Non-trivially copyable data types
		template<class T, template<typename> class Allocator>
		template<bool IsTrivial>
		typename enable_if<!IsTrivial, signed char>::type
		list<T, Allocator>::__push_front_dispatch__(const T& value) {
			node_t* newNode = Allocator<node_t>().allocate(1);
			if (newNode == nullptr) {
				__errorFlags__ |= err_bad_alloc;
				return err_bad_alloc;
			}

			new (newNode) node_t{value, __front__};
			if (!value || !newNode->value) {
				newNode->~node_t();
				Allocator<node_t>().deallocate(newNode, 1);
				__errorFlags__ |= err_bad_alloc;
				return err_bad_alloc;
			}

			__front__ = newNode;
			if (__back__ == nullptr)
				__back__ = newNode;

			__size__++;
			return err_ok;
		}

		template<class T, template<typename> class Allocator>
		signed char list<T, Allocator>::push_back(const T& value) {
			return this->__push_back_dispatch__(value);
		}

		// Trivially copyable data types
		template<class T, template<typename> class Allocator>
		template<bool IsTrivial>
		typename enable_if<IsTrivial, signed char>::type
		list<T, Allocator>::__push_back_dispatch__(const T& value) {
			node_t* newNode = Allocator<node_t>().allocate(1);
			if (newNode == nullptr) {
				__errorFlags__ |= err_bad_alloc;
				return err_bad_alloc;
			}

			newNode->value = value;
			newNode->next = nullptr;

			if (__back__)
				__back__->next = newNode;
			else
				__front__ = newNode;
			__back__ = newNode;

			__size__++;
			return err_ok;
		}

		// Non-trivially copyable data types
		template<class T, template<typename> class Allocator>
		template<bool IsTrivial>
		typename enable_if<!IsTrivial, signed char>::type
		list<T, Allocator>::__push_back_dispatch__(const T& value) {
			node_t* newNode = Allocator<node_t>().allocate(1);
			if (newNode == nullptr) {
				__errorFlags__ |= err_bad_alloc;
				return err_bad_alloc;
			}

			new (newNode) node_t{value, nullptr};
			if (!value || !newNode->value) {
				newNode->~node_t();
				Allocator<node_t>().deallocate(newNode, 1);
				__errorFlags__ |= err_bad_alloc;
				return err_bad_alloc;
			}

			if (__back__)
				__back__->next = newNode;
			else
				__front__ = newNode;
			__back__ = newNode;

			__size__++;
			return err_ok;
		}

		// --- POP FRONT & POP BACK ---

		template<class T, template<typename> class Allocator>
		signed char list<T, Allocator>::pop_front() {
			if (__front__ == nullptr) {
				__errorFlags__ |= err_out_of_range;
				return err_out_of_range;
			}

			node_t* tmp = __front__;
			__front__ = __front__->next;
			if (__front__ == nullptr)
				__back__ = nullptr;

			if (!is_trivially_copyable<T>::value)
				tmp->~node_t();
			Allocator<node_t>().deallocate(tmp, 1);
			__size__--;
			return err_ok;
		}

		template<class T, template<typename> class Allocator>
		signed char list<T, Allocator>::pop_back() {
			if (__front__ == nullptr) {
				__errorFlags__ |= err_out_of_range;
				return err_out_of_range;
			}

			if (__front__ == __back__) { // only one element
				if (!is_trivially_copyable<T>::value)
					__back__->~node_t();
				Allocator<node_t>().deallocate(__back__, 1);
				__front__ = nullptr;
				__back__ = nullptr;
				__size__--;
				return err_ok;
			}

			node_t* p = __front__;
			while (p->next != __back__)
				p = p->next;

			if (!is_trivially_copyable<T>::value)
				__back__->~node_t();
			Allocator<node_t>().deallocate(__back__, 1);
			__back__ = p;
			__back__->next = nullptr;
			__size__--;
			return err_ok;
		}

		// --- INSERT & ERASE ---

		template<class T, template<typename> class Allocator>
		typename list<T, Allocator>::iterator list<T, Allocator>::insert(iterator pos, const T& value) {
			return this->__insert_dispatch__(pos, value);
		}

		// Trivially copyable data types
		template<class T, template<typename> class Allocator>
		template<bool IsTrivial>
		typename enable_if<IsTrivial, typename list<T, Allocator>::iterator>::type
		list<T, Allocator>::__insert_dispatch__(iterator pos, const T& value) {
			node_t* p = Allocator<node_t>().allocate(1);
			if (p == nullptr) {
				__errorFlags__ |= err_bad_alloc;
				return end();
			}

			p->value = value;
			p->next = pos.__ptr__;

			if (pos.__prev__) {
				pos.__prev__->next = p;
			} else {
				__front__ = p;
			}

			if (!pos.__ptr__)
				__back__ = p;

			++__size__;
			return iterator(p, pos.__prev__);
		}

		// Non-trivially copyable data types
		template<class T, template<typename> class Allocator>
		template<bool IsTrivial>
		typename enable_if<!IsTrivial, typename list<T, Allocator>::iterator>::type
		list<T, Allocator>::__insert_dispatch__(iterator pos, const T& value) {
			node_t* p = Allocator<node_t>().allocate(1);
			if (p == nullptr) {
				__errorFlags__ |= err_bad_alloc;
				return end();
			}

			new (p) node_t{value, pos.__ptr__};
			if (!value || !p->value) {
				p->~node_t();
				Allocator<node_t>().deallocate(p, 1);
				__errorFlags__ |= err_bad_alloc;
				return end();
			}

			if (pos.__prev__) {
				pos.__prev__->next = p;
			} else {
				__front__ = p;
			}

			if (!pos.__ptr__)
				__back__ = p;

			++__size__;
			return iterator(p, pos.__prev__);
		}

		template<class T, template<typename> class Allocator>
		typename list<T, Allocator>::iterator list<T, Allocator>::erase(iterator pos) {
			node_t* target = pos.__ptr__;
			if (!target)
				return end();

			node_t* next = target->next;
			if (pos.__prev__) {
				pos.__prev__->next = next;
			} else {
				__front__ = next;
			}

			if (target == __back__) {
				__back__ = pos.__prev__;
			}

			if (!is_trivially_copyable<T>::value)
				target->~node_t();
			Allocator<node_t>().deallocate(target, 1);
			--__size__;
			return iterator(next, pos.__prev__);
		}

		// --- COMPARISON ---

		template<class T, template<typename> class Allocator>
		bool list<T, Allocator>::operator==(const list& other) const {
			if (__size__ != other.__size__)
				return false;

			node_t* p = __front__;
			node_t* q = other.__front__;
			while (p != nullptr) {
				if (!(p->value == q->value))
					return false;
				p = p->next;
				q = q->next;
			}

			return true;
		}

		template<class T, template<typename> class Allocator>
		bool list<T, Allocator>::operator!=(const list& other) const {
			return !(*this == other);
		}

	} // namespace lstd

#endif
