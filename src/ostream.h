/*
 * Lightweight STL
 * Copyright(C) 2026 Bojan Jurca
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 *
 * ostream for Arduino
 */


#ifndef __OSTREAM_H__
    #define __OSTREAM_H__


    #include <Arduino.h>


    #include "iostream_common.h"
    #include "Utf8char.h"


    // ----- CODE -----


	namespace lstd {
            

        // ostream
        constexpr const char *endl = "\r\n";

        enum ostreamManipulator {
            precision0 = 0,
            precision1 = 1,
            precision2 = 2,
            precision3 = 3,
            precision4 = 4,
            precision5 = 5,
            precision6 = 6,
            precision7 = 7,
            precision8 = 8,
            precision9 = 9,
            precision10 = 10,
            precision11 = 11,
            precision12 = 12,
            precision13 = 13,
            precision14 = 14,
            precision15 = 15,
            precision16 = 16,
            precision17 = 17,
            precision18 = 18,
            precision19 = 19,
            showpoint,
            noshowpoint,
            defaultfloat,
            hexfloat,
            // scientific, not(yet) supported
            fixed
        };

        #define setprecision(x)((ostreamManipulator) x)

        class ostream {

            private:

                bool __showpoint__ = false;                     // not set by default
                ostreamManipulator __fpOutput__ = defaultfloat; // by default
                int __precision__ = 6;                          // default precision
                char __floatFormat__[6] = "%.6f";              // for default precision
                char __doubleFormat__[7] = "%.6lf";            // for default precision
                char __longDoubleFormat__[7] = "%.6Lf";        // for default precision
                #ifdef __LOCALE_H__
                    locale __locale__;                          // ASCII by default
                #endif

            public:

                inline ostream& operator <<(const char* value) __attribute__((noinline)) {
                    __checkIostreamInitialized__();

                    Serial.print(value);
                    return *this;
                }

                template<size_t N>
                inline ostream& operator <<(const char(&value)[N]) {
                    return *this << static_cast<const char *>(value);
                }

                #ifdef _IPAddress_h
                    inline ostream& operator <<(const IPAddress& ip) {
                        __checkIostreamInitialized__();

                        Serial.print(ip[0]);
                        Serial.print('.');
                        Serial.print(ip[1]);
                        Serial.print('.');
                        Serial.print(ip[2]);
                        Serial.print('.');
                        Serial.print(ip[3]);
                        return *this;
                    }
                #endif

                template<typename T>
                inline ostream& operator <<(const T& value) {
                    __checkIostreamInitialized__();

                    Serial.print(value);            
                    return *this;
                }


                #ifdef __LOCALE_H__
                    locale imbue(const locale& new_loc) {
                        locale old_loc = __locale__;
                        __locale__ = new_loc;
                        return old_loc;
                    }

                    locale getloc() const { return __locale__; }            
                #endif


            private:

                inline void __showPointPrintInt__(char *buf, int len) {
                    __checkIostreamInitialized__();

                    int m =(len + 2) % 3;
                    for (int i = 0; i < len; ++i) {
                        Serial.print(buf[i]);
                        // print separator every 3 characters
                        if (i % 3 == m && i < len - 1) {
                            #ifdef __LOCALE_H__
                                Serial.print(__locale__.thousands_sep());
                            #else
                                Serial.print(',');
                            #endif
                        }
                    }
                }

                inline void __showPointPrintFloat__(char *buf) {
                    __checkIostreamInitialized__();

                    for (int i = 0;; i++) {
                        switch(buf[i]) {
                            case '.':   // decimal separator reached
                                        __showPointPrintInt__(buf, i);
                                        #ifdef __LOCALE_H__
                                            Serial.print(__locale__.decimal_point());
                                        #else
                                            Serial.print('.');
                                        #endif
                                        Serial.print(&buf[i + 1]);
                                        return;
                            case 0:     // end of string reached, decimal separator was not present
                                        __showPointPrintInt__(buf, i);
                                        return;
                        }
                    }
                }

                #ifdef __LOCALE_H__
                    inline void __localizeSeparators__(char *buf) {
                        for (int i = 0; buf[i]; i++) {
                            switch(buf[i]) {
                                case '.':   // decimal separator
                                            buf[i] = __locale__.decimal_point();
                                            break;
                                case ',':   // thousands separator
                                            buf[i] = __locale__.thousands_sep();
                                            break;
                            }
                        }
                    }
                #endif

                #ifdef ARDUINO_ARCH_AVR
                    inline void __printHexFloat__(float value) {
                        __checkIostreamInitialized__();

                        union { float f; uint32_t u; } data;
                        data.f = value;
                        uint32_t bits = data.u;

                        uint32_t sign = bits >> 31;
                        uint32_t exp  =(bits >> 23) & 0xFF;
                        uint32_t frac = bits & 0x7FFFFF;

                        // handle special cases first
                        if (exp == 0xFF) {
                            if (frac == 0)
                                Serial.print( sign ? "-inf" : "inf" );
                            else
                                Serial.print("nan");
                            return;
                        } else if (exp == 0 && frac == 0) {
                            Serial.print( sign ? "-0x0p+0" : "0x0p+0" );
                            return;
                        }

                        char buf[40];
                        int pos = 0;

                        if (sign) Serial.print("-0x"); else Serial.print("0x");

                        int e;
                        uint32_t mant24;

                        if (exp == 0) {
                            // subnormal: value = frac/2^23 * 2^-126
                            // normalize: raise leading bit
                            int shift = 0;
                            uint32_t tmp = frac;
                            while ((tmp & 0x800000) == 0) { tmp <<= 1; shift++; }
                            mant24 = tmp;            // now there is 1 in bit 23
                            e = -126 - shift;
                        } else {
                            mant24 =(1lu << 23) | frac;
                            e =(int) exp - 127;
                        }

                        // fraction(23 bits)
                        uint32_t frac23 = mant24 & 0x7FFFFF;
                        char fracbuf[7];
                        fracbuf[0] = "0123456789abcdef"[(frac23 >> 19) & 0xF];
                        fracbuf[1] = "0123456789abcdef"[(frac23 >> 15) & 0xF];
                        fracbuf[2] = "0123456789abcdef"[(frac23 >> 11) & 0xF];
                        fracbuf[3] = "0123456789abcdef"[(frac23 >>  7) & 0xF];
                        fracbuf[4] = "0123456789abcdef"[(frac23 >>  3) & 0xF];
                        fracbuf[5] = "0123456789abcdef"[((frac23 & 0x7) << 1) & 0xF];
                        fracbuf[6] = '\0';

                        // remove trailing '0'
                        int last = 5;
                        while (last >= 0 && fracbuf[last] == '0') {
                            fracbuf[last] = '\0';
                            last--;
                        }

                        // leading part: always '1', dotonly if fraction is not empty
                        Serial.print('1');
                        if (fracbuf[0] != '\0') {
                            Serial.print('.');
                            Serial.print(fracbuf);
                        }
                        Serial.print('p');
                        if (e >= 0) Serial.print('+');
                        char eb[12];
                        int elen = snprintf(eb, sizeof(eb), "%d", e);
                        for (int i = 0; i < elen; ++i) Serial.print(eb[i]);

                        buf[pos] = '\0';
                        Serial.print(buf);
                    }
                #endif
        };


        // explicit ostream class specializations for manipulators

        template<>
        inline ostream& ostream::operator << <ostreamManipulator>(const enum ostreamManipulator& manipulator) {
            switch(manipulator) {
                case showpoint:
                                    __showpoint__ = true;
                                    break;
                case noshowpoint:
                                    __showpoint__ = false;
                                    break;
                case fixed:         
                case defaultfloat:
                case hexfloat:  
                                    __fpOutput__ = manipulator;
                                    break;
                default:            // setprecision 0 - 19
                                    if (manipulator >= 0 && manipulator <= 19) {
                                        __precision__ =(int) manipulator - precision0;
                                        sprintf(__floatFormat__, "%%.%if", __precision__);
                                        sprintf(__doubleFormat__, "%%.%ilf", __precision__);
                                        sprintf(__longDoubleFormat__, "%%.%iLf", __precision__);
                                    }
                                    break;
            }
            return *this;
        }

        // explicit ostream class specializations for integer data types

        template<>
        inline ostream& ostream::operator << <int16_t>(const int16_t& value) {
            __checkIostreamInitialized__();

            if (__showpoint__) {
                char buf[7]; // max: -32768, min: 32767
                __showPointPrintInt__(buf, sprintf(buf, "%i", value));
            } else {
                Serial.print(value);
            }
            return *this;
        }

        template<>
        inline ostream& ostream::operator << <uint16_t>(const uint16_t& value) {
            __checkIostreamInitialized__();

            if (__showpoint__) {
                char buf[6]; // max: 65535
                __showPointPrintInt__(buf, sprintf(buf, "%u", value));
            } else {
                Serial.print(value);
            }
            return *this;
        }

        template<>
        inline ostream& ostream::operator << <int32_t>(const int32_t& value) {
            __checkIostreamInitialized__();

            if (__showpoint__) {
                char buf[12]; // min: -2147483648, max: 2147483647
                __showPointPrintInt__(buf, sprintf(buf, "%li",(long int) value));
            } else {
                Serial.print(value);
            }
            return *this;
        }

        template<>
        inline ostream& ostream::operator << <uint32_t>(const uint32_t& value) {
            __checkIostreamInitialized__();

            if (__showpoint__) {
                char buf[11]; // max: 4294967295
                __showPointPrintInt__(buf, sprintf(buf, "%lu",(unsigned long) value));
            } else {
                Serial.print(value);
            }
            return *this;
        }

        #ifdef ARDUINO_ARCH_AVR
            template<>
            inline ostream& ostream::operator << <uint64_t>(const uint64_t& value) {
                __checkIostreamInitialized__();

                if (value == 0) {
                    Serial.print('0');
                    return *this;
                }

                uint64_t val = value;
                char buf[21]; // max: 18446744073709551615
                int i = 20;
                buf[i --] = 0;
                while (val > 0) {
                    buf[i--] = '0' +(val % 10);
                    val /= 10;
                }
                if (__showpoint__)
                    __showPointPrintInt__(&buf[i + 1], 20 - i - 1);
                else
                    Serial.print(&buf[i + 1]);

                return *this;
            }

            template<>
            inline ostream& ostream::operator << <int64_t>(const int64_t& value) {
                __checkIostreamInitialized__();

                if (value < 0) {
                    Serial.print('-');
                    ostream::operator << <uint64_t>((uint64_t)(-(value + 1)) + 1); // convert to uint64_t(considering possible overflow)
                } else {
                    ostream::operator << <uint64_t>((uint64_t) value);
                }
                return *this;
            }
        #else
            template<>
            inline ostream& ostream::operator << <int64_t>(const int64_t& value) {
                __checkIostreamInitialized__();

                if (__showpoint__) {
                    char buf[21]; // min: -9223372036854775808, max: 9223372036854775807
                    __showPointPrintInt__(buf, sprintf(buf, "%lli", value));
                } else {
                    Serial.print(value);
                }
                return *this;
            }

            template<>
            inline ostream& ostream::operator << <uint64_t>(const uint64_t& value) {
                __checkIostreamInitialized__();

                if (__showpoint__) {
                    char buf[21]; // max: 18446744073709551615
                    __showPointPrintInt__(buf, sprintf(buf, "%llu", value));
                } else {
                    Serial.print(value);
                }
                return *this;
            }
        #endif

        // explicit ostream class specializations for floats and doubles

        template<>
        inline ostream& ostream::operator << <float>(const float& value) {
            __checkIostreamInitialized__();

            char buf[61]; // min: -3.4028235×10^38, max 60 characters(considering max precision = 19)
            switch(__fpOutput__) {
                case defaultfloat:
                                    #ifdef ARDUINO_ARCH_AVR
                                        dtostrf(value, 0, 2, buf); // default AVR format
                                    #else
                                        sprintf(buf, "%f", value);                                    
                                    #endif
                                    #ifdef __LOCALE_H__
                                        __localizeSeparators__(buf);
                                    #endif
                                    Serial.print(buf);
                                    return *this;
                case fixed:
                                    #ifdef ARDUINO_ARCH_AVR
                                        dtostrf(value, 1, __precision__, buf);
                                    #else
                                        snprintf(buf, sizeof(buf), __floatFormat__, value);
                                    #endif
                                    if (__showpoint__) {
                                        __showPointPrintFloat__(buf); // takes care of __LOCALE_H__ as well
                                    } else {
                                        #ifdef __LOCALE_H__
                                            __localizeSeparators__(buf);
                                        #endif
                                        Serial.print(buf);
                                    }
                                    return *this;
                case hexfloat:
                                    #ifdef ARDUINO_ARCH_AVR
                                        __printHexFloat__(value);
                                    #else
                                        sprintf(buf, "%a", value); 
                                        // no localization for hexfloat
                                        Serial.print(buf);
                                    #endif
                                    return *this;
                default:            
                                    break;
            }
            return *this;
        }

        template<>
        inline ostream& ostream::operator << <double>(const double& value) {
            __checkIostreamInitialized__();

            const int bufSize =(sizeof(double) == 4 /* only 4 bytes on AVR boards */) ? 61 : 331; // min: -1.7976931348623157×10^308 -> max cca 4932 characters(considering max precision = 19)
            char buf[bufSize];
            switch(__fpOutput__) {
                case defaultfloat:
                                    #ifdef ARDUINO_ARCH_AVR
                                        dtostrf(value, 0, 2, buf); // default AVR format
                                    #else
                                        sprintf(buf, "%lf", value);                                    
                                    #endif
                                    #ifdef __LOCALE_H__
                                        __localizeSeparators__(buf);
                                    #endif
                                    Serial.print(buf);
                                    return *this;
                case fixed:
                                    #ifdef ARDUINO_ARCH_AVR
                                        dtostrf(value, 1, __precision__, buf);
                                    #else
                                        snprintf(buf, sizeof(buf), __doubleFormat__, value);
                                    #endif
                                    if (__showpoint__) {
                                        __showPointPrintFloat__(buf); // takes care of __LOCALE_H__ as well
                                    } else {
                                        #ifdef __LOCALE_H__
                                            __localizeSeparators__(buf);
                                        #endif
                                        Serial.print(buf);
                                    }
                                    return *this;
                case hexfloat:
                                    #ifdef ARDUINO_ARCH_AVR
                                        __printHexFloat__(value);
                                    #else
                                        sprintf(buf, "%a", value); 
                                        // no localization for hexfloat
                                        Serial.print(buf);
                                    #endif
                                    return *this;
                default:
                                    break;
            }
            return *this;
        }
    
        template<>
        inline ostream& ostream::operator << <long double>(const long double& value) {
            __checkIostreamInitialized__();

            const int bufSize =(sizeof(long double) == 4 /* only 4 bytes on AVR boards */) ? 61 : 331; // min: -1.7976931348623157×10^308 -> max 331 characters(considering max precision = 19)
            char buf[bufSize];
            switch(__fpOutput__) {
                case defaultfloat:
                                    #ifdef ARDUINO_ARCH_AVR
                                        dtostrf(value, 0, 2, buf); // default AVR format
                                    #else
                                        sprintf(buf, "%Lf", value);                                    
                                    #endif
                                    #ifdef __LOCALE_H__
                                        __localizeSeparators__(buf);
                                    #endif
                                    Serial.print(buf);
                                    return *this;
                case fixed:
                                    #ifdef ARDUINO_ARCH_AVR
                                        dtostrf(value, 1, __precision__, buf);
                                    #else
                                        snprintf(buf, sizeof(buf), __longDoubleFormat__, value);
                                    #endif
                                    if (__showpoint__) {
                                        __showPointPrintFloat__(buf); // takes care of __LOCALE_H__ as well
                                    } else {
                                        #ifdef __LOCALE_H__
                                            __localizeSeparators__(buf);
                                        #endif
                                        Serial.print(buf);
                                    }
                                    return *this;
                case hexfloat:
                                    #ifdef ARDUINO_ARCH_AVR
                                        __printHexFloat__(value);
                                    #else
                                        sprintf(buf, "%La", value); 
                                        // no localization for hexfloat
                                        Serial.print(buf);
                                    #endif
                                    return *this;
                default:
                                    break;
            }
            return *this;
        }

        // explicit ostream class specialization for time_t and struct tm
        #ifndef ARDUINO_ARCH_AVR 
            template<>
            inline ostream& ostream::operator << <struct tm>(const struct tm& value) {
                __checkIostreamInitialized__();

                char buf[80];
                #ifndef __LOCALE_H__
                    strftime(buf, sizeof(buf), "%Y/%m/%d %T", &value);
                #else
                    strftime(buf, sizeof(buf), __locale__.date_time_format(), &value);
                #endif
                Serial.print(buf);            
                return *this;
            }
        #endif

        // explicit ostream class specialization for uth8char
        template<>
        inline ostream& ostream::operator<<(const Utf8char& value) {
            __checkIostreamInitialized__();

            Utf8char u8 = value;

            char c = u8.c_str[0] = value.c_str[0];
            if ((c & 0x80) == 0) { // 1-byte character
                u8.c_str[1] = 0;
            } else if ((c & 0xE0) == 0xC0) { // 2-byte character
                u8.c_str[1] = value.c_str[1];
                u8.c_str[2] = 0;
            } else if ((c & 0xF0) == 0xE0) { // 3-byte character
                u8.c_str[1] = value.c_str[1];
                u8.c_str[2] = value.c_str[2];
                u8.c_str[3] = 0;
            } else if ((c & 0xF8) == 0xF0) { // 4-byte character
                u8.c_str[1] = value.c_str[1];
                u8.c_str[2] = value.c_str[2];
                u8.c_str[3] = value.c_str[3];
                u8.c_str[4] = 0;
            } else { // invalid UTF-8 character
                u8.c_str[1] = 0; 
            }

            Serial.print(u8.c_str);
            return *this;
        }

        // Create a working singleton instances
        inline ostream& __getCoutInstance__() {
            static ostream instance;
            return instance;
        }

        #if __cplusplus >= 201703L
            inline ostream& cout = __getCoutInstance__();
        #else
            static ostream& cout = __getCoutInstance__();
        #endif


    } // namespace lstd


#endif
