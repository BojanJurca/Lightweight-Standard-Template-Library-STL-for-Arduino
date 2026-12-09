/*
 * Lightweight STL
 *
 * Bojan Jurca with Copilot and Gemini, 2026
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Implementation of fixed-capacity lstd::Cstring.
 */


#pragma once
#ifndef __CSTRING_H__
    #define __CSTRING_H__


    #include <stddef.h>
    #include <stdint.h>
    #include <stdio.h>
    #include <string.h>
    #ifdef ARDUINO
        #include <Arduino.h>
    #endif
    #ifndef ARDUINO_ARCH_AVR
        #include <time.h>
    #endif
    #include "iostream.h"


    // error flags: there are only two types of error flags that can be set: err_overflow and err_out_of_range - please note that all errors are negative (char) numbers
    #define err_ok              ((signed char) 0b00000000) //    0 - no error    
    #define err_overflow        ((signed char) 0b10000001) // -127 - buffer overflow
    #define err_out_of_range    ((signed char) 0b10000010) // -126 - invalid index

    static const size_t npos = (size_t) -1;


    namespace lstd {	


        template<size_t N>
        struct Cstring {

            protected:

                // N bytes of payload, one overflow-detection byte, and one guard byte.
                char __c_str__[N + 2] = {};
                signed char __errorFlags__ = err_ok;

                void __finishWrite__(bool preserveErrors = false) {
                    if (__c_str__[N]) {
                        if (preserveErrors) __errorFlags__ |= err_overflow;
                        else __errorFlags__ = err_overflow;
                        __c_str__[N] = 0;
                    } else if (!preserveErrors) {
                        __errorFlags__ = err_ok;
                    }
                    __c_str__[N + 1] = 0;
                }

                void __assign__(const char *other, bool preserveSourceErrors = false) {
                    if (!other) {
                        __c_str__[0] = 0;
                        if (!preserveSourceErrors) __errorFlags__ = err_ok;
                        return;
                    }
                    strncpy(__c_str__, other, N + 1);
                    __c_str__[N + 1] = 0;
                    __finishWrite__(preserveSourceErrors);
                }

                void __append__(const char *other) {
                    if (!other || (__errorFlags__ & err_overflow)) return;
                    size_t l = strlen(__c_str__);
                    strncat(__c_str__, other, N + 1 - l);
                    __finishWrite__(true);
                }

            public:
                signed char errorFlags() const { return __errorFlags__ & 0b01111111; }
                void clearErrorFlags() { __errorFlags__ = err_ok; }
                
                // bool operator that tells if construction/operations succeeded without overflow
                explicit operator bool() const noexcept { return (errorFlags() & err_overflow) == err_ok; }

                // let the lstd library know this class is trivially copyable
                using lstd_trivially_copyable __attribute__((unused)) = void;                

                Cstring() = default;
                Cstring(const char *other) { __assign__(other); }
                
                // let GCC know Cstring is a trivial data type
                Cstring(const Cstring& other) = default;

                template<size_t M>
                Cstring(const Cstring<M>& other) {
                    __errorFlags__ = other.errorFlags();
                    __assign__(other.c_str(), true);
                }

                Cstring(char other) {
                    if (N) {
                        __c_str__[0] = other;
                        __c_str__[1] = 0;
                    } else {
                        __c_str__[0] = 0;
                        __errorFlags__ = err_overflow;
                    }
                }

                Cstring(int number)                { snprintf(__c_str__, N + 2, "%i", number); __finishWrite__(); }
                Cstring(unsigned int number)       { snprintf(__c_str__, N + 2, "%u", number); __finishWrite__(); }
                Cstring(long number)               { snprintf(__c_str__, N + 2, "%ld", number); __finishWrite__(); }
                Cstring(unsigned long number)      { snprintf(__c_str__, N + 2, "%lu", number); __finishWrite__(); }
                #ifndef ARDUINO_ARCH_AVR
                    Cstring(long long number)          { snprintf(__c_str__, N + 2, "%lld", number); __finishWrite__(); }
                    Cstring(unsigned long long number) { snprintf(__c_str__, N + 2, "%llu", number); __finishWrite__(); }
                #endif

                Cstring(float number)       { __formatFloat__((double) number); }
                Cstring(double number)      { __formatFloat__(number); }
                Cstring(long double number) { __formatFloat__((double) number); }

                #ifndef ARDUINO_ARCH_AVR
                    Cstring(const struct tm& st) {
                        char buf[80] = {};
                        strftime(buf, sizeof(buf), "%Y/%m/%d %T", &st);
                        __assign__(buf);
                    }
                #endif

                explicit operator char *() __attribute__((always_inline)) { return __c_str__; }
                explicit operator const char *() const __attribute__((always_inline)) { return __c_str__; }
                #ifdef ARDUINO
                    operator String() const { return String(__c_str__); }
                #endif

                Cstring& operator =(const char *other) { __assign__(other); return *this; }
                
                // let GCC know Cstring is a trivial data type
                Cstring& operator =(const Cstring& other) = default;

                template<size_t M>
                Cstring& operator =(const Cstring<M>& other) {
                    __errorFlags__ = other.errorFlags();
                    __assign__(other.c_str(), true);
                    return *this;
                }

                Cstring& operator =(char other) {
                    __errorFlags__ = err_ok;
                    if (N) { __c_str__[0] = other; __c_str__[1] = 0; }
                    else { __c_str__[0] = 0; __errorFlags__ = err_overflow; }
                    return *this;
                }

                Cstring& operator =(int number)                { snprintf(__c_str__, N + 2, "%i", number); __finishWrite__(); return *this; }
                Cstring& operator =(unsigned int number)       { snprintf(__c_str__, N + 2, "%u", number); __finishWrite__(); return *this; }
                Cstring& operator =(long number)               { snprintf(__c_str__, N + 2, "%ld", number); __finishWrite__(); return *this; }
                Cstring& operator =(unsigned long number)      { snprintf(__c_str__, N + 2, "%lu", number); __finishWrite__(); return *this; }
                #ifndef ARDUINO_ARCH_AVR
                    Cstring& operator =(long long number)          { snprintf(__c_str__, N + 2, "%lld", number); __finishWrite__(); return *this; }
                    Cstring& operator =(unsigned long long number) { snprintf(__c_str__, N + 2, "%llu", number); __finishWrite__(); return *this; }
                #endif
                Cstring& operator =(float number)       { __formatFloat__((double) number); return *this; }
                Cstring& operator =(double number)      { __formatFloat__(number); return *this; }
                Cstring& operator =(long double number) { __formatFloat__((double) number); return *this; }

                #ifndef ARDUINO_ARCH_AVR
                    Cstring& operator =(const struct tm& st) {
                        char buf[80] = {};
                        strftime(buf, sizeof(buf), "%Y/%m/%d %T", &st);
                        __assign__(buf);
                        return *this;
                    }
                #endif

                Cstring& operator +=(const char *other) { __append__(other); return *this; }
                Cstring& operator +=(const Cstring& other) {
                    if (this == &other) { Cstring tmp(other); return (*this += tmp.c_str()); }
                    __append__(other.__c_str__);
                    __errorFlags__ |= other.__errorFlags__;
                    return *this;
                }

                template<size_t M>
                Cstring& operator +=(const Cstring<M>& other) {
                    __append__(other.c_str());
                    __errorFlags__ |= other.errorFlags();
                    return *this;
                }

                Cstring& operator +=(char other) {
                    if (!(__errorFlags__ & err_overflow)) {
                        size_t l = strlen(__c_str__);
                        if (l < N) { __c_str__[l] = other; __c_str__[l + 1] = 0; }
                        else __errorFlags__ |= err_overflow;
                    }
                    return *this;
                }

                Cstring& operator +=(int number)                { return __appendNumber__(number, "%i"); }
                Cstring& operator +=(unsigned int number)       { return __appendNumber__(number, "%u"); }
                Cstring& operator +=(long number)               { return __appendNumber__(number, "%ld"); }
                Cstring& operator +=(unsigned long number)      { return __appendNumber__(number, "%lu"); }
                #ifndef ARDUINO_ARCH_AVR
                    Cstring& operator +=(long long number)          { return __appendNumber__(number, "%lld"); }
                    Cstring& operator +=(unsigned long long number) { return __appendNumber__(number, "%llu"); }
                #endif
                Cstring& operator +=(float number)       { return __appendFloat__((double) number); }
                Cstring& operator +=(double number)      { return __appendFloat__(number); }
                Cstring& operator +=(long double number) { return __appendFloat__((double) number); }

                #ifndef ARDUINO_ARCH_AVR
                    Cstring& operator +=(const struct tm& st) {
                        char buf[80] = {};
                        strftime(buf, sizeof(buf), "%Y/%m/%d %T", &st);
                        __append__(buf);
                        return *this;
                    }
                #endif

                Cstring operator +(const char *other) const { Cstring tmp(*this); tmp += other; return tmp; }
                Cstring operator +(const Cstring& other) const { Cstring tmp(*this); tmp += other; return tmp; }
                Cstring operator +(char other) const { Cstring tmp(*this); tmp += other; return tmp; }

                template<size_t M>
                Cstring<N + M> operator +(const Cstring<M>& other) const {
                    Cstring<N + M> tmp(*this);
                    tmp += other;
                    return tmp;
                }

                friend Cstring operator +(const char *lhs, const Cstring& rhs) {
                    Cstring tmp(lhs);
                    tmp += rhs;
                    return tmp;
                }

                friend Cstring operator +(char lhs, const Cstring& rhs) {
                    Cstring tmp(lhs);
                    tmp += rhs;
                    return tmp;
                }

                bool operator ==(const char *other) const { return other && strcmp(__c_str__, other) == 0; }
                bool operator !=(const char *other) const { return !(*this == other); }
                bool operator < (const char *other) const { return other && strcmp(__c_str__, other) < 0; }
                bool operator <=(const char *other) const { return other && strcmp(__c_str__, other) <= 0; }
                bool operator > (const char *other) const { return other && strcmp(__c_str__, other) > 0; }
                bool operator >=(const char *other) const { return other && strcmp(__c_str__, other) >= 0; }

                bool operator ==(const Cstring& other) const { return strcmp(__c_str__, other.__c_str__) == 0; }
                bool operator !=(const Cstring& other) const { return !(*this == other); }
                bool operator < (const Cstring& other) const { return strcmp(__c_str__, other.__c_str__) < 0; }
                bool operator <=(const Cstring& other) const { return strcmp(__c_str__, other.__c_str__) <= 0; }
                bool operator > (const Cstring& other) const { return strcmp(__c_str__, other.__c_str__) > 0; }
                bool operator >=(const Cstring& other) const { return strcmp(__c_str__, other.__c_str__) >= 0; }

                template<size_t M> bool operator ==(const Cstring<M>& other) const { return strcmp(__c_str__, other.c_str()) == 0; }
                template<size_t M> bool operator !=(const Cstring<M>& other) const { return !(*this == other); }
                template<size_t M> bool operator < (const Cstring<M>& other) const { return strcmp(__c_str__, other.c_str()) < 0; }
                template<size_t M> bool operator <=(const Cstring<M>& other) const { return strcmp(__c_str__, other.c_str()) <= 0; }
                template<size_t M> bool operator > (const Cstring<M>& other) const { return strcmp(__c_str__, other.c_str()) > 0; }
                template<size_t M> bool operator >=(const Cstring<M>& other) const { return strcmp(__c_str__, other.c_str()) >= 0; }

                // Returns character at the index with boundaries checking
                char& at(size_t index) {
                    if (index >= N) {
                        __errorFlags__ |= err_out_of_range;
                        static char dummy;
                        dummy = 0;
                        return dummy;
                    }
                    return __c_str__[index];
                }

                char at(size_t index) const {
                    if (index >= N) return 0;
                    return __c_str__[index];
                }

                // Returns character at the index without boundaries checking
                template<typename T>
                char& operator [] (T index)       { return __c_str__[index]; }

                template<typename T>
                char  operator [] (T index) const { return __c_str__[index]; }

                inline char *c_str() __attribute__((always_inline)) { return __c_str__; }
                inline const char *c_str() const __attribute__((always_inline)) { return __c_str__; }
                inline size_t length() const __attribute__((always_inline)) { return strlen(__c_str__); }
                inline size_t max_size() const __attribute__((always_inline)) { return N; }

                Cstring<N> substr(size_t pos = 0, size_t len = npos) const {
                    Cstring<N> r;
                    r.__errorFlags__ = __errorFlags__;
                    size_t l = length();
                    if (pos > l) { r.__errorFlags__ |= err_out_of_range; return r; }
                    size_t count = l - pos;
                    if (len < count) count = len;
                    if (count > N) count = N;
                    memcpy(r.__c_str__, __c_str__ + pos, count);
                    r.__c_str__[count] = 0;
                    return r;
                }

                size_t find(const char *str, size_t pos = 0) const {
                    if (!str || pos > length()) return npos;
                    const char *p = strstr(__c_str__ + pos, str);
                    return p ? (size_t)(p - __c_str__) : npos;
                }
                size_t find(const Cstring& str, size_t pos = 0) const { return find(str.c_str(), pos); }

                size_t rfind(const char *str, size_t pos = 0) const {
                    if (!str || pos > length()) return npos;
                    const char *p = strstr(__c_str__ + pos, str);
                    const char *last = NULL;
                    while (p) { last = p; p = strstr(p + 1, str); }
                    return last ? (size_t)(last - __c_str__) : npos;
                }
                size_t rfind(const Cstring& str, size_t pos = 0) const { return rfind(str.c_str(), pos); }

                void erase(size_t pos = 0) {
                    size_t l = length();
                    if (pos > l) { __errorFlags__ |= err_out_of_range; return; }
                    __c_str__[pos] = 0;
                }

                Cstring substring(size_t from = 0, size_t to = npos) const {
                    size_t l = length();
                    if (to == npos || to > l) to = l;
                    if (from > l || to < from) {
                        Cstring r;
                        r.__errorFlags__ = __errorFlags__ | err_out_of_range;
                        return r;
                    }
                    return substr(from, to - from);
                }

                int indexOf(const char *str, size_t pos = 0) const {
                    size_t p = find(str, pos);
                    return p == npos ? -1 : (int) p;
                }
                int indexOf(const Cstring& str, size_t pos = 0) const { return indexOf(str.c_str(), pos); }
                int lastIndexOf(const char *str, size_t pos = 0) const {
                    size_t p = rfind(str, pos);
                    return p == npos ? -1 : (int) p;
                }
                int lastIndexOf(const Cstring& str, size_t pos = 0) const { return lastIndexOf(str.c_str(), pos); }

                bool startsWith(const char *str) const {
                    if (!str) return false;
                    return strncmp(__c_str__, str, strlen(str)) == 0;
                }

                bool endsWith(const char *str) const {
                    if (!str) return false;
                    size_t ls = strlen(str), lt = length();
                    return ls <= lt && strcmp(str, __c_str__ + lt - ls) == 0;
                }

                void remove(size_t pos = 0) { erase(pos); }
                void trim() { lTrim(); rTrim(); }

                void toupper() {
                    for (char *p = __c_str__; *p; ++p)
                        if (*p >= 'a' && *p <= 'z') *p = (char)(*p - ('a' - 'A'));
                }
                void tolower() {
                    for (char *p = __c_str__; *p; ++p)
                        if (*p >= 'A' && *p <= 'Z') *p = (char)(*p + ('a' - 'A'));
                }

                void lTrim() {
                    size_t i = 0;
                    while (__c_str__[i] == ' ') ++i;
                    if (i) memmove(__c_str__, __c_str__ + i, length() - i + 1);
                }
                void rTrim() {
                    size_t i = length();
                    while (i && __c_str__[i - 1] == ' ') --i;
                    __c_str__[i] = 0;
                }

                void rPad(size_t toLength, char withChar) {
                    if (toLength > N) { toLength = N; __errorFlags__ |= err_overflow; }
                    size_t l = length();
                    while (l < toLength) __c_str__[l++] = withChar;
                    __c_str__[l] = 0;
                }

                // Print Cstring to ostream
                friend ostream& operator << (ostream& os, const Cstring& s) {
                    return os << s.c_str();
                }

            private:
                void __formatFloat__(double number) {
                    #ifdef ARDUINO_ARCH_AVR
                        int16_t width = -((int) N + 1);
                        dtostrf(number, width, 2, __c_str__);
                    #else
                        snprintf(__c_str__, N + 2, "%f", number);
                    #endif
                    __finishWrite__();
                }

                template<typename T>
                Cstring& __appendNumber__(T number, const char *format) {
                    if (!(__errorFlags__ & err_overflow)) {
                        size_t l = length();
                        snprintf(__c_str__ + l, N + 2 - l, format, number);
                        __finishWrite__(true);
                    }
                    return *this;
                }

                Cstring& __appendFloat__(double number) {
                    if (!(__errorFlags__ & err_overflow)) {
                        size_t l = length();
                        #ifdef ARDUINO_ARCH_AVR
                            dtostrf(number, -((int) N + 1 - (int) l), 2, __c_str__ + l);
                        #else
                            snprintf(__c_str__ + l, N + 2 - l, "%f", number);
                        #endif
                        __finishWrite__(true);
                    }
                    return *this;
                }

        };


    };


#endif