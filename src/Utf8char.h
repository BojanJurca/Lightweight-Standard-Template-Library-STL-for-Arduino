/*
 * Lightweight STL
 * Copyright (C) 2026 Bojan Jurca
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * UTF-8 characters
 */


#pragma once
#ifndef __Utf8char_H__
    #define __Utf8char_H__


	namespace lstd {	


        struct Utf8char {
            char c_str [5] = {}; // max 4 + null terminator
            public:
            Utf8char () {}

            inline Utf8char (const char* s) {
                int len = length (static_cast<unsigned char> (s [0]));
                memcpy (c_str, s, len);
                c_str [len] = '\0';
            }

            inline bool operator == (const Utf8char& other) const {
                return strcmp (c_str, other.c_str) == 0;
            }

            inline bool operator==(const char* other) const {
                return strcmp (c_str, other) == 0;
            }

            inline int length (unsigned char lead) {
                if ((lead & 0x80) == 0) return 1;           // 0xxxxxxx
                if ((lead & 0xE0) == 0xC0) return 2;        // 110xxxxx
                if ((lead & 0xF0) == 0xE0) return 3;        // 1110xxxx
                if ((lead & 0xF8) == 0xF0) return 4;        // 11110xxx
                return 0; // doesn't happen
            }
        };

        class utf8_iterator {
            const char* __ptr__;

        public:
            utf8_iterator (const char* ptr) : __ptr__ (ptr) {}

                static int length (unsigned char lead) {
                    if ((lead & 0x80) == 0) return 1;           // 0xxxxxxx
                    if ((lead & 0xE0) == 0xC0) return 2;        // 110xxxxx
                    if ((lead & 0xF0) == 0xE0) return 3;        // 1110xxxx
                    if ((lead & 0xF8) == 0xF0) return 4;        // 11110xxx
                    return 0; // doesn't happen
                }

            inline Utf8char operator *() const {
                int len = length (static_cast<unsigned char> (*__ptr__));
                Utf8char u8c;
                memcpy (u8c.c_str, __ptr__, len);
                u8c.c_str [len] = '\0';
                return u8c;
            }

            inline char* get() const { return (char *) __ptr__; }

            inline void set(const Utf8char& c) {
                int len = length (static_cast<unsigned char> (*__ptr__));
                memcpy ((void *) __ptr__, c.c_str, len); // overwrite in-place
            }

            inline utf8_iterator& operator ++ () {
                int len = length(static_cast<unsigned char> (*__ptr__));
                __ptr__ += len;
                return *this;
            }

            inline bool operator < (const utf8_iterator& other) const { return __ptr__ < other.__ptr__; }
            inline bool operator <= (const utf8_iterator& other) const { return __ptr__ <= other.__ptr__; }
            inline bool operator == (const utf8_iterator& other) const { return __ptr__ == other.__ptr__; }
            inline bool operator != (const utf8_iterator& other) const { return __ptr__ != other.__ptr__; }
        };


    };


#endif
