/*
 * Lightweight STL
 * Copyright (C) 2026 Bojan Jurca
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Type traits
 */

#pragma once
#ifndef __TRAITS_H__
	#define __TRAITS_H__

	#include <Arduino.h>

	namespace lstd {

		/*
		 * 	enable_if
		 */

		template <bool B, typename T = void>
		struct enable_if {};

		template <typename T>
		struct enable_if<true, T> {
			typedef T type;
		};

		/*
		 * 	is_same
		 */

		template<typename T, typename U>
		struct is_same {
			static const bool value = false;
		};

		template<typename T>
		struct is_same<T, T> {
			static const bool value = true;
		};

		/*
		 * 	remove_reference, remove_const, remove_volatile, remove_cv
		 */

		template<typename T> struct remove_reference      { using type = T; };
		template<typename T> struct remove_reference<T&>  { using type = T; };
		template<typename T> struct remove_reference<T&&> { using type = T; };

		template<typename T> struct remove_const          { using type = T; };
		template<typename T> struct remove_const<const T> { using type = T; };

		template<typename T> struct remove_volatile             { using type = T; };
		template<typename T> struct remove_volatile<volatile T> { using type = T; };

		template<typename T>
		struct remove_cv {
			using type = typename remove_volatile<typename remove_const<T>::type>::type;
		};

		/*
		 * 	is_pointer
		 */

		template <typename T> struct is_pointer                    { static const bool value = false; };
		template <typename T> struct is_pointer<T*>                { static const bool value = true; };
		template <typename T> struct is_pointer<T* const>          { static const bool value = true; };
		template <typename T> struct is_pointer<T* volatile>       { static const bool value = true; };
		template <typename T> struct is_pointer<T* const volatile> { static const bool value = true; };

		/*
		 * 	is_arithmetic (integral and floating-point types)
		 */

		template <typename T>
		struct is_arithmetic {
			static const bool value =
				is_same<T, bool>::value ||
				is_same<T, char>::value ||
				is_same<T, signed char>::value ||
				is_same<T, unsigned char>::value ||
				is_same<T, short>::value ||
				is_same<T, unsigned short>::value ||
				is_same<T, int>::value ||
				is_same<T, unsigned int>::value ||
				is_same<T, long>::value ||
				is_same<T, unsigned long>::value ||
				is_same<T, long long>::value ||
				is_same<T, unsigned long long>::value ||
				is_same<T, float>::value ||
				is_same<T, double>::value ||
				is_same<T, long double>::value;
		};

		/*
		 * 	void_t & __declval__ helpers for SFINAE detection
		 */

		template <typename...>
		using void_t = void;

		template <typename T>
		T&& __declval__() noexcept;

		/*
		 * 	Optional manual macro for marking structs/classes as trivially copyable
		 * 	(useful for local structs inside functions on older avr-gcc compilers)
		 */

		#if defined(__GNUC__) || defined(__clang__)
			#define LSTD_TRIVIALLY_COPYABLE using lstd_trivially_copyable __attribute__((unused)) = void
		#else
			#define LSTD_TRIVIALLY_COPYABLE using lstd_trivially_copyable = void
		#endif

		template <typename T, typename = void>
		struct __has_inline_trivially_copyable__ {
			static const bool value = false;
		};

		template <typename T>
		struct __has_inline_trivially_copyable__<T, void_t<typename T::lstd_trivially_copyable>> {
			static const bool value = true;
		};

		/*
		 * 	Does class or struct implement operator bool()?
		 */

		template <typename T, typename = void>
		struct __has_bool_operator__ {
			static const bool value = false;
		};

		template <typename T>
		struct __has_bool_operator__<
			T,
			void_t<decltype(static_cast<bool>(__declval__<const T&>()))>
		> {
			static const bool value = true;
		};

		/*
		 * 	is_trivially_copyable
		 *
		 * 	A type is considered trivially copyable (construction cannot fail) if:
		 * 	1. It is an arithmetic type (int, float, double, ...), OR
		 * 	2. It is a struct/class with __is_trivially_copyable(T) (or manual marker),
		 * 	   is NOT a pointer, and does NOT implement operator bool().
		 */

		template <typename T>
		struct __is_trivially_copyable_helper__ {
				static const bool value =
						is_arithmetic<T>::value ||
						__has_inline_trivially_copyable__<T>::value ||
						(
								__is_trivially_copyable(T) &&
								!is_pointer<T>::value &&
								!__has_bool_operator__<T>::value
						);
		};


		template <typename T>
		struct is_trivially_copyable {
			static const bool value = __is_trivially_copyable_helper__<typename remove_cv<T>::type>::value;
		};

		/*
		 * 	Does class or structure have a move constructor?
		 */

		template <typename T, typename = void>
		struct __has_move_ctor__ {
			static const bool value = false;
		};

		template <typename T>
		struct __has_move_ctor__<
			T,
			void_t<decltype(T(__declval__<T>()))>
		> {
			static const bool value = true;
		};

		/*
		 * 	iterator traits
		 */

		struct forward_iterator_tag {};
		struct bidirectional_iterator_tag {};
		struct random_access_iterator_tag {};

		template<typename Iterator>
		struct iterator_traits {
			typedef typename Iterator::iterator_category iterator_category;
			typedef typename Iterator::value_type value_type;
		};

		template<typename T>
		struct iterator_traits<T*> {
			typedef random_access_iterator_tag iterator_category;
			typedef T value_type;
		};

		template<typename T>
		struct iterator_traits<const T*> {
			typedef random_access_iterator_tag iterator_category;
			typedef T value_type;
		};

	} // namespace lstd

#endif
