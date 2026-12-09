/*
 * Lightweight STL
 * Copyright (C) 2026 Bojan Jurca
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * sl_SI.UTF-8 locale
 *
 *
 * sl_SI.UTF-8 example:
 *
 *  The Slovenian alphabet is based on the Latin script, enriched with three additional letters: Č, Š, and Ž. In practice, 
 *  texts may also include standard English letters and characters from other former Yugoslav republics, notably Ć and Đ, 
 *  which are commonly encountered in names.
 *
 *  To ensure proper collation and character support, the full set of letters we aim to handle includes:
 *
 *              --------- 2 byte unicode characters -----------------
 *             | |   |                               |               |
 *       A B C Č Ć D Đ E F G H I J K L M N O P Q R S Š T U V W X Y Z Ž
 *             | |   |                               |               |
 *       a b c č ć d đ e f g h i j k l m n o p q r s š t u v w x y z ž
 *
 */


#pragma once
#ifndef __sl_SI_UTF_8_H__
  #define __sl_SI_UTF_8_H__


  #include "locale.h"
  #include "utf8char.h"
  #include "traits.h"


	namespace lstd {	


    // sl_SI_UTF_8_locale
    class sl_SI_UTF_8_locale : public locale_base {

      public:
 
        const char *name() const override { return "sl_SI.UTF-8"; }

        int strcoll(const char *s1, const char *s2) const override { return __strcoll__(s1, strlen(s1), s2, strlen(s2)); }

        template <typename T1, typename T2>
        int strcoll(const T1& s1, const T2& s2) const {
          size_t len1, len2;

          constexpr bool s1_is_String = is_same<T1, String>::value;
          if (s1_is_String)
            len1 = s1.length();
          else
            len1 = strlen(s1);

          constexpr bool s2_is_String = is_same<T2, String>::value;
          if (s2_is_String)
            len2 = s2.length();
          else
            len2 = strlen(s2);

          return __strcoll__(as_cstr(s1), len1, as_cstr(s2), s2, len2);
        }


        /*
        * sl_SI.UTF-8 is relatively simple: most characters are 1-byte ASCII,
        * with a small set of 2-byte characters whose uppercase forms also take
        * 2 bytes. This guarantees we will not exceed the already-allocated buffer.
        *
        * Please note that it remains the caller's responsibility to provide a buffer
        * large enough for the conversion otherwise additional memory allocations may also fail.
        */

        bool to_upper(char *s) const override { return to_upper(s, strlen(s)); }
        bool to_upper(String& s) const { return to_upper((char *) s.c_str(), s.length()); }

        bool to_lower(char *s) const override { return to_lower(s, strlen(s)); }
        bool to_lower(String& s) const { return to_lower((char *) s.c_str(), s.length()); }

        /*
        * Case folding for sl_SI.UTF-8.
        *
        * Slovenian does not define locale-specific case-folding rules that would
        * produce ambiguous results, so simple uppercasing is sufficient.

        * Please note that it remains the caller's responsibility to provide a buffer
        * large enough for the conversion.
        */

        bool fold_case(char *s) const override { return to_upper(s, strlen(s)); }
        bool fold_case(String& s) const { return to_upper((char *) s.c_str(), s.length()); }

        char decimal_point() const override { return ','; }
        char thousands_sep() const override { return '.'; }
        const char *date_format() const override { return "%d.%m.%Y"; }
        const char *time_format() const override { return "%H:%M:%S"; }
        const char *date_time_format() const override { return "%d.%m.%Y %H:%M:%S"; }

        const char* encoding() const { return "UTF-8"; }


    private:

        int charorder(const utf8char& u8c) const {
            // Expand spacing between ASCII codes by multiplying each code by 3,
            // allowing room to insert up to two additional characters between any pair (e.g., between 'C' and 'D').
            if ((unsigned char) *u8c.c_str < 0x80) // 1 byte UTF-8 character = ASCII character
                return  3 * *u8c.c_str;
            else // multi-byte UTF-8 character
                     if (u8c == utf8char ("Č")) return 3 * 'C' + 1;
                else if (u8c == utf8char ("č")) return 3 * 'c' + 1;
                else if (u8c == utf8char ("Ć")) return 3 * 'C' + 2;
                else if (u8c == utf8char ("ć")) return 3 * 'c' + 2;
                else if (u8c == utf8char ("Đ")) return 3 * 'D' + 1;
                else if (u8c == utf8char ("đ")) return 3 * 'd' + 1;
                else if (u8c == utf8char ("Š")) return 3 * 'S' + 1;
                else if (u8c == utf8char ("š")) return 3 * 's' + 1;
                else if (u8c == utf8char ("Ž")) return 3 * 'Z' + 1;
                else if (u8c == utf8char ("ž")) return 3 * 'z' + 1;
            return 3 * *u8c.c_str; // unhandeled UTF-8 character
        }

        int __strcoll__(const char *s1, size_t len1, const char *s2, size_t len2) const {
          utf8_iterator it1 (s1);
          utf8_iterator end1 = utf8_iterator(s1 + len1);
          utf8_iterator it2 (s2);
          utf8_iterator end2 = utf8_iterator(s2 + len2);

          while (it1 <= end1 && it2 <= end2) { // please note that this includes the ending 0
            if (charorder (*it1) < charorder(*it2)) 
              return -1; // s1 < s2
            if (charorder(*it1) > charorder (*it2))
                return 1; // s1 > s2
            ++it1;
            ++it2;
          }

          return 0; // s1 == s2
        }


        bool to_upper(char *s, size_t len) const {
          utf8_iterator end = utf8_iterator(s + len);
          for (utf8_iterator it(s) /* begin */; it < end; ++it) {
            if ((unsigned char) *(it.get ()) < 0x80) { // 1 byte UTF-8 character = ASCII character
              if (*(it.get ()) >= 'a' && *(it.get ()) <= 'z')
                *(it.get ()) = (*(it.get ()) - ('a' - 'A'));
            } else { // multi-byte UTF-8 character
              // please note that the substitution like this works only when upper case letters occupy the same number of bytes as lower case letters
              if (*it == "č")
                it.set("Č");
              else if (*it == "ć")
                it.set("Ć");
              else if (*it == "đ")
                it.set("Đ");
              else if (*it == "š")
                it.set("Š");
              else if (*it == "ž")
                it.set("Ž");
            }
          }
          return true;
        }

        bool to_lower(char *s, size_t len) const {
          utf8_iterator end = utf8_iterator(s + len);
          for (utf8_iterator it(s) /* begin */; it < end; ++it) {
            if ((unsigned char) *(it.get ()) < 0x80) { // 1 byte UTF-8 character = ASCII character
              if (*(it.get ()) >= 'A' && *(it.get ()) <= 'Z')
                *(it.get ()) = (*(it.get ()) + ('a' - 'A'));
            } else { // multi-byte UTF-8 character
              // please note that the substitution like this works only when lower case letters occupy the same number of bytes as upper case letters
              if (*it == "Č")
                it.set("č");
              else if (*it == "Ć")
                it.set("ć");
              else if (*it == "Đ")
                it.set("đ");
              else if (*it == "Š")
                it.set("š");
              else if (*it == "Ž")
                it.set("ž");
            }
          }
          return true;
        }

    };


    // create sl_SI_UTF-8 locale instance
    inline sl_SI_UTF_8_locale& __sl_SI_UTF_8_locale__() {
        static sl_SI_UTF_8_locale loc;
        return loc;
    }

    // register sl_SI_UTF-8 locale instance

    #if __cplusplus >= 201703L
      inline bool __locale_sl_SI_UTF_8_registred__ = addlocale(&__sl_SI_UTF_8_locale__());
    #else
      static bool __locale_sl_SI_UTF_8_registred__ = addlocale(&__sl_SI_UTF_8_locale__());
    #endif


  };


#endif