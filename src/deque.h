/*
 * Lightweight STL
 *
 * Bojan Jurca with Copilot and Gemini, 2026
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Exception-free implementation of lstd::deque
 */

#pragma once
#ifndef __DEQUE_H__
	#define __DEQUE_H__

	#include <Arduino.h>

	#ifdef __ALGORITHM_H__
		#pragma message("Include deque.h prior to including algorithm.h")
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

		template<class T, template<typename> class Allocator = allocator>
		class deque {

			private: 

				T* __data__ = nullptr;
				size_t __front__ = 0;
				size_t __size__ = 0;
				size_t __capacity__ = 0;

				mutable T __dummy__ {};

			protected:

				mutable signed char __errorFlags__ = err_ok;

				/* 	
						Considering small controler's memory a modest growth of capacity is appropriate.
				*/
				size_t __growCapacity__(size_t current) {
					return current + 8;
				}

			public:

				signed char errorFlags() const;
				void clearErrorFlags();
				// bool operator that tells if construction succeeded
				explicit operator bool() const noexcept;
				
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
						Creates an empty deque.
						Example: deque<int> d;
				*/
				deque();

				/*
					Creates a deque containing count default-constructed elements.
					Sets the error flag in case of an error.
					Example: deque<int> d(8);
				*/
				explicit deque(size_t count);
					private:
						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<IsTrivial, void>::type
						__construct_count_dispatch__(size_t count);

						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<!IsTrivial, void>::type
						__construct_count_dispatch__(size_t count);
					public:

				/*
					Creates a deque containing count copies of value.
					Sets the error flag in case of an error.
					Example: deque<int> d(6, 2);
				*/
				deque(size_t count, const T& value);
					private:
						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<IsTrivial, void>::type
						__construct_fill_dispatch__(size_t count, const T& value);

						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<!IsTrivial, void>::type
						__construct_fill_dispatch__(size_t count, const T& value);
					public:

				/*
					Copy constructor.
					Example: deque<int> d2 = d1;
				*/
				deque(const deque& other);
					private:
						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<IsTrivial, void>::type
						__copy_construct_dispatch__(const deque& other);

						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<!IsTrivial, void>::type
						__copy_construct_dispatch__(const deque& other);
					public:				

				/*
					Move constructor.
					Sets the error flag in case of an error.
					Example: deque<int> d2(move(d1));
							or: deque<int> d4 = move(d3);
				*/
				deque(deque&& other);

				/*
					Creates a deque from an initializer list.
					Sets the error flag in case of an error.
					Example: deque<int> d1 = {1, 2, 3};
							or: deque<int> d2 ({1, 2, 3});
				*/
				deque(std::initializer_list<T> ilist);
					private:
						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<IsTrivial, void>::type
						__construct_ilist_dispatch__(std::initializer_list<T> ilist);

						template <bool IsTrivial = is_trivially_copyable<T>::value>
						typename enable_if<!IsTrivial, void>::type
						__construct_ilist_dispatch__(std::initializer_list<T> ilist);
					public:

				/*
					Destructor.
				*/
				~deque();

				/*
					Copy assignment.
					Sets the error flag in case of an error.
					Example: d1 = d2;
				*/
				deque& operator=(const deque& other);

				/*
					Move assignment.
					Sets the error flag in case of an error.
					Example: d2 = move(d1);
				*/
				deque& operator=(deque&& other);

				/*
					Assigns deque from an initializer list.
					Sets the error flag in case of an error.
					Example: d = {1, 2, 3};
				*/
				deque& operator=(std::initializer_list<T> ilist);
	
				/*
					Returns an element at the index with checking the boundaries.
					Sets the error flag in case of an error.
					Example: int i = d.at(2);
				*/
				T& at(size_t index);
				const T& at(size_t index) const;
				
				/*
					Returns an element at the index without checking the boundaries.
					Example: int i = d[2];
				*/
				T& operator [] (size_t index);
				const T& operator [] (size_t index) const;

				/*
					Returns the reference to the first element.
					Sets the error flag in case of an error.
					Example: int i = d.front();
				*/
				T& front();
				const T& front() const;

				/*
					Returns the reference to the last element.
					Sets the error flag in case of an error.
					Example: int i = d.back();
				*/
				T& back();
				const T& back() const;			

				/*
					Inserts a new element at the end of the deque
					Returns error code and sets the error flag in case of an error
					Example: d.push_back(8);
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
					Inserts a new element at the beginning of the deque
					Returns error code and sets the error flag in case of an error
					Example: d.push_front(8);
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
					Erases the last element from the deque.
					Returns error code and sets the error flag in case of an error.
					Example: d.pop_back();
				*/
				signed char pop_back();

				/*
					Erases the first element from the deque.
					Returns error code and sets the error flag in case of an error.
					Example: d.pop_front();
				*/
				signed char pop_front();

				/*
					Inserts the element at index into the deque.
					Returns error code and sets the error flag in case of an error.
					Example: d.insert(2, 6);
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
					Erases the element at index from the deque.
					Returns error code and sets the error flag in case of an error.
					Example: d.erase(2);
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
					Compares two deques.
					Example: if (d1 == d2) Serial.println ("deques are equal");
				*/
				bool operator==(const deque& other) const;
				bool operator!=(const deque& other) const;

				/*
					Iterator
					Example: for (auto& e : d1) Serial.println (e);
				*/
				class iterator {
					private:
						deque<T, Allocator>* __deque__;
						size_t __idx__;

					public:

						// Helpers for algorithm.h
						typedef random_access_iterator_tag iterator_category;
						typedef T value_type;

						iterator(deque<T, Allocator>* container = nullptr, size_t idx = 0) : __deque__(container), __idx__(idx) {}

						T& operator*() { return (*__deque__)[__idx__]; }
						T* operator->() { return &((*__deque__)[__idx__]); }

						// Forward iterator
						iterator& operator++() { ++__idx__; return *this; }

						// Random access iterator
						ptrdiff_t operator-(const iterator& other) const { return (ptrdiff_t)__idx__ - (ptrdiff_t)other.__idx__; }
						T& operator[](ptrdiff_t n) { return (*__deque__)[__idx__ + n]; }

						// + and - operators
 						iterator operator+(ptrdiff_t n) const { return iterator(__deque__, __idx__ + n); }
						iterator operator-(ptrdiff_t n) const { return iterator(__deque__, __idx__ - n); }

						// Comparison of iterators
						bool operator==(const iterator& other) const { return __idx__ == other.__idx__; }
						bool operator!=(const iterator& other) const { return __idx__ != other.__idx__; }
				};

				iterator begin() { return iterator(this, 0); }
				iterator end()   { return iterator(this, __size__); }

				iterator begin() const { return iterator(const_cast<deque<T, Allocator>*>(this), 0); }
				iterator end() const { return iterator( const_cast<deque<T, Allocator>*>(this), __size__); }

				/*
					Inserts the element at iterator.
					Sets the error flag in case of an error.
					Example: d.insert(d.begin() + 3, 6);
				*/
				iterator insert(iterator pos, const T& value);

				/*
					Erases the element at iterator from the deque.
					Sets the error flag in case of an error.
					Example: d.erase(d.begin());
				*/
				iterator erase(iterator pos);

				// output the whole deque for debugging purposes
				#ifdef __OSTREAM_H__
					friend ostream& operator << (ostream& os, const deque& d) {
						os << "{ error:";
						if (!d.errorFlags())
								os << " err_ok";
						if (d.errorFlags() & err_bad_alloc)
								os << " err_bad_alloc";
						if (d.errorFlags() & err_out_of_range)
								os << " err_out_of_range";
						os << ", size:" << d.size() << ", capacity:" << d.capacity() << ", elements:[";
						for (size_t i = 0; i < d.__size__; i++) {
							if (i)
								os << ",";
							os << d[i];
						}
						os << "], data:[";
						for (size_t i = 0; i < d.__capacity__; i++) {
							if (i)
								os << ",";

							bool occupied = false;
							for (size_t j = 0; j < d.__size__; j++) {
									size_t idx = (d.__front__ + j) % d.__capacity__;
									if (idx == i) {
											occupied = true;
											break;
									}
							}

							if (occupied)
								os << d.__data__[i];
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
		signed char deque<T, Allocator>::errorFlags() const { 
			return __errorFlags__ & 0b01111111; 
		}

		template<class T, template<typename> class Allocator>
		void deque<T, Allocator>::clearErrorFlags() { 
			__errorFlags__ = err_ok; 
		}

		// bool operator that tells if construction succeeded
		template<class T, template<typename> class Allocator>
		deque<T, Allocator>::operator bool() const noexcept { 
			return (errorFlags() & err_bad_alloc) == err_ok; 
		}

		template<class T, template<typename> class Allocator>
		size_t deque<T, Allocator>::size() const { 
			return __size__; 
		}

		template<class T, template<typename> class Allocator>
		size_t deque<T, Allocator>::capacity() const { 
			return __capacity__; 
		}

		// --- RESERVE ---
		template <class T, template <typename> class Allocator>
		signed char deque<T, Allocator>::reserve(size_t newCapacity) {
			if (newCapacity <= __capacity__) return err_ok;
			return this->__reserve_dispatch__(newCapacity);
		}

		// Trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<IsTrivial, signed char>::type
		deque<T, Allocator>::__reserve_dispatch__(size_t newCapacity) {
			T* newData = Allocator<T>().reallocate(__data__, newCapacity);
			if (!newData) {
				__errorFlags__ |= err_bad_alloc;
				return err_bad_alloc;
			}
			__data__ = newData;

			if (__front__ + __size__ > __capacity__) {
				size_t newFront = __front__ + newCapacity - __capacity__;
				memmove(__data__ + newFront, __data__ + __front__, (__capacity__ - __front__) * sizeof(T));
				__front__ = newFront;
			}
			__capacity__ = newCapacity;
			return err_ok;
		}

		// Non-trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<!IsTrivial, signed char>::type
		deque<T, Allocator>::__reserve_dispatch__(size_t newCapacity) {
			static_assert(__has_move_ctor__<T>::value, "Type T must be trivially copyable or have a move constructor.");

			T* newData = Allocator<T>().allocate(newCapacity);
			if (!newData) {
				__errorFlags__ |= err_bad_alloc;
				return err_bad_alloc;
			}

			for (size_t i = 0; i < __size__; ++i) {
				size_t oldIndex = (__front__ + i) % __capacity__;
				new (&newData[i]) T(move(__data__[oldIndex]));
				if (!newData[i]) {
					for (size_t j = i + 1; j > 0; --j) newData[j - 1].~T();
					Allocator<T>().deallocate(newData, newCapacity);
					__errorFlags__ |= err_bad_alloc;
					return err_bad_alloc;
				}
			}

			for (size_t i = 0; i < __size__; ++i) {
				size_t oldIndex = (__front__ + i) % __capacity__;
				__data__[oldIndex].~T();
			}

			if (__data__) Allocator<T>().deallocate(__data__, __capacity__);
			__data__ = newData;
			__front__ = 0;
			__capacity__ = newCapacity;
			return err_ok;
		}

		// --- SHRINK TO FIT ---
		template <class T, template <typename> class Allocator>
		signed char deque<T, Allocator>::shrink_to_fit() {
			if (__size__ == __capacity__)
				return err_ok;

			if (__size__ == 0) {
				if (__data__) {
					Allocator<T>().deallocate(__data__, __capacity__);
					__data__ = nullptr;
				}
				__front__ = 0;
				__capacity__ = 0;
				return err_ok;
			}

			return this->__shrink_to_fit_dispatch__();
		}

		// Trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<IsTrivial, signed char>::type
		deque<T, Allocator>::__shrink_to_fit_dispatch__() {
			T* newData = Allocator<T>().allocate(__size__);
			if (!newData) {
				__errorFlags__ |= err_bad_alloc;
				return err_bad_alloc;
			}

			size_t size1 = __size__;
			if (size1 > (__capacity__ - __front__))
				size1 = __capacity__ - __front__;
			size_t size2 = __size__ - size1;
			memcpy(newData, __data__ + __front__, size1 * sizeof(T));
			if (size2 > 0)
				memcpy(newData + size1, __data__, size2 * sizeof(T));

			Allocator<T>().deallocate(__data__, __capacity__);
			__data__ = newData;
			__front__ = 0;
			__capacity__ = __size__;
			return err_ok;
		}

		// Non-trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<!IsTrivial, signed char>::type
		deque<T, Allocator>::__shrink_to_fit_dispatch__() {
			static_assert(__has_move_ctor__<T>::value, "Type T must be trivially copyable or have a move constructor for deque::shrink_to_fit.");

			T* newData = Allocator<T>().allocate(__size__);
			if (!newData) {
				__errorFlags__ |= err_bad_alloc;
				return err_bad_alloc;
			}

			for (size_t i = 0; i < __size__; i++) {
				new (&newData[i]) T(move(operator[](i)));
				if (!newData[i]) {
					for (size_t j = i + 1; j > 0; --j)
						newData[j - 1].~T();

					Allocator<T>().deallocate(newData, __size__);
					__errorFlags__ |= err_bad_alloc;
					return err_bad_alloc;
				}
			}

			for (size_t i = 0; i < __size__; i++)
				operator[](i).~T();

			Allocator<T>().deallocate(__data__, __capacity__);
			__data__ = newData;
			__front__ = 0;
			__capacity__ = __size__;
			return err_ok;
		}

		template<class T, template<typename> class Allocator>
		bool deque<T, Allocator>::empty() const {
			return __size__ == 0;
		}

		template<class T, template<typename> class Allocator>
		void deque<T, Allocator>::clear() {
			if (!is_trivially_copyable<T>::value) {
				for (size_t i = 0; i < __size__; i++) {
					size_t idx = (__front__ + i) % __capacity__;
					__data__[idx].~T();
				}
			}
			if (__data__ != nullptr)
				Allocator<T>().deallocate(__data__, __capacity__);
			__data__ = nullptr;
			__front__ = 0;
			__size__ = 0;
			__capacity__ = 0;
		}

		// --- CONSTRUCTORS ---

		// Creates an empty deque
		template<class T, template<typename> class Allocator>
		deque<T, Allocator>::deque() {}

		// Creates a deque containing count default-constructed elements.
		template <class T, template <typename> class Allocator>
		deque<T, Allocator>::deque(size_t count) {
			if (count == 0)
				return;

			this->__construct_count_dispatch__(count);
		}

		// Trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<IsTrivial, void>::type
		deque<T, Allocator>::__construct_count_dispatch__(size_t count) {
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
		deque<T, Allocator>::__construct_count_dispatch__(size_t count) {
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

		// Creates a deque containing count copies of value
		template <class T, template <typename> class Allocator>
		deque<T, Allocator>::deque(size_t count, const T& value) {
			if (count == 0)
				return;

			this->__construct_fill_dispatch__(count, value);
		}

		// Trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<IsTrivial, void>::type
		deque<T, Allocator>::__construct_fill_dispatch__(size_t count, const T& value) {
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
		deque<T, Allocator>::__construct_fill_dispatch__(size_t count, const T& value) {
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
		deque<T, Allocator>::deque(const deque& other) {
			__errorFlags__ = (other.errorFlags() & err_bad_alloc) ? err_bad_alloc : err_ok;

			if (other.__size__ == 0)
				return;

			this->__copy_construct_dispatch__(other);
		}

		// Trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<IsTrivial, void>::type
		deque<T, Allocator>::__copy_construct_dispatch__(const deque& other) {
			__data__ = Allocator<T>().allocate(other.__size__);
			if (__data__ == nullptr) {
				__errorFlags__ |= err_bad_alloc;
				return;
			}

			size_t size1 = other.__capacity__ - other.__front__;
			if (size1 > other.__size__)
				size1 = other.__size__;
			size_t size2 = other.__size__ - size1;
			memcpy(__data__, other.__data__ + other.__front__, size1 * sizeof(T));
			if (size2 > 0)
				memcpy(__data__ + size1, other.__data__, size2 * sizeof(T));

			__size__ = other.__size__;
			__capacity__ = other.__size__;
		}

		// Non-trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<!IsTrivial, void>::type
		deque<T, Allocator>::__copy_construct_dispatch__(const deque& other) {
			__data__ = Allocator<T>().allocate(other.__size__);
			if (__data__ == nullptr) {
				__errorFlags__ |= err_bad_alloc;
				return;
			}
			__capacity__ = other.__size__;

			for (size_t i = 0; i < other.__size__; i++) {
				new (&__data__[i]) T(other[i]);
				__size__++;
				if (!__data__[i]) {
					clear();
					__errorFlags__ |= err_bad_alloc;
					return;
				}
			}
		}

		// Move constructor.
		template<class T, template<typename> class Allocator>
		deque<T, Allocator>::deque(deque&& other) {
			__data__ = other.__data__;
			__front__ = other.__front__;
			__size__ = other.__size__;
			__capacity__ = other.__capacity__;
			__errorFlags__ = other.errorFlags() & err_bad_alloc ? err_bad_alloc : err_ok;
			other.__data__ = nullptr;
			other.__front__ = 0;
			other.__size__ = 0;
			other.__capacity__ = 0;
			other.__errorFlags__ = err_ok;
		}

		// Creates a deque from initializer list
		template <class T, template <typename> class Allocator>
		deque<T, Allocator>::deque(std::initializer_list<T> ilist) {
			if (ilist.size() == 0)
				return;

			this->__construct_ilist_dispatch__(ilist);
		}

		// Trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<IsTrivial, void>::type
		deque<T, Allocator>::__construct_ilist_dispatch__(std::initializer_list<T> ilist) {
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
		deque<T, Allocator>::__construct_ilist_dispatch__(std::initializer_list<T> ilist) {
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

		// Destructor.
		template<class T, template<typename> class Allocator>
		deque<T, Allocator>::~deque() {
			clear();
		}

		// --- ASSIGNMENT OPERATORS ---

		// Copy assignment.
		template<class T, template<typename> class Allocator>
		deque<T, Allocator>& deque<T, Allocator>::operator=(const deque& other) {
			if (this == &other)
				return *this;

			deque tmp(other);
			if (tmp.errorFlags()) {
				__errorFlags__ |= tmp.errorFlags();
				return *this;
			}

			*this = move(tmp);
			return *this;			
		}

		// Move assignment.
		template<class T, template<typename> class Allocator>
		deque<T, Allocator>& deque<T, Allocator>::operator=(deque&& other) {
			if (this == &other)
				return *this;

			clear();

			__data__ = other.__data__;
			__front__ = other.__front__;
			__size__ = other.__size__;
			__capacity__ = other.__capacity__;
			__errorFlags__ = other.errorFlags() & err_bad_alloc ? err_bad_alloc : err_ok;

			other.__data__ = nullptr;
			other.__front__ = 0;
			other.__size__ = 0;
			other.__capacity__ = 0;
			other.__errorFlags__ = err_ok;

			return *this;
		}

		// Assigns deque from an initializer list.
		template<class T, template<typename> class Allocator>
		deque<T, Allocator>& deque<T, Allocator>::operator=(std::initializer_list<T> ilist) {
			deque tmp(ilist);
			if (tmp.errorFlags()) {
				__errorFlags__ |= tmp.errorFlags();
				return *this;
			}

			*this = move(tmp);
			return *this;
		}

		// --- ELEMENT ACCESS ---

		template<class T, template<typename> class Allocator>
		T& deque<T, Allocator>::at(size_t index) {
			if (index >= __size__) {
				__errorFlags__ |= err_out_of_range;
				return __dummy__;
			}
			return __data__[(__front__ + index) % __capacity__];
		}

		template<class T, template<typename> class Allocator>
		const T& deque<T, Allocator>::at(size_t index) const {
			if (index >= __size__) {
				__errorFlags__ |= err_out_of_range;
				return __dummy__;
			}
			return __data__[(__front__ + index) % __capacity__];
		}

		template<class T, template<typename> class Allocator>
		T& deque<T, Allocator>::operator [] (size_t index) {
			return __data__[(__front__ + index) % __capacity__];
		}

		template<class T, template<typename> class Allocator>
		const T& deque<T, Allocator>::operator [] (size_t index) const {
			return __data__[(__front__ + index) % __capacity__];
		}

		template<class T, template<typename> class Allocator>
		T& deque<T, Allocator>::front() {
			if (__size__ == 0) {
				__errorFlags__ |= err_out_of_range;
				return __dummy__;
			}
			return __data__[__front__];
		}

		template<class T, template<typename> class Allocator>
		const T& deque<T, Allocator>::front() const {
			if (__size__ == 0) {
				__errorFlags__ |= err_out_of_range;
				return __dummy__;
			}
			return __data__[__front__];
		}

		template<class T, template<typename> class Allocator>
		T& deque<T, Allocator>::back() {
			if (__size__ == 0) {
				__errorFlags__ |= err_out_of_range;
				return __dummy__;
			}
			return __data__[(__front__ + __size__ - 1) % __capacity__];
		}

		template<class T, template<typename> class Allocator>
		const T& deque<T, Allocator>::back() const {
			if (__size__ == 0) {
				__errorFlags__ |= err_out_of_range;
				return __dummy__;
			}
			return __data__[(__front__ + __size__ - 1) % __capacity__];
		}

		// --- PUSH BACK & PUSH FRONT ---

		template <class T, template <typename> class Allocator>
		signed char deque<T, Allocator>::push_back(const T& value) {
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
		deque<T, Allocator>::__push_back_dispatch__(const T& value) {
			operator[](__size__) = value;
			__size__++;
			return err_ok;
		}

		// Non-trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<!IsTrivial, signed char>::type
		deque<T, Allocator>::__push_back_dispatch__(const T& value) {
			size_t index = (__front__ + __size__) % __capacity__;
			new (&__data__[index]) T(value);
			if (!value or !__data__[index]) {
				__data__[index].~T();
				__errorFlags__ |= err_bad_alloc;
				return err_bad_alloc;
			}
			__size__++;
			return err_ok;
		}

		template <class T, template <typename> class Allocator>
		signed char deque<T, Allocator>::push_front(const T& value) {
			if (__size__ >= __capacity__) {
				size_t newCapacity = __growCapacity__(__capacity__);
				signed char err = reserve(newCapacity);
				if (err != err_ok)
					return err;
			}

			return this->__push_front_dispatch__(value);
		}

		// Trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<IsTrivial, signed char>::type
		deque<T, Allocator>::__push_front_dispatch__(const T& value) {
			size_t index = (__front__ + __capacity__ - 1) % __capacity__;
			__data__[index] = value;
			__size__++;
			__front__ = index;
			return err_ok;
		}

		// Non-trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<!IsTrivial, signed char>::type
		deque<T, Allocator>::__push_front_dispatch__(const T& value) {
			size_t index = (__front__ + __capacity__ - 1) % __capacity__;
			new (&__data__[index]) T(value);
			if (!value or !__data__[index]) {
				__data__[index].~T();
				__errorFlags__ |= err_bad_alloc;
				return err_bad_alloc;
			}
			__size__++;
			__front__ = index;
			return err_ok;
		}

		// --- POP BACK & POP FRONT ---

		template<class T, template<typename> class Allocator>
		signed char deque<T, Allocator>::pop_back() {
			if (__size__ == 0) {
				__errorFlags__ |= err_out_of_range;
				return err_out_of_range;
			}

			if (!is_trivially_copyable<T>::value)
				__data__[(__front__ + __size__ - 1) % __capacity__].~T();

			__size__--;
			return err_ok;
		}

		template<class T, template<typename> class Allocator>
		signed char deque<T, Allocator>::pop_front() {
			if (__size__ == 0) {
				__errorFlags__ |= err_out_of_range;
				return err_out_of_range;
			}

			if (!is_trivially_copyable<T>::value)
				__data__[__front__].~T();

			__front__ = (__front__ + 1) % __capacity__;
			__size__--;
			return err_ok;
		}

		// --- INSERT & ERASE ---

		template <class T, template <typename> class Allocator>
		signed char deque<T, Allocator>::insert(size_t index, const T& value) {
			if (index > __size__) {
				__errorFlags__ |= err_out_of_range;
				return err_out_of_range;
			}
			if (index == 0)
				return push_front(value);
	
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
		deque<T, Allocator>::__insert_dispatch__(size_t index, const T& value) {
			if (index < __size__ / 2) {
				size_t newFront = (__front__ + __capacity__ - 1) % __capacity__;
				if (__front__ > 0 && __front__ + index <= __capacity__)
					memmove(&__data__[newFront], &__data__[__front__], index * sizeof(T));
				else
					for (size_t i = 0; i < index; ++i)
						__data__[(newFront + i) % __capacity__] = operator[](i);

				__front__ = newFront;
				operator[](index) = value;
			} else {
				size_t startPhys = (__front__ + index) % __capacity__;
				size_t count = __size__ - index;
				if (startPhys + count < __capacity__)
					memmove(&__data__[startPhys + 1], &__data__[startPhys], count * sizeof(T));
				else
					for (size_t i = __size__; i > index; --i)
						__data__[(__front__ + i) % __capacity__] = __data__[(__front__ + i - 1) % __capacity__];
		
				__data__[startPhys] = value;
			}
			__size__++;
			return err_ok;
		}

		// Non-trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<!IsTrivial, signed char>::type
		deque<T, Allocator>::__insert_dispatch__(size_t index, const T& value) {
			static_assert(__has_move_ctor__<T>::value, "Type T must be trivially copyable or have a move constructor for deque::insert.");

			if (index < __size__ / 2) {
				size_t newFront = (__front__ + __capacity__ - 1) % __capacity__;
				new (&__data__[newFront]) T(move(__data__[__front__]));
				__data__[__front__].~T();
				for (size_t i = 0; i < index - 1; ++i) {
					size_t dst = (__front__ + __capacity__ + i) % __capacity__;
					size_t src = (__front__ + i + 1) % __capacity__;
					new (&__data__[dst]) T(move(__data__[src]));
					__data__[src].~T();
				}
				size_t target = (__front__ + index - 1) % __capacity__;
				new (&__data__[target]) T(value);
				if (!__data__[target]) {
					__data__[target].~T();
					for (size_t i = index - 1; i > 0; --i) {
						size_t dst = (__front__ + i) % __capacity__;
						size_t src = (__front__ + i - 1) % __capacity__;
						new (&__data__[dst]) T(move(__data__[src]));
						__data__[src].~T();
					}
					new (&__data__[__front__]) T(move(__data__[newFront]));
					__data__[newFront].~T();
					__errorFlags__ |= err_bad_alloc;
					return err_bad_alloc;
				}
				__front__ = newFront;
			} else {
				for (size_t i = __size__; i > index; --i) {
					size_t dst = (__front__ + i) % __capacity__;
					size_t src = (__front__ + i - 1) % __capacity__;
					new (&__data__[dst]) T(move(__data__[src]));
					__data__[src].~T();
				}
				size_t target = (__front__ + index) % __capacity__;
				new (&__data__[target]) T(value);
				if (!__data__[target]) {
					__data__[target].~T();
					for (size_t i = index; i < __size__; ++i) {
						size_t dst = (__front__ + i) % __capacity__;
						size_t src = (__front__ + i + 1) % __capacity__;
						new (&__data__[dst]) T(move(__data__[src]));
						__data__[src].~T();
					}
					__errorFlags__ |= err_bad_alloc;
					return err_bad_alloc;
				}
			}
			__size__++;
			return err_ok;
		}

		template<class T, template<typename> class Allocator>
		typename deque<T, Allocator>::iterator deque<T, Allocator>::insert(iterator pos, const T& value) {
			size_t index = pos - begin();

			if (insert(index, value) != err_ok)
				return end();

			return begin() + index;
		}

		template <class T, template <typename> class Allocator>
		signed char deque<T, Allocator>::erase(size_t index) {
			if (index >= __size__) {
				__errorFlags__ |= err_out_of_range;
				return err_out_of_range;
			}
			if (index == 0)
				return pop_front();
			if (index == __size__ - 1)
				return pop_back();
			return this->__erase_dispatch__(index);
		}

		// Trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<IsTrivial, signed char>::type
		deque<T, Allocator>::__erase_dispatch__(size_t index) {
			if (index < __size__ / 2) {
				if (__front__ + index < __capacity__)
					memmove(&__data__[__front__ + 1], &__data__[__front__], index * sizeof(T));
				else
					for (size_t i = index; i > 0; --i)
						__data__[(__front__ + i) % __capacity__] = __data__[(__front__ + i - 1) % __capacity__];
				__front__ = (__front__ + 1) % __capacity__;
			} else {
				size_t startPhys = (__front__ + index) % __capacity__;
				size_t count = __size__ - index - 1;
				if (startPhys + count < __capacity__)
					memmove(&__data__[startPhys], &__data__[startPhys + 1], count * sizeof(T));
				else
					for (size_t i = index; i < __size__ - 1; ++i)
						__data__[(__front__ + i) % __capacity__] = __data__[(__front__ + i + 1) % __capacity__];
			}
			__size__--;
			return err_ok;
		}

		// Non-trivially copyable data types
		template <class T, template <typename> class Allocator>
		template <bool IsTrivial>
		typename enable_if<!IsTrivial, signed char>::type
		deque<T, Allocator>::__erase_dispatch__(size_t index) {
			static_assert(__has_move_ctor__<T>::value, "Type T must be trivially copyable or have a move constructor for deque::erase.");

			__data__[(__front__ + index) % __capacity__].~T();

			if (index < __size__ / 2) {
				for (size_t i = index; i > 0; --i) {
					size_t dst = (__front__ + i) % __capacity__;
					size_t src = (__front__ + i - 1) % __capacity__;
					new (&__data__[dst]) T(move(__data__[src]));
					__data__[src].~T();
				}
				__front__ = (__front__ + 1) % __capacity__;
			} else {
				for (size_t i = index; i < __size__ - 1; ++i) {
					size_t dst = (__front__ + i) % __capacity__;
					size_t src = (__front__ + i + 1) % __capacity__;
					new (&__data__[dst]) T(move(__data__[src]));
					__data__[src].~T();
				}
			}

			__size__--;
			return err_ok;
		}

		template<class T, template<typename> class Allocator>
		typename deque<T, Allocator>::iterator deque<T, Allocator>::erase(iterator pos) {
			size_t index = pos - begin();

			if (erase(index) != err_ok)
				return end();

			return begin() + index;
		}

		// --- COMPARISON ---

		template<class T, template<typename> class Allocator>
		bool deque<T, Allocator>::operator==(const deque& other) const {
			if (__size__ != other.__size__)
				return false;

			for (size_t i = 0; i < __size__; i++)
				if (!(operator[](i) == other[i]))
					return false;

			return true;
		}

		template<class T, template<typename> class Allocator>
		bool deque<T, Allocator>::operator!=(const deque& other) const {
			return !(*this == other);
		}

	} // namespace lstd

#endif
