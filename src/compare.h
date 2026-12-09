/*
 * Lightweight STL
 * Copyright (C) 2026 Bojan Jurca
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 *
 * The default compare
 */

#pragma once
#ifndef __COMPARE_H__
	#define __COMPARE_H__

	namespace lstd {

        // Default comparison class.
        template<typename T>
        struct compare {
            bool operator()(const T& a,
                            const T& b) const {
                return a < b;
            }
        };

        // Specialization for const char*
        template <>
        struct compare<const char*> {
            bool operator()(const char* a, const char* b) const {
                if (!a) return b != nullptr;
                if (!b) return false;
                return strcmp(a, b) < 0;
            }
        };

	}

#endif