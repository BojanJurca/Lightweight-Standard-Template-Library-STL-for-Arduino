/*
 * Lightweight STL
 * Copyright(C) 2026 Bojan Jurca
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 *
 * istream for Arduino
 */


#ifndef __ISTREAM_H__
    #define __ISTREAM_H__


    #include <Arduino.h>



    #include <iostream_common.h>


    // ----- TUNNING PARAMETERS -----

    #define __CONSOLE_BUFFER_SIZE__ 64 // max 63 characters in internal buffer


    // ----- CODE -----


	namespace lstd {


        class istream {

            private:

                char buf [__CONSOLE_BUFFER_SIZE__];
                #ifdef __LOCALE_H__
                    locale __locale__;                          // ASCII by default
                #endif


            public:

                // istream >> char
                inline istream& operator >>(char& value) {
                    __checkIostreamInitialized__();

                    while (!Serial.available()) 
                        delay(10);
                    value = Serial.read();            
                    return *this;
                }

                // istream >> int
                inline istream& operator >>(int& value) {
                    __checkIostreamInitialized__();

                    buf [0] = 0;
                    int i = 0;
                    while (i < __CONSOLE_BUFFER_SIZE__ - 1) {
                        while (!Serial.available())
                            delay(10);
                        char c = Serial.read();
                        #ifndef __LOCALE_H__
                            if (c > ' ' && c <= '9' && c != '.') {
                                buf [i] = c;
                                buf [++ i] = 0;
                            } else {
                                value = atoi(buf);
                                break;
                            }
                        #else
                            if (c > ' ' && c <= '9' && c != __locale__.decimal_point()) {
                                buf [i] = c;
                                buf [++ i] = 0;
                            } else {
                                __unLocalizeSeparators__(buf);
                                value = atoi(buf);
                                break;
                            }                
                        #endif
                    }
                    return *this;
                } 

                // istream >> long
                inline istream& operator >>(long& value) {
                    __checkIostreamInitialized__();

                    buf [0] = 0;
                    int i = 0;
                    while (i < __CONSOLE_BUFFER_SIZE__ - 1) {
                        while (!Serial.available())
                            delay(10);
                        char c = Serial.read();
                        #ifndef __LOCALE_H__
                            if (c > ' ' && c <= '9' && c != '.') {
                                buf [i] = c;
                                buf [++ i] = 0;
                            } else {
                                value = atol(buf);
                                break;
                            }
                        #else
                            if (c > ' ' && c <= '9' && c != __locale__.decimal_point()) {
                                buf [i] = c;
                                buf [++ i] = 0;
                            } else {
                                __unLocalizeSeparators__(buf);
                                value = atol(buf);
                                break;
                            }                
                        #endif
                    }
                    return *this;
                } 

                // istream >> float
                istream& operator >>(float& value) {
                    __checkIostreamInitialized__();

                    buf [0] = 0;
                    int i = 0;
                    while (i < __CONSOLE_BUFFER_SIZE__ - 1) {
                        while (!Serial.available()) 
                            delay(10);
                        char c = Serial.read();
                        if (c > ' ') {
                            buf [i] = c;
                            buf [++ i] = 0;
                        } else {
                            __unLocalizeSeparators__(buf);
                            value = atof(buf);
                            break;
                        }
                    }
                    return *this;
                } 

                // istream >> double
                inline istream& operator >>(double& value) {
                    __checkIostreamInitialized__();

                    buf [0] = 0;
                    int i = 0;
                    while (i < __CONSOLE_BUFFER_SIZE__ - 1) {
                        while (!Serial.available()) 
                            delay(10);
                        char c = Serial.read();
                        if (c > ' ') {
                            buf [i] = c;
                            buf [++ i] = 0;
                        } else {
                            __unLocalizeSeparators__(buf);
                            value = atof(buf);
                            break;
                        }
                    }
                    return *this;
                } 

                // istream >> char * // warning, it doesn't chech buffer overflow
                inline istream& operator >>(char *value) {
                    __checkIostreamInitialized__();

                    buf [0] = 0;
                    int i = 0;
                    while (i < __CONSOLE_BUFFER_SIZE__ - 1) {
                        while (!Serial.available()) 
                            delay(10);
                        char c = Serial.read();
                        if (c > ' ') {
                            buf [i] = c;
                            buf [++ i] = 0;
                        } else {
                            strcpy(value, buf);
                            break;
                        }
                    }
                    return *this;
                }

                // istream >> any other class that has a constructor of type T(char *)
                template<typename T>
                inline istream& operator >>(T& value) {
                    __checkIostreamInitialized__();
                    
                    buf [0] = 0;
                    int i = 0;
                    while (i < __CONSOLE_BUFFER_SIZE__ - 1) {
                        while (!Serial.available()) 
                            delay(10);
                        char c = Serial.read();
                        if (c > ' ') {
                            buf [i] = c;
                            buf [++ i] = 0;
                        } else {
                            value = T(buf);
                            break;
                        }
                    }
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

                inline void __unLocalizeSeparators__(char *buf) {
                    #ifdef __LOCALE_H__
                        char thousandsSeparator = __locale__.thousands_sep();
                        char decimalSeparator = __locale__.decimal_point();
                    #else
                        char thousandsSeparator = ',';
                        char decimalSeparator = '.';
                    #endif

                    int i = 0; 
                    for (int j = 0; buf [j]; j++)
                        if (buf [j] == decimalSeparator)
                            buf [i ++] = '.';
                        else if (buf [j] != thousandsSeparator)
                            buf [i ++] = buf [j];
                    buf [i] = 0;
                }

        };

        // Create a working singleton instnces
        inline istream& __getCinInstance__() {
            static istream instance;
            return instance;
        }

        #if __cplusplus >= 201703L
            inline istream& cin = __getCinInstance__();
        #else
            static istream& cin = __getCinInstance__();
        #endif


    } // namespace lstd


#endif
