/*
 * Lightweight STL
 *
 * Bojan Jurca with Copilot and Gemini, 2026
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Exception-free implementation of lstd::circular_buffer
 */

#pragma once
#ifndef __CIRCULAR_BUFFER_H__
	#define __CIRCULAR_BUFFER_H__

	#include <Arduino.h>

	#ifdef __ALGORITHM_H__
		#pragma message("Include circular_buffer.h prior to including algorithm.h")
	#endif

	#include <new>
	#include "deque.h"

	namespace lstd {

		template <typename T, template<typename> class Allocator = allocator>
		class circular_buffer : protected deque<T, Allocator> {
			public:

				signed char errorFlags() const { return deque<T, Allocator>::errorFlags(); }
				void clearErrorFlags() { deque<T, Allocator>::clearErrorFlags(); }
				// bool operator that tells if construction succeeded
				explicit operator bool() const noexcept { return static_cast<bool>(static_cast<const deque<T, Allocator>&>(*this)); }
				
				size_t size() const { return deque<T, Allocator>::size(); }
				size_t capacity() const { return deque<T, Allocator>::capacity(); }
				bool empty() const { return deque<T, Allocator>::empty(); }
				void clear() { deque<T, Allocator>::clear(); }

				/* 	
						Creates an empty circular_buffer with capacity.
						Example: circular_buffer<int> cb(3);
				*/
				explicit circular_buffer(size_t capacity) { deque<T, Allocator>::reserve(capacity); }

				/*
					Creates a circular_buffer containing count copies of value.
					Sets the error flag in case of an error.
					Example: circular_buffer<int> cb(6, 2);
				*/
				circular_buffer(size_t count, const T& value) : deque<T, Allocator>(count, value) {}

				/*
					Copy constructor.
					Example: circular_buffer<int> cb2 = cb1;
				*/
				circular_buffer(const circular_buffer& other) = default;

				/*
					Move constructor.
					Sets the error flag in case of an error.
					Example: circular_buffer<int> cb2(move(cb1));
							or: circular_buffer<int> cb4 = move(cb3);
				*/
				circular_buffer(circular_buffer&& other) = default;

				/*
					Creates a circular_buffer from an initializer list.
					Sets the error flag in case of an error.
					Example: circular_buffer<int> cb1 = {1, 2, 3};
							or: circular_buffer<int> cb2({1, 2, 3});
				*/
				circular_buffer(std::initializer_list<T> init) : deque<T, Allocator>(init) {}

				/*
					Destructor.
				*/
				~circular_buffer() = default;

				/*
					Copy assignment.
					Sets the error flag in case of an error.
					Example: cb1 = cb2;
				*/
				circular_buffer& operator=(const circular_buffer& other) {
					deque<T, Allocator>::operator=(other);
					return *this;
				}

				/*
					Move assignment.
					Sets the error flag in case of an error.
					Example: cb2 = move(cb1);
				*/
				circular_buffer& operator=(circular_buffer&& other) {
					deque<T, Allocator>::operator=(move(other));
					return *this;
				}

				/*
					Assigns circular_buffer from an initializer list.
					Sets the error flag in case of an error.
					Example: cb = {1, 2, 3};
				*/
				circular_buffer& operator=(std::initializer_list<T> init) {
					if (capacity() != init.size()) {
						deque<T, Allocator>::__errorFlags__ |= err_bad_alloc;
						return *this;
					}
					deque<T, Allocator>::operator=(init);
					return *this;
				}

				/*
					Returns an element at the index with checking the boundaries.
					Sets the error flag in case of an error.
					Example: int i = cb.at(2);
				*/
				T& at(size_t index) { return deque<T, Allocator>::at(index); }
				const T& at(size_t index) const { return deque<T, Allocator>::at(index); }
				
				/*
					Returns an element at the index without checking the boundaries.
					Example: int i = cb[2];
				*/
				T& operator [] (size_t index) { return deque<T, Allocator>::operator[](index); }
				const T& operator [] (size_t index) const { return deque<T, Allocator>::operator[](index); }

				/*
					Returns the reference to the first element.
					Sets the error flag in case of an error.
					Example: int i = cb.front();
				*/
				T& front() { return deque<T, Allocator>::front(); }
				const T& front() const { return deque<T, Allocator>::front(); }

				/*
					Returns the reference to the last element.
					Sets the error flag in case of an error.
					Example: int i = cb.back();
				*/
				T& back() { return deque<T, Allocator>::back(); }
				const T& back() const { return deque<T, Allocator>::back(); }

				/*
					Inserts a new element at the beginning/end of the circular_buffer.
					Returns error code and sets the error flag in case of an error.
					Example: cb.push_back(8);
				*/
				signed char push_back(const T& value) { 
					if (capacity() == 0) {
						deque<T, Allocator>::__errorFlags__ |= err_bad_alloc;
						return err_bad_alloc;
					}
					if (size() == capacity())
						deque<T, Allocator>::pop_front();
					return deque<T, Allocator>::push_back(value); 
				}

				signed char push_front(const T& value) { 
					if (capacity() == 0) {
						deque<T, Allocator>::__errorFlags__ |= err_bad_alloc;
						return err_bad_alloc;
					}
					if (size() == capacity())
						deque<T, Allocator>::pop_back();
					return deque<T, Allocator>::push_front(value); 
				}

				/*
					Erases the first/last element from the circular_buffer.
					Returns error code and sets the error flag in case of an error.
					Example: cb.pop_back();
				*/
				signed char pop_back() { return deque<T, Allocator>::pop_back(); }
				signed char pop_front() { return deque<T, Allocator>::pop_front(); }

				/*
					Compares two circular_buffers.
					Example: if (cb1 == cb2) Serial.println ("Circular buffers are equal");
				*/
				bool operator==(const circular_buffer& other) const { return deque<T, Allocator>::operator==(other); }
				bool operator!=(const circular_buffer& other) const { return !deque<T, Allocator>::operator==(other); }

				/*
					Iterator
					Example: for (auto& e : cb) Serial.println (e);
				*/
				typename deque<T, Allocator>::iterator begin() { return deque<T, Allocator>::begin(); }
				typename deque<T, Allocator>::iterator end() { return deque<T, Allocator>::end(); }

				const typename deque<T, Allocator>::iterator begin() const { return deque<T, Allocator>::begin(); }
				const typename deque<T, Allocator>::iterator end() const { return deque<T, Allocator>::end(); }

				// output the whole circular_buffer for debugging purposes
				#ifdef __OSTREAM_H__
					friend ostream& operator << (ostream& os, const circular_buffer& cb) { return os << static_cast<const deque<T, Allocator>&>(cb); }
				#endif

		};

	} // namespace lstd

#endif
