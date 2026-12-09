/*
 * Lightweight STL
 *
 * Bojan Jurca with Copilot and Gemini, 2026
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Exception-free implementation of lstd::queue
 */

#pragma once
#ifndef __QUEUE_H__
	#define __QUEUE_H__

	#include <Arduino.h>

	#ifdef __ALGORITHM_H__
		#pragma message("Include queue.h prior to including algorithm.h")
	#endif

	#include <new>
	#include "deque.h"

	namespace lstd {	

		template <typename T, typename Container = deque<T>>
		class queue : private Container {
			public:

				signed char errorFlags() const { return Container::errorFlags(); }
				void clearErrorFlags() { Container::clearErrorFlags(); }
				// bool operator that tells if construction succeeded
				explicit operator bool() const noexcept { return static_cast<bool>(static_cast<const Container&>(*this)); }
				
				size_t size() const { return Container::size(); }
				size_t capacity() const { return Container::capacity(); }
				signed char reserve(size_t newCapacity) { return Container::reserve(newCapacity); }
				signed char shrink_to_fit() { return Container::shrink_to_fit(); }
				bool empty() const { return Container::empty(); }
				void clear() { Container::clear(); }

				/* 	
						Creates an empty queue.
						Example: queue<int> q;
				*/
				queue() = default;

				/*
					Creates a queue containing count default-constructed elements.
					Sets the error flag in case of an error.
					Example: queue<int> q(6);
				*/
				explicit queue(size_t count) : Container(count) {}

				/*
					Creates a queue containing count copies of value.
					Sets the error flag in case of an error.
					Example: queue<int> q(6, 2);
				*/
				queue(size_t count, const T& value) : Container(count, value) {}

				/*
					Copy constructor.
					Example: queue<int> q2 = q1;
				*/
				queue(const queue& other) = default;

				/*
					Move constructor.
					Sets the error flag in case of an error.
					Example: queue<int> q2(move(q1));
							or: queue<int> q4 = move(q3);
				*/
				queue(queue&& other) = default;

				/*
					Creates a queue from an initializer list.
					Sets the error flag in case of an error.
					Example: queue<int> q1 = {1, 2, 3};
							or: queue<int> q2 ({1, 2, 3});
				*/
				queue(std::initializer_list<T> init) : Container(init) {}
	
				/*
					Destructor.
				*/
				~queue() = default;

				/*
					Copy assignment.
					Sets the error flag in case of an error.
					Example: q1 = q2;
				*/
				queue& operator=(const queue& other) {
					Container::operator=(other);
					return *this;
				}

				/*
					Move assignment.
					Sets the error flag in case of an error.
					Example: q2 = move(q1);
				*/
				queue& operator=(queue&& other) {
					Container::operator=(move(other));
					return *this;
				}

				/*
					Assigns queue from an initializer list.
					Sets the error flag in case of an error.
					Example: q = {1, 2, 3};
				*/
				queue& operator=(std::initializer_list<T> init) {
					Container::operator=(init);
					return *this;
				}

				/*
					Returns an element at the index with checking the boundaries.
					Sets the error flag in case of an error.
					Example: int i = q.at(2);
				*/
				T& at(size_t index) { return Container::at(index); }
				const T& at(size_t index) const { return Container::at(index); }
				
				/*
					Returns an element at the index without checking the boundaries.
					Example: int i = q[2];
				*/
				T& operator [] (size_t index) { return Container::operator[](index); }
				const T& operator [] (size_t index) const { return Container::operator[](index); }

				/*
					Returns the reference to the first element.
					Sets the error flag in case of an error.
					Example: int i = q.front();
				*/
				T& front() { return Container::front(); }
				const T& front() const { return Container::front(); }

				/*
					Returns the reference to the last element.
					Sets the error flag in case of an error.
					Example: int i = q.back();
				*/
				T& back() { return Container::back(); }
				const T& back() const { return Container::back(); }

				/*
					Inserts a new element at the end of the queue.
					Returns error code and sets the error flag in case of an error.
					Example: q.push(6);
				*/
				signed char push(const T& value) { return Container::push_back(value); }

				/*
					Erases the first element from the queue.
					Returns error code and sets the error flag in case of an error.
					Example: q.pop();
				*/
				signed char pop() { return Container::pop_front(); }

				/*
					Compares two queues.
					Example: if (q1 == q2) Serial.println ("Queues are equal");
				*/
				bool operator==(const queue& other) const { return Container::operator==(other); }
				bool operator!=(const queue& other) const { return !Container::operator==(other); }

				/*
					Iterator
					Example: for (auto& e : q) Serial.println (e);
				*/
				typename Container::iterator begin() { return Container::begin(); }
				typename Container::iterator end() { return Container::end(); }

				const typename Container::iterator begin() const { return Container::begin(); }
				const typename Container::iterator end() const { return Container::end(); }

				// output the whole queue for debugging purposes
				#ifdef __OSTREAM_H__
					friend ostream& operator << (ostream& os, const queue& q) { return os << static_cast<const Container&>(q); }
				#endif

		};

	} // namespace lstd

#endif
