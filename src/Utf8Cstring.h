/*
 * Lightweight STL
 *
 * Bojan Jurca with Copilot and Gemini, 2026
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Implementation of fixed-capacity UTF-8 aware lstd::Utf8Cstring (zero overhead, no vtable).
 */

#pragma once
#ifndef __UTF8_CSTRING_H__
    #define __UTF8_CSTRING_H__

    #include "Cstring.h"
    #include "Utf8char.h"

    namespace lstd {

        template<size_t N>
        struct Utf8Cstring : public Cstring<N> {

            using Base = Cstring<N>;
            using Base::__c_str__;
            using Base::__errorFlags__;

        protected:

            // Odreže morebiten nedokončan večbajtni UTF-8 znak na koncu niza
            void __trimIncompleteUtf8__() {
                if (!(__errorFlags__ & err_overflow)) return;

                size_t len = strlen(__c_str__);
                if (len == 0) return;

                // Poiščemo začetni (leading) bajt zadnjega UTF-8 znaka
                size_t i = len - 1;
                while (i > 0 && (static_cast<unsigned char>(__c_str__[i]) & 0xC0) == 0x80) {
                    --i;
                }

                unsigned char lead = static_cast<unsigned char>(__c_str__[i]);
                int expectedLen = utf8_iterator::length(lead);

                // Če je bajt neveljaven začetni bajt ali če v nizu ni vseh pričakovanih bajtov,
                // znak odrežemo na poziciji i
                if (expectedLen == 0 || (i + static_cast<size_t>(expectedLen) > len)) {
                    __c_str__[i] = '\0';
                }
            }

        public:

            // Let the lstd library know this class is trivially copyable
            using lstd_trivially_copyable __attribute__((unused)) = void;

            // --- Konstruktorji ---
            Utf8Cstring() = default;

            Utf8Cstring(const char *other) : Base(other) {
                __trimIncompleteUtf8__();
            }

            Utf8Cstring(const Utf8Cstring& other) = default;

            template<size_t M>
            Utf8Cstring(const Utf8Cstring<M>& other) : Base(other) {
                __trimIncompleteUtf8__();
            }

            template<size_t M>
            Utf8Cstring(const Cstring<M>& other) : Base(other) {
                __trimIncompleteUtf8__();
            }

            Utf8Cstring(char other) : Base(other) {
                if (static_cast<unsigned char>(other) >= 0x80) {
                    __c_str__[0] = '\0';
                    __errorFlags__ |= err_overflow;
                }
            }

            Utf8Cstring(int number)                : Base(number) {}
            Utf8Cstring(unsigned int number)       : Base(number) {}
            Utf8Cstring(long number)               : Base(number) {}
            Utf8Cstring(unsigned long number)      : Base(number) {}
            #ifndef ARDUINO_ARCH_AVR
                Utf8Cstring(long long number)          : Base(number) {}
                Utf8Cstring(unsigned long long number) : Base(number) {}
            #endif
            Utf8Cstring(float number)       : Base(number) {}
            Utf8Cstring(double number)      : Base(number) {}
            Utf8Cstring(long double number) : Base(number) {}

            #ifndef ARDUINO_ARCH_AVR
                Utf8Cstring(const struct tm& st) : Base(st) {
                    __trimIncompleteUtf8__();
                }
            #endif

            // --- Prireditveni operatorji (=) ---
            Utf8Cstring& operator=(const Utf8Cstring& other) = default;

            template<size_t M>
            Utf8Cstring& operator=(const Utf8Cstring<M>& other) {
                Base::operator=(other);
                __trimIncompleteUtf8__();
                return *this;
            }

            Utf8Cstring& operator=(const char *other) {
                Base::operator=(other);
                __trimIncompleteUtf8__();
                return *this;
            }

            template<size_t M>
            Utf8Cstring& operator=(const Cstring<M>& other) {
                Base::operator=(other);
                __trimIncompleteUtf8__();
                return *this;
            }

            Utf8Cstring& operator=(char other) {
                Base::operator=(other);
                if (static_cast<unsigned char>(other) >= 0x80) {
                    __c_str__[0] = '\0';
                    __errorFlags__ |= err_overflow;
                }
                return *this;
            }

            Utf8Cstring& operator=(int number)                { Base::operator=(number); return *this; }
            Utf8Cstring& operator=(unsigned int number)       { Base::operator=(number); return *this; }
            Utf8Cstring& operator=(long number)               { Base::operator=(number); return *this; }
            Utf8Cstring& operator=(unsigned long number)      { Base::operator=(number); return *this; }
            #ifndef ARDUINO_ARCH_AVR
                Utf8Cstring& operator=(long long number)          { Base::operator=(number); return *this; }
                Utf8Cstring& operator=(unsigned long long number) { Base::operator=(number); return *this; }
            #endif
            Utf8Cstring& operator=(float number)       { Base::operator=(number); return *this; }
            Utf8Cstring& operator=(double number)      { Base::operator=(number); return *this; }
            Utf8Cstring& operator=(long double number) { Base::operator=(number); return *this; }

            #ifndef ARDUINO_ARCH_AVR
                Utf8Cstring& operator=(const struct tm& st) {
                    Base::operator=(st);
                    __trimIncompleteUtf8__();
                    return *this;
                }
            #endif

            // --- Združevanje (+=) ---
            Utf8Cstring& operator+=(const char *other) {
                Base::operator+=(other);
                __trimIncompleteUtf8__();
                return *this;
            }

            Utf8Cstring& operator+=(const Utf8Cstring& other) {
                Base::operator+=(other);
                __trimIncompleteUtf8__();
                return *this;
            }

            template<size_t M>
            Utf8Cstring& operator+=(const Utf8Cstring<M>& other) {
                Base::operator+=(other);
                __trimIncompleteUtf8__();
                return *this;
            }

            template<size_t M>
            Utf8Cstring& operator+=(const Cstring<M>& other) {
                Base::operator+=(other);
                __trimIncompleteUtf8__();
                return *this;
            }

            Utf8Cstring& operator+=(char other) {
                if (static_cast<unsigned char>(other) >= 0x80) {
                    __errorFlags__ |= err_overflow;
                    return *this;
                }
                Base::operator+=(other);
                return *this;
            }

            Utf8Cstring& operator+=(int number)                { Base::operator+=(number); return *this; }
            Utf8Cstring& operator+=(unsigned int number)       { Base::operator+=(number); return *this; }
            Utf8Cstring& operator+=(long number)               { Base::operator+=(number); return *this; }
            Utf8Cstring& operator+=(unsigned long number)      { Base::operator+=(number); return *this; }
            #ifndef ARDUINO_ARCH_AVR
                Utf8Cstring& operator+=(long long number)          { Base::operator+=(number); return *this; }
                Utf8Cstring& operator+=(unsigned long long number) { Base::operator+=(number); return *this; }
            #endif
            Utf8Cstring& operator+=(float number)       { Base::operator+=(number); return *this; }
            Utf8Cstring& operator+=(double number)      { Base::operator+=(number); return *this; }
            Utf8Cstring& operator+=(long double number) { Base::operator+=(number); return *this; }

            #ifndef ARDUINO_ARCH_AVR
                Utf8Cstring& operator+=(const struct tm& st) {
                    Base::operator+=(st);
                    __trimIncompleteUtf8__();
                    return *this;
                }
            #endif

            // --- Operatorji (+) ---
            Utf8Cstring operator+(const char *other) const { Utf8Cstring tmp(*this); tmp += other; return tmp; }
            Utf8Cstring operator+(const Utf8Cstring& other) const { Utf8Cstring tmp(*this); tmp += other; return tmp; }
            Utf8Cstring operator+(char other) const { Utf8Cstring tmp(*this); tmp += other; return tmp; }

            template<size_t M>
            Utf8Cstring<N + M> operator+(const Utf8Cstring<M>& other) const {
                Utf8Cstring<N + M> tmp(*this);
                tmp += other;
                return tmp;
            }

            template<size_t M>
            Utf8Cstring<N + M> operator+(const Cstring<M>& other) const {
                Utf8Cstring<N + M> tmp(*this);
                tmp += other;
                return tmp;
            }

            friend Utf8Cstring operator+(const char *lhs, const Utf8Cstring& rhs) {
                Utf8Cstring tmp(lhs);
                tmp += rhs;
                return tmp;
            }

            friend Utf8Cstring operator+(char lhs, const Utf8Cstring& rhs) {
                Utf8Cstring tmp(lhs);
                tmp += rhs;
                return tmp;
            }

            // --- Count UTF-8 characters ---
            size_t characters() const {
                size_t count = 0;
                const char *p = __c_str__;
                while (*p) {
                    int step = utf8_iterator::length(static_cast<unsigned char>(*p));
                    if (step <= 0) {
                        ++p; // protection against damaged UTF-8 byte
                    } else {
                        p += step;
                    }
                    ++count;
                }
                return count;
            }

            // --- UTF-8 character iterator ---
            utf8_iterator begin() const { return utf8_iterator(__c_str__); }
            utf8_iterator end() const { return utf8_iterator(__c_str__ + Base::length()); }
        };

    } // namespace lstd

#endif