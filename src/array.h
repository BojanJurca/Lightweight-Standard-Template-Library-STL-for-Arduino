/*
 * Lightweight STL
 *
 * Bojan Jurca with Copilot and Gemini, 2026
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Exception-free implementation of lstd::array
 */

#pragma once
#ifndef __ARRAY_H__
	#define __ARRAY_H__

	#include <Arduino.h>

	#ifdef __ALGORITHM_H__
		#pragma message("Include array.h prior to including algorithm.h")
	#endif

	#include <new>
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

		template<class T, size_t N>
		class array {

			private:

				T __data__[N] {};

				mutable signed char __errorFlags__ = err_ok;

				mutable T __dummy__ {};

				// SFINAE dispatchers for initializing from initializer_list
				template <bool IsTrivial = is_trivially_copyable<T>::value>
				typename enable_if<IsTrivial, void>::type
				__construct_ilist_dispatch__(std::initializer_list<T> init);

				template <bool IsTrivial = is_trivially_copyable<T>::value>
				typename enable_if<!IsTrivial, void>::type
				__construct_ilist_dispatch__(std::initializer_list<T> init);

				// SFINAE dispatchers for initializing from C array
				template <bool IsTrivial = is_trivially_copyable<T>::value>
				typename enable_if<IsTrivial, void>::type
				__construct_carray_dispatch__(const T (&Carray)[N]);

				template <bool IsTrivial = is_trivially_copyable<T>::value>
				typename enable_if<!IsTrivial, void>::type
				__construct_carray_dispatch__(const T (&Carray)[N]);

			public:

				signed char errorFlags() const;
				void clearErrorFlags();
				// bool operator that tells if construction succeeded
				explicit operator bool() const noexcept;

				T* data();
				const T* data() const;
				size_t size() const;
				size_t capacity() const;
				bool empty() const;

				/* 	
						Creates an array filled with default values.
						Example: array<int, 3> a;
				*/
				array() = default;

				/*
					Creates an array from an initializer list.
					Sets the error flag in case of an error.
					Example: array<int, 3> a1 = {1, 2, 3};
							or: array<int, 3> a2({1, 2, 3});
				*/
				array(std::initializer_list<T> init);

				/*
					Creates an array from a C array.
					Sets the error flag in case of an error.
					Example: int carr = {1, 2, 3}; array<int, 3> a(carr);
				*/
				explicit array(const T (&Carray)[N]);

				/*
					Returns an element at the index with checking the boundaries.
					Sets the error flag in case of an error.
					Example: int i = a.at(2);
				*/
				T& at(size_t index);
				const T& at(size_t index) const;
				
				/*
					Returns an element at the index without checking the boundaries.
					Example: int i = a[2];
				*/
				T& operator [] (size_t index);
				const T& operator [] (size_t index) const;

				/*
					Compares two arrays.
					Example: if (a1 == a2) Serial.println ("Arrays are equal");
				*/
				bool operator==(const array& other) const;
				bool operator!=(const array& other) const;

				/*
					Iterator
					Example: for (auto& e : a1) Serial.println (e);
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
				iterator end() { return iterator(__data__ + N); }

				const iterator begin() const { return iterator(const_cast<T*>(__data__)); }
				const iterator end() const { return iterator(const_cast<T*>(__data__ + N)); }

				// output the whole array for debugging purposes
				#ifdef __OSTREAM_H__
					friend ostream& operator << (ostream& os, const array& a) {
						os << "{ error:";
						if (!a.errorFlags())
							os << " err_ok";
						if (a.errorFlags() & err_bad_alloc)
							os << " err_bad_alloc";
						if (a.errorFlags() & err_out_of_range)
							os << " err_out_of_range";
						os << ", size:" << a.size() << ", elements:[";
						for (size_t i = 0; i < N; i++) {
							if (i)
								os << ",";
							os << a[i];
						}
						os << "] }";
						return os;
					}
				#endif

		};

		// ----- implementation -----

		template<class T, size_t N>
		signed char array<T, N>::errorFlags() const { 
			return __errorFlags__ & 0b01111111; 
		}

		template<class T, size_t N>
		void array<T, N>::clearErrorFlags() { 
			__errorFlags__ = err_ok; 
		}

		template<class T, size_t N>
		array<T, N>::operator bool() const noexcept { 
			return (errorFlags() & err_bad_alloc) == err_ok; 
		}

		template<class T, size_t N>
		size_t array<T, N>::size() const { 
			return N;
		}

		template<class T, size_t N>
		size_t array<T, N>::capacity() const { 
			return N;
		}

		template<class T, size_t N>
		bool array<T, N>::empty() const {
			return N == 0;
		}

		template<class T, size_t N>
		T* array<T, N>::data() { 
			return __data__;
		}

		template<class T, size_t N>
		const T* array<T, N>::data() const { 
			return __data__;
		}

		// --- CONSTRUCTORS ---

		// Creates an array from an initializer list.
		template<class T, size_t N>
		array<T, N>::array(std::initializer_list<T> init) {
			if (N != init.size()) {
				__errorFlags__ = err_out_of_range;
				return;
			}

			this->__construct_ilist_dispatch__(init);
		}

		// Trivially copyable data types
		template<class T, size_t N>
		template<bool IsTrivial>
		typename enable_if<IsTrivial, void>::type
		array<T, N>::__construct_ilist_dispatch__(std::initializer_list<T> init) {
			memcpy(__data__, init.begin(), N * sizeof(T));
		}

		// Non-trivially copyable data types
		template<class T, size_t N>
		template<bool IsTrivial>
		typename enable_if<!IsTrivial, void>::type
		array<T, N>::__construct_ilist_dispatch__(std::initializer_list<T> init) {
			size_t i = 0;
			for (const T& value : init) {
				__data__[i].~T();
				new (&__data__[i]) T(value);
				if (!value || !__data__[i]) {
					__errorFlags__ |= err_bad_alloc;
					return;
				}
				i++;
			}
		}

		// Creates an array from C array.
		template<class T, size_t N>
		array<T, N>::array(const T (&Carray)[N]) {
			this->__construct_carray_dispatch__(Carray);
		}

		// Trivially copyable data types
		template<class T, size_t N>
		template<bool IsTrivial>
		typename enable_if<IsTrivial, void>::type
		array<T, N>::__construct_carray_dispatch__(const T (&Carray)[N]) {
			memcpy(__data__, Carray, N * sizeof(T));
		}

		// Non-trivially copyable data types
		template<class T, size_t N>
		template<bool IsTrivial>
		typename enable_if<!IsTrivial, void>::type
		array<T, N>::__construct_carray_dispatch__(const T (&Carray)[N]) {
			for (size_t i = 0; i < N; i++) {
				__data__[i].~T();
				new (&__data__[i]) T(Carray[i]);
				if (!Carray[i] || !__data__[i]) {
					__errorFlags__ |= err_bad_alloc;
					return;
				}
			}
		}

		// --- ELEMENT ACCESS ---

		template<class T, size_t N>
		T& array<T, N>::at(size_t index) {
			if (index >= N) {
				__errorFlags__ |= err_out_of_range;
				return __dummy__;
			}
			return __data__[index];
		}

		template<class T, size_t N>
		const T& array<T, N>::at(size_t index) const {
			if (index >= N) {
				__errorFlags__ |= err_out_of_range;
				return __dummy__;
			}
			return __data__[index];
		}

		template<class T, size_t N>
		T& array<T, N>::operator [] (size_t index) {
			return __data__[index];
		}

		template<class T, size_t N>
		const T& array<T, N>::operator [] (size_t index) const {
			return __data__[index];
		}

		// --- COMPARISON ---

		template<class T, size_t N>
		bool array<T, N>::operator==(const array& other) const {
			for (size_t i = 0; i < N; i++)
				if (!(__data__[i] == other.__data__[i]))
					return false;
			return true;
		}

		template<class T, size_t N>
		bool array<T, N>::operator!=(const array& other) const {
			return !(*this == other);
		}

	} // namespace lstd

#endif
