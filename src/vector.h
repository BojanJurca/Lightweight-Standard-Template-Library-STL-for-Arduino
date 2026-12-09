/*
 * Lightweight STL
 *
 * Bojan Jurca with Copilot and Gemini, 2026
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Exception-free implementation of lstd::vector
 */

#pragma once
#ifndef __VECTOR_H__
	#define __VECTOR_H__

	#include <Arduino.h>

	#ifdef __ALGORITHM_H__
		#pragma message("Include vector.h prior to including algorithm.h")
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
				// move implementation
				template<typename T>
				inline typename remove_reference<T>::type&& move(T&& obj) noexcept {
					return static_cast<typename remove_reference<T>::type&&>(obj);
				}
			#endif
		#else
			// Use standard library
			using std::move;
		#endif

		template<class T, template<typename> class Allocator = allocator>
		class vector {
			
			private: 

				T* __data__ = nullptr;
				size_t __size__ = 0;
				size_t __capacity__ = 0;

				mutable signed char __errorFlags__ = err_ok;

				mutable T __dummy__ {};

				/* 	
						Considering small controler's memory a modest growth of capacity is appropriate
				*/
				size_t __growCapacity__(size_t current) {
							return current + 8;
				}

			public:

				signed char errorFlags() const;
				void clearErrorFlags();
				// bool operator that tells if construction succeeded
				explicit operator bool() const noexcept;
				
				T* data();
				size_t size() const;
				size_t capacity() const;

				signed char reserve(size_t newCapacity);
					private:
						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<IsTrivial, signed char>::type
						__reserve_dispatch__(size_t newCapacity);

						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<!IsTrivial, signed char>::type
						__reserve_dispatch__(size_t newCapacity);
					public:

				signed char shrink_to_fit();
					private:
						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<IsTrivial, signed char>::type
						__shrink_to_fit_dispatch__();

						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<!IsTrivial, signed char>::type
						__shrink_to_fit_dispatch__();
					public:

				bool empty() const;
				void clear();

				/* 	
						Creates an empty vector
						Example: vector<int> v;
				*/
				vector();

				/*
					Creates a vector containing count default-constructed elements
					Sets the error flag in case of an error
					Example: vector<int> v(8);
				*/
				explicit vector(size_t count);
					private:
						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<IsTrivial, void>::type
						__construct_count_dispatch__(size_t count);

						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<!IsTrivial, void>::type
						__construct_count_dispatch__(size_t count);
					public:

				/*
					Creates a vector containing count copies of value
					Sets the error flag in case of an error
					Example: vector<int> v(6, 2);
				*/
				vector(size_t count, const T& value);
					private:
						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<IsTrivial, void>::type
						__construct_fill_dispatch__(size_t count, const T& value);

						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<!IsTrivial, void>::type
						__construct_fill_dispatch__(size_t count, const T& value);
					public:

				/*
					Copy constructor
					Example: vector<int> v2 = v1;
				*/
				vector(const vector& other);
					private:
						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<IsTrivial, void>::type
						__copy_construct_dispatch__(const vector& other);

						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<!IsTrivial, void>::type
						__copy_construct_dispatch__(const vector& other);
					public:

				/*
					Move constructor
					Sets the error flag in case of an error
					Example: vector<int> v2(move(v1));
							or: vector<int> v4 = move(v3);
				*/
				vector(vector&& other);

				/*
					Creates vector from initializer list
					Sets the error flag in case of an error
					Example: vector<int> v1 = {1, 2, 3};
							or: vector<int> v2 ({1, 2, 3});
				*/
				vector(std::initializer_list<T> ilist);
					private:
						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<IsTrivial, void>::type
						__construct_ilist_dispatch__(std::initializer_list<T> ilist);

						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<!IsTrivial, void>::type
						__construct_ilist_dispatch__(std::initializer_list<T> ilist);
					public:

				/*
					Destructor
				*/
				~vector();

				/*
					Copy assignment
					Sets the error flag in case of an error
					Example: v1 = v2;
				*/
				vector& operator=(const vector& other);

				/*
					Move assignment
					Sets the error flag in case of an error
					Example: v2 = move(v1);
				*/
				vector& operator=(vector&& other);

				/*
					Assigns vector from initializer list
					Sets the error flag in case of an error
					Example: v = {1, 2, 3};
				*/
				vector& operator=(std::initializer_list<T> ilist);
	
				/*
					Returns an element at the index with boundaries checking
					Sets the error flag in case of an error
					Example: int i = v.at(2);
				*/
				T& at(size_t index);
				const T& at(size_t index) const;
				
				/*
					Returns an element at the index without boundaries checking
					Example: int i = v[2];
				*/
				T& operator [] (size_t index);
				const T& operator [] (size_t index) const;

				/*
					Returns the reference to the first element
					Sets the error flag in case of an error
					Example: int i = v.front();
				*/
				T& front();
				const T& front() const;

				/*
					Returns the reference to the last element
					Sets the error flag in case of an error
					Example: int i = v.back();
				*/
				T& back();
				const T& back() const;			

				/*
					Inserts a new element at the end of the vector
					Returns error code and sets the error flag in case of an error
					Example: v.push_back(8);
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
					Erases the last element from the vector
					Returns error code and sets the error flag in case of an error
					Example: v.pop_back();
				*/
				signed char pop_back();

				/*
					Inserts the element at index
					Returns error code and sets the error flag in case of an error
					Example: v.insert(2, 6);
				*/
				signed char insert(size_t index, const T& value);
					private:
						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<IsTrivial, signed char>::type
						__insert_dispatch__(size_t index, const T& value);

						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<!IsTrivial, signed char>::type
						__insert_dispatch__(size_t index, const T& value);
					public:

				/*
					Erases the element at index from the vector
					Returns error code and sets the error flag in case of an error
					Example: v.erase(2);
				*/
				signed char erase(size_t index);
					private:
						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<IsTrivial, signed char>::type
						__erase_dispatch__(size_t index);

						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<!IsTrivial, signed char>::type
						__erase_dispatch__(size_t index);
					public:

				/*
					Compares two vectors
					Example: if (v1 == v2) Serial.println ("Vectors are equal");
				*/
				bool operator==(const vector& other) const;
				bool operator!=(const vector& other) const;

				/*
					Iterator
					Example: for (auto& e : v1) Serial.println (e);
				*/
				class iterator {
					private:
						T* __ptr__;

					public:

						// Helpers for algorithm.h
						typedef random_access_iterator_tag iterator_category;
						typedef T value_type;

						iterator(T* ptr = nullptr) : __ptr__(ptr) {}

						T& operator*() { return *__ptr__; }
						T* operator->() { return __ptr__; }

						// Forward iterator
						iterator& operator++() { ++__ptr__; return *this; }

						// Random access iterator
						ptrdiff_t operator-(const iterator& other) const { return __ptr__ - other.__ptr__; }
						T& operator[](ptrdiff_t n) { return __ptr__[n]; }

						// + and - operators
						iterator operator+(ptrdiff_t n) const { return iterator(__ptr__ + n); }
						iterator operator-(ptrdiff_t n) const { return iterator(__ptr__ - n); }

						// Comparison of iterators
						bool operator==(const iterator& other) const { return __ptr__ == other.__ptr__; }
						bool operator!=(const iterator& other) const { return __ptr__ != other.__ptr__; }
				};

				iterator begin() { return iterator(__data__); }
				iterator end() { return iterator(__data__ + __size__); }

				const iterator begin() const { return iterator(__data__); }
				const iterator end() const { return iterator(__data__ + __size__); }

				/*
					Inserts the element at iterator
					Sets the error flag in case of an error
					Example: v.insert(v.begin() + 3, 6);
				*/
				iterator insert(iterator pos, const T& value);

				/*
					Erases the element at index from the vector
					Sets the error flag in case of an error
					Example: v.erase(v.begin());
				*/
				iterator erase(iterator pos);

				// output the whole vector for debugging purposes
				#ifdef __OSTREAM_H__
					friend ostream& operator << (ostream& os, const vector& v) {
						os << "{ error:";
						if (!v.errorFlags())
								os << " err_ok";
						if (v.errorFlags() & err_bad_alloc)
								os << " err_bad_alloc";
						if (v.errorFlags() & err_out_of_range)
								os << " err_out_of_range";
						os << ", size:" << v.size() << ", capacity:" << v.capacity() << ", elements:[";
						for (size_t i = 0; i < v.__size__; i++) {
							if (i)
								os << ",";
							os << v[i];
						}
						os << "], data:[";
						for (size_t i = 0; i < v.__capacity__; i++) {
							if (i)
								os << ",";
							if (i < v.__size__)
								os << v[i];
							else
								os << "_";
						}
						os << "] }";
						return os;
					}
				#endif

		};

		// ----- implementation -----

		template<class T, template<typename> class Allocator>
		signed char vector<T, Allocator>::errorFlags() const { 
			return __errorFlags__ & 0b01111111; 
		}

		template<class T, template<typename> class Allocator>
		void vector<T, Allocator>::clearErrorFlags() { 
			__errorFlags__ = err_ok; 
		}

		// bool operator that tells if construction succeeded
		template<class T, template<typename> class Allocator>
		vector<T, Allocator>::operator bool() const noexcept { 
			return (errorFlags() & err_bad_alloc) == err_ok; 
		}

		template<class T, template<typename> class Allocator>
		size_t vector<T, Allocator>::size() const { 
			return __size__; 
		}

		template<class T, template<typename> class Allocator>
		size_t vector<T, Allocator>::capacity() const { 
			return __capacity__; 
		}

		// --- RESERVE ---
		template <class T, template <typename> class Allocator>
		signed char vector<T, Allocator>::reserve(size_t newCapacity) {
			if (newCapacity <= __capacity__) {
				return err_ok;
			}

			return this->__reserve_dispatch__(newCapacity);
		}

		// Trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<IsTrivial, signed char>::type
		vector<T, Allocator>::__reserve_dispatch__(size_t newCapacity) {
			T* newData = Allocator<T>().reallocate(__data__, newCapacity);
			if (newData == nullptr) {
				__errorFlags__ |= err_bad_alloc;
				return err_bad_alloc;
			}

			__data__ = newData;
			__capacity__ = newCapacity;
			return err_ok;
		}

		// Non-trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<!IsTrivial, signed char>::type
		vector<T, Allocator>::__reserve_dispatch__(size_t newCapacity) {
			static_assert(__has_move_ctor__<T>::value, "Type T must be trivially copyable or have a move constructor for vector::reserve to work reliably.");

			T* newData = Allocator<T>().allocate(newCapacity);
			if (newData == nullptr) {
				__errorFlags__ |= err_bad_alloc;
				return err_bad_alloc;
			}

			for (size_t i = 0; i < __size__; ++i) {
				new (&newData[i]) T(move(__data__[i]));
				__data__[i].~T();
			}

			if (__data__ != nullptr)
				Allocator<T>().deallocate(__data__, __capacity__);

			__data__ = newData;
			__capacity__ = newCapacity;
			return err_ok;
		}

		// --- SHRINK TO FIT ---
		template <class T, template <typename> class Allocator>
		signed char vector<T, Allocator>::shrink_to_fit() {
			if (__size__ == __capacity__)
				return err_ok;

			if (__size__ == 0) {
				clear();
				return err_ok;
			}

			return this->__shrink_to_fit_dispatch__();
		}

		// Trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<IsTrivial, signed char>::type
		vector<T, Allocator>::__shrink_to_fit_dispatch__() {
			T* newData = Allocator<T>().reallocate(__data__, __size__);
			if (!newData) {
				__errorFlags__ |= err_bad_alloc;
				return err_bad_alloc;
			}

			__data__ = newData;
			__capacity__ = __size__;
			return err_ok;
		}

		// Non-trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<!IsTrivial, signed char>::type
		vector<T, Allocator>::__shrink_to_fit_dispatch__() {
			static_assert(__has_move_ctor__<T>::value, "Type T must be trivially copyable or move constructible for shrink_to_fit.");

			T* newData = Allocator<T>().allocate(__size__);
			if (!newData) {
				__errorFlags__ |= err_bad_alloc;
				return err_bad_alloc;
			}

			for (size_t i = 0; i < __size__; ++i) {
				new (&newData[i]) T(move(__data__[i]));
				if (!newData[i]) {
					for (size_t j = i + 1; j > 0; --j)
						newData[j - 1].~T();
					Allocator<T>().deallocate(newData, __size__);
					__errorFlags__ |= err_bad_alloc;
					return err_bad_alloc;
				}
			}

			for (size_t i = 0; i < __size__; ++i)
				__data__[i].~T();

			Allocator<T>().deallocate(__data__, __capacity__);
			__data__ = newData;
			__capacity__ = __size__;

			return err_ok;
		}

		template<class T, template<typename> class Allocator>
		bool vector<T, Allocator>::empty() const {
			return __size__ == 0;
		}

		template<class T, template<typename> class Allocator>
		void vector<T, Allocator>::clear() {
			if (!is_trivially_copyable<T>::value) {
				for (size_t i = 0; i < __size__; i++)
					__data__[i].~T();
			}
			__size__ = 0;

			if (__data__ != nullptr)
				Allocator<T>().deallocate(__data__, __capacity__);
			__data__ = nullptr;
			__capacity__ = 0;
		}

		template<class T, template<typename> class Allocator>
		T* vector<T, Allocator>::data() { 
			return __data__;
		}

		// --- CONSTRUCTORS ---

		// Creates an empty vector
		template<class T, template<typename> class Allocator>
		vector<T, Allocator>::vector() {}

		// Creates a vector containing count default-constructed elements
		template <class T, template <typename> class Allocator>
		vector<T, Allocator>::vector(size_t count) {
			if (count == 0)
				return;

			this->__construct_count_dispatch__(count);
		}

		// Trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<IsTrivial, void>::type
		vector<T, Allocator>::__construct_count_dispatch__(size_t count) {
			__data__ = Allocator<T>().allocate(count);
			if (__data__ != nullptr) {
				for (size_t i = 0; i < count; ++i)
					__data__[i] = __dummy__;
				__size__ = count;
				__capacity__ = count;				
			} else {
				__errorFlags__ = err_bad_alloc;
			}
		}

		// Non-trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<!IsTrivial, void>::type
		vector<T, Allocator>::__construct_count_dispatch__(size_t count) {
			__data__ = Allocator<T>().allocate(count);
			if (__data__ != nullptr) {
				__capacity__ = count;
				for (size_t i = 0; i < count; i++) {
					new (&__data__[i]) T(__dummy__);
					__size__++;
					
					if (!__data__[i]) { 				
						clear();
						__errorFlags__ = err_bad_alloc;
						return;
					}
				}
			} else {
				__errorFlags__ = err_bad_alloc;
			}
		}

		// Creates a vector containing count copies of value
		template <class T, template <typename> class Allocator>
		vector<T, Allocator>::vector(size_t count, const T& value) {
			if (count == 0)
				return;

			this->__construct_fill_dispatch__(count, value);
		}

		// Trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<IsTrivial, void>::type
		vector<T, Allocator>::__construct_fill_dispatch__(size_t count, const T& value) {
			__data__ = Allocator<T>().allocate(count);
			if (__data__ != nullptr) {
				for (size_t i = 0; i < count; ++i)
					__data__[i] = value;
				__size__ = count;
				__capacity__ = count;				
			} else {
				__errorFlags__ = err_bad_alloc;
			}
		}

		// Non-trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<!IsTrivial, void>::type
		vector<T, Allocator>::__construct_fill_dispatch__(size_t count, const T& value) {
			__data__ = Allocator<T>().allocate(count);
			if (__data__ != nullptr) {
				__capacity__ = count;
				for (size_t i = 0; i < count; i++) {
					new (&__data__[i]) T(value);
					__size__++;
					
					if (!value or !__data__[i]) { 				
						clear();
						__errorFlags__ = err_bad_alloc;
						return;
					}
				}
			} else {
				__errorFlags__ = err_bad_alloc;
			}
		}

		// Copy constructor
		template <class T, template <typename> class Allocator>
		vector<T, Allocator>::vector(const vector& other) {
			__errorFlags__ = (other.errorFlags() & err_bad_alloc) ? err_bad_alloc : err_ok;

			if (other.__size__ == 0)
				return;

			this->__copy_construct_dispatch__(other);
		}

		// Trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<IsTrivial, void>::type
		vector<T, Allocator>::__copy_construct_dispatch__(const vector& other) {
			__data__ = Allocator<T>().allocate(other.__size__);
			if (!__data__) {
				__errorFlags__ |= err_bad_alloc;
				return;
			}

			memcpy(__data__, other.__data__, other.__size__ * sizeof(T));
			__size__ = other.__size__;
			__capacity__ = other.__size__;
		}

		// Non-trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<!IsTrivial, void>::type
		vector<T, Allocator>::__copy_construct_dispatch__(const vector& other) {
			__data__ = Allocator<T>().allocate(other.__size__);
			if (!__data__) {
				__errorFlags__ |= err_bad_alloc;
				return;
			}

			__capacity__ = other.__size__;

			for (size_t i = 0; i < other.__size__; ++i) {
				new (&__data__[i]) T(other.__data__[i]);
				__size__++;
				if (!__data__[i] or !other.__data__[i]) {
					clear();
					__errorFlags__ |= err_bad_alloc;
					return;
				}
			}
		}

		// Move constructor
		template<class T, template<typename> class Allocator>
		vector<T, Allocator>::vector(vector&& other) {
			__data__ = other.__data__;
			__size__ = other.__size__;
			__capacity__ = other.__capacity__;
			__errorFlags__ = other.errorFlags() & err_bad_alloc ? err_bad_alloc : err_ok;
			other.__data__ = nullptr;
			other.__size__ = 0;
			other.__capacity__ = 0;
			other.__errorFlags__ = err_ok;
		}

		// Creates vector from initializer list
		template <class T, template <typename> class Allocator>
		vector<T, Allocator>::vector(std::initializer_list<T> ilist) {
			if (ilist.size() == 0)
				return;

			this->__construct_ilist_dispatch__(ilist);
		}

		// Trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<IsTrivial, void>::type
		vector<T, Allocator>::__construct_ilist_dispatch__(std::initializer_list<T> ilist) {
			size_t count = ilist.size();
			__data__ = Allocator<T>().allocate(count);
			if (!__data__) {
				__errorFlags__ |= err_bad_alloc;
				return;
			}

			memcpy(__data__, ilist.begin(), count * sizeof(T));
			__size__ = count;
			__capacity__ = count;
		}

		// Non-trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<!IsTrivial, void>::type
		vector<T, Allocator>::__construct_ilist_dispatch__(std::initializer_list<T> ilist) {
			size_t count = ilist.size();
			__data__ = Allocator<T>().allocate(count);
			if (!__data__) {
				__errorFlags__ |= err_bad_alloc;
				return;
			}

			__capacity__ = count;

			for (const T& value : ilist) {
				new (&__data__[__size__]) T(value);
				__size__++;

				if (!value or !__data__[__size__ - 1]) {
					clear();
					__errorFlags__ |= err_bad_alloc;
					return;
				}
			}
		}

		// Destructor
		template<class T, template<typename> class Allocator>
		vector<T, Allocator>::~vector() {
			clear();
		}

		// --- ASSIGNMENT OPERATORS ---

		// Copy assignment
		template<class T, template<typename> class Allocator>
		vector<T, Allocator>& vector<T, Allocator>::operator=(const vector& other) {
			if (this == &other)
				return *this;

			vector tmp(other);
			if (tmp.errorFlags()) {
				__errorFlags__ |= tmp.errorFlags();
				return *this;
			}

			*this = move(tmp);
			return *this;
		}

		// Move assignment
		template<class T, template<typename> class Allocator>
		vector<T, Allocator>& vector<T, Allocator>::operator=(vector&& other) {
			if (this == &other)
				return *this;

			clear();

			__data__ = other.__data__;
			__size__ = other.__size__;
			__capacity__ = other.__capacity__;
			__errorFlags__ = other.errorFlags() & err_bad_alloc ? err_bad_alloc : err_ok;

			other.__data__ = nullptr;
			other.__size__ = 0;
			other.__capacity__ = 0;
			other.__errorFlags__ = err_ok;

			return *this;
		}

		// Assigns vector from initializer list
		template<class T, template<typename> class Allocator>
		vector<T, Allocator>& vector<T, Allocator>::operator=(std::initializer_list<T> ilist) {
			vector tmp(ilist);
			if (tmp.errorFlags()) {
				__errorFlags__ |= tmp.errorFlags();
				return *this;
			}

			*this = move(tmp);
			return *this;
		}

		// --- ELEMENT ACCESS ---

		template<class T, template<typename> class Allocator>
		T& vector<T, Allocator>::at(size_t index) {
			if (index >= __size__) {
				__errorFlags__ |= err_out_of_range;
				return __dummy__;
			}
			return __data__[index];
		}

		template<class T, template<typename> class Allocator>
		const T& vector<T, Allocator>::at(size_t index) const {
			if (index >= __size__) {
				__errorFlags__ |= err_out_of_range;
				return __dummy__;
			}
			return __data__[index];
		}

		template<class T, template<typename> class Allocator>
		T& vector<T, Allocator>::operator [] (size_t index) {
			return __data__[index];
		}

		template<class T, template<typename> class Allocator>
		const T& vector<T, Allocator>::operator [] (size_t index) const {
			return __data__[index];
		}

		template<class T, template<typename> class Allocator>
		T& vector<T, Allocator>::front() {
			if (__size__ == 0) {
				__errorFlags__ |= err_out_of_range;
				return __dummy__;
			}
			return __data__[0];
		}

		template<class T, template<typename> class Allocator>
		const T& vector<T, Allocator>::front() const {
			if (__size__ == 0) {
				__errorFlags__ |= err_out_of_range;
				return __dummy__;
			}
			return __data__[0];
		}

		template<class T, template<typename> class Allocator>
		T& vector<T, Allocator>::back() {
			if (__size__ == 0) {
				__errorFlags__ |= err_out_of_range;
				return __dummy__;
			}
			return __data__[__size__ - 1];
		}

		template<class T, template<typename> class Allocator>
		const T& vector<T, Allocator>::back() const {
			if (__size__ == 0) {
				__errorFlags__ |= err_out_of_range;
				return __dummy__;
			}
			return __data__[__size__ - 1];
		}

		// --- PUSH BACK & POP BACK ---

		template <class T, template <typename> class Allocator>
		signed char vector<T, Allocator>::push_back(const T& value) {
			if (__size__ >= __capacity__) {
				size_t newCapacity = __growCapacity__(__capacity__);
				signed char err = reserve(newCapacity);
				if (err != err_ok)
					return err;
			}

			return this->__push_back_dispatch__(value);
		}

		// Trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<IsTrivial, signed char>::type
		vector<T, Allocator>::__push_back_dispatch__(const T& value) {
			__data__[__size__] = value;
			__size__++;
			return err_ok;
		}

		// Non-trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<!IsTrivial, signed char>::type
		vector<T, Allocator>::__push_back_dispatch__(const T& value) {
			new (&__data__[__size__]) T(value);
			if (!value or !__data__[__size__]) {
				__data__[__size__].~T();
				__errorFlags__ |= err_bad_alloc;
				return err_bad_alloc;
			}

			__size__++;
			return err_ok;
		}

		template<class T, template<typename> class Allocator>
		signed char vector<T, Allocator>::pop_back() {
			if (__size__ == 0) {
				__errorFlags__ |= err_out_of_range;
				return err_out_of_range;
			}

			__size__--;

			if (!is_trivially_copyable<T>::value)
				__data__[__size__].~T();

			return err_ok;
		}

		// --- INSERT & ERASE ---

		template <class T, template <typename> class Allocator>
		signed char vector<T, Allocator>::insert(size_t index, const T& value) {
			if (index > __size__) {
				__errorFlags__ |= err_out_of_range;
				return err_out_of_range;
			}

			if (index == __size__)
				return push_back(value);

			if (__size__ >= __capacity__) {
				signed char err = reserve(__growCapacity__(__capacity__));
				if (err != err_ok)
					return err;
			}

			return this->__insert_dispatch__(index, value);
		}

		// Trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<IsTrivial, signed char>::type
		vector<T, Allocator>::__insert_dispatch__(size_t index, const T& value) {
			memmove(&__data__[index + 1], &__data__[index], (__size__ - index) * sizeof(T));
			__data__[index] = value;
			__size__++;

			return err_ok;
		}

		// Non-trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<!IsTrivial, signed char>::type
		vector<T, Allocator>::__insert_dispatch__(size_t index, const T& value) {
			static_assert(__has_move_ctor__<T>::value, "Type T must be trivially copyable or have a move constructor for vector::insert.");

			for (size_t i = __size__; i > index; --i) {
				new (&__data__[i]) T(move(__data__[i - 1]));
				__data__[i - 1].~T();
			}

			new (&__data__[index]) T(value);

			if (!__data__[index]) {
				__data__[index].~T();
				for (size_t i = index; i < __size__; ++i) {
					new (&__data__[i]) T(move(__data__[i + 1]));
					__data__[i + 1].~T();
				}

				__errorFlags__ |= err_bad_alloc;
				return err_bad_alloc;
			}

			__size__++;
			return err_ok;
		}

		template<class T, template<typename> class Allocator>
		typename vector<T, Allocator>::iterator vector<T, Allocator>::insert(iterator pos, const T& value) {
			size_t index = pos - begin();

			if (insert(index, value) != err_ok)
				return end();

			return begin() + index;
		}

		template <class T, template <typename> class Allocator>
		signed char vector<T, Allocator>::erase(size_t index) {
			if (index >= __size__) {
				__errorFlags__ |= err_out_of_range;
				return err_out_of_range;
			}

			return this->__erase_dispatch__(index);
		}

		// Trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<IsTrivial, signed char>::type
		vector<T, Allocator>::__erase_dispatch__(size_t index) {
			if (index < __size__ - 1)
				memmove(&__data__[index], &__data__[index + 1], (__size__ - index - 1) * sizeof(T));

			__size__--;
			return err_ok;
		}

		// Non-trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<!IsTrivial, signed char>::type
		vector<T, Allocator>::__erase_dispatch__(size_t index) {
			static_assert(__has_move_ctor__<T>::value, "Type T must be trivially copyable or have a move constructor for vector::erase.");

			__data__[index].~T();
			for (size_t i = index; i < __size__ - 1; ++i) {
				new (&__data__[i]) T(move(__data__[i + 1]));
				__data__[i + 1].~T();
			}

			__size__--;
			return err_ok;
		}

		template<class T, template<typename> class Allocator>
		typename vector<T, Allocator>::iterator vector<T, Allocator>::erase(iterator pos) {
			size_t index = pos - begin();

			if (erase(index) != err_ok)
				return end();

			return begin() + index;
		}

		// --- COMPARISON ---

		template<class T, template<typename> class Allocator>
		bool vector<T, Allocator>::operator==(const vector& other) const {
			if (__size__ != other.__size__)
				return false;

			for (size_t i = 0; i < __size__; i++)
				if (!(__data__[i] == other.__data__[i]))
					return false;

			return true;
		}

		template<class T, template<typename> class Allocator>
		bool vector<T, Allocator>::operator!=(const vector& other) const {
			return !(*this == other);
		}

	} // namespace lstd

#endif
