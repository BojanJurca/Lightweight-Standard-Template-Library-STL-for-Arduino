/*
 * Lightweight STL
 * Copyright (C) 2026 Bojan Jurca
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 *
 * The default allocator
 */


#pragma once
#ifndef __ALLOCATOR_H__
	#define __ALLOCATOR_H__


	namespace lstd {


		template<typename T>
		class allocator {
			public:

				T* allocate(size_t n) {
					void* p = malloc(n * sizeof(T));
					return static_cast<T*>(p);
				}

				void deallocate(T* ptr, size_t) {
					free(ptr);
				}

				T* reallocate(T* ptr, size_t n) {
					void* p = realloc(ptr, n * sizeof(T));
					return static_cast<T*>(p);
				}

		};

	} // namespace lstl

#endif