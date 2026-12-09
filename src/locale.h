/*
 * Lightweight STL
 * Copyright (C) 2026 Bojan Jurca
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 * Exception-free implementation of locale
 */


#pragma once
#ifndef __LOCALE_H__
    #define __LOCALE_H__

	#ifdef __ISTREAM_H__
		#pragma message("Please include locale.h prior to including istream.h")
	#endif

	#ifdef __OSTREAM_H__
		#pragma message("Please include locale.h prior to including ostream.h")
	#endif


	namespace lstd {	


        // base locale class
        class locale_base {
            public:
    
                locale_base *nextLocale = nullptr;

                virtual ~locale_base() {}

                virtual const char* name() const { return "ASCII"; }

                // lc_collate
                virtual int strcoll(const char *s1, const char *s2) const { return strcmp(s1, s2); }
                virtual bool operator()(const char *s1, const char *s2) const { return strcoll(s1, s2) < 0; }

                // lc_ctype
                virtual bool to_upper(char *s) const {
                    while (*s) {
                        if (*s >= 'a' && *s <= 'z')
                            *s -= ('a' - 'A');
                        ++s;
                    }
                    return true;
                }

                virtual bool to_lower(char *s) const {
                    while (*s) {
                        if (*s >= 'A' && *s <= 'Z')
                            *s += ('a' - 'A');
                        ++s;
                    }
                    return true;
                }

                virtual bool fold_case(char *s) const {
                    return to_upper(s);
                }

                // lc_numeric
                virtual char decimal_point() const { return '.'; }
                virtual char thousands_sep() const { return ','; }

                // lc_time
                virtual const char *date_format() const { return "%Y/%m/%d"; }
                virtual const char *time_format() const { return "%r"; }
                virtual const char *date_time_format() const { return "%Y/%m/%d %r"; }

                // encoding
                virtual const char *encoding() const { return "ASCII"; }

            protected:
                static const char* as_cstr(const char* s) { return s ? s : ""; }
                static const char* as_cstr(const String& s) { return s.c_str(); }

        };

        // ASCII locale
        class ascii_locale : public locale_base {

            public: 

                int strcoll(const char *s1, const char *s2) const override { return locale_base::strcoll(s1, s2); }
                template <typename T1, typename T2>
                int strcoll(const T1& s1, const T2& s2) const { return locale_base::strcoll(as_cstr(s1), as_cstr(s2)); }
                bool operator()(const char *s1, const char *s2) const override { return locale_base::strcoll(s1, s2) < 0; }
                template <typename T1, typename T2>
                bool operator()(const T1& s1, const T2& s2) const { return locale_base::strcoll(as_cstr(s1), as_cstr(s2)); }

                bool to_upper(char *s) const override { return locale_base::to_upper(s); }
                bool to_upper(String& s) const { return locale_base::to_upper((char *) s.c_str()); }

                bool to_lower(char *s) const override { return locale_base::to_lower(s); }
                bool to_lower(String& s) const { return locale_base::to_lower((char *) s.c_str()); }

                bool fold_case(char *s) const override { return locale_base::fold_case(s); }
                bool fold_case(String& s) const { return locale_base::fold_case((char *) s.c_str()); }
        };

        // US locale
        class en_US_UTF_8_locale : public locale_base {
            public:

                const char *name() const override { return "en_US.UTF-8"; }

                int strcoll(const char *s1, const char *s2) const override { return locale_base::strcoll(s1, s2); }
                template <typename T1, typename T2>
                int strcoll(const T1& s1, const T2& s2) const { return locale_base::strcoll(as_cstr(s1), as_cstr(s2)); }
                bool operator()(const char *s1, const char *s2) const override { return locale_base::strcoll(s1, s2) < 0; }
                template <typename T1, typename T2>
                bool operator()(const T1& s1, const T2& s2) const { return locale_base::strcoll(as_cstr(s1), as_cstr(s2)); }

                bool to_upper(char *s) const override { return locale_base::to_upper(s); }
                bool to_upper(String& s) const { return locale_base::to_upper((char *) s.c_str()); }

                bool to_lower(char *s) const override { return locale_base::to_lower(s); }
                bool to_lower(String& s) const { return locale_base::to_lower((char *) s.c_str()); }

                bool fold_case(char *s) const override { return locale_base::fold_case(s); }
                bool fold_case(String& s) const { return locale_base::fold_case((char *) s.c_str()); }

                const char *encoding() const { return "UTF-8"; }
        };

        // en_150 locale
        class en_150_UTF_8_locale : public locale_base {
            public:

                const char *name() const override { return "en_150.UTF-8";}

                int strcoll(const char *s1, const char *s2) const override { return locale_base::strcoll(s1, s2); }
                template <typename T1, typename T2>
                int strcoll(const T1& s1, const T2& s2) const { return locale_base::strcoll(as_cstr(s1), as_cstr(s2)); }
                bool operator()(const char *s1, const char *s2) const override { return locale_base::strcoll(s1, s2) < 0; }
                template <typename T1, typename T2>
                bool operator()(const T1& s1, const T2& s2) const { return locale_base::strcoll(as_cstr(s1), as_cstr(s2)); }

                bool to_upper(char *s) const override { return locale_base::to_upper(s); }
                bool to_upper(String& s) const { return locale_base::to_upper((char *) s.c_str()); }

                bool to_lower(char *s) const override { return locale_base::to_lower(s); }
                bool to_lower(String& s) const { return locale_base::to_lower((char *) s.c_str()); }

                bool fold_case(char *s) const override { return locale_base::fold_case(s); }
                bool fold_case(String& s) const { return locale_base::fold_case((char *) s.c_str()); }

                char decimal_point() const override { return ','; }
                char thousands_sep() const override { return '.'; }
                const char *date_format() const override { return "%d/%m/%Y"; }
                const char *time_format() const override { return "%H:%M:%S"; }
                const char *date_time_format() const override { return "%d/%m/%Y %H:%M:%S"; }
        };

        // locale registry
        inline ascii_locale& __ascii_locale__() {
            static ascii_locale loc;
            return loc;
        }

        inline bool addlocale(locale_base *loc) {
            if (loc == nullptr)
                return false;

            locale_base *p = &__ascii_locale__();
            while (p->nextLocale) {
                if (!strcmp(p->name(), loc->name()))
                    return false;
                p = p->nextLocale;
            }
            p->nextLocale = loc;

            return true;
        }

        inline locale_base* findlocale(const char *name) {
            locale_base *p = &__ascii_locale__();
            while (p) {
                if (!strcmp(p->name(), name))
                    return p;
                p = p->nextLocale;
            }
            return nullptr;
        }

        inline en_US_UTF_8_locale& __en_US_UTF_8_locale__() {
            static en_US_UTF_8_locale loc;
            return loc;
        }
        
        #if __cplusplus >= 201703L
            inline bool __locale_en_US_registered__ = addlocale(&__en_US_UTF_8_locale__());
        #else
            static bool __locale_en_US_registered__ = addlocale(&__en_US_UTF_8_locale__());
        #endif


        inline en_150_UTF_8_locale& __en_150_UTF_8_locale__() {
            static en_150_UTF_8_locale loc;
            return loc;
        }

        #if __cplusplus >= 201703L
            inline bool __locale_en_150_registered__ = addlocale(&__en_150_UTF_8_locale__());
        #else
            static bool __locale_en_150_registered__ = addlocale(&__en_150_UTF_8_locale__());
        #endif


       // locale class
        class locale : public locale_base {

                locale_base *__impl__ = nullptr;

                // Helper: if __impl__ is not set yet return __ascii_locale__
                inline locale_base* __get__() const noexcept {
                    return __impl__ ? __impl__ : &__ascii_locale__();
                }

            public:

                locale() noexcept : __impl__(global().__impl__) {}

                locale(const char *name) noexcept {
                    __impl__ = findlocale(name);
                    if (!__impl__)
                        __impl__ = &__ascii_locale__();
                }

                locale(const locale& other) noexcept : __impl__(other.__impl__) {}
                locale& operator=(const locale& other) noexcept {
                    if (this != &other)
                        __impl__ = other.__impl__;
                    return *this;
                }

                const char *name() const override { return __get__()->name(); }

                int strcoll(const char *s1, const char *s2) const override { return __get__()->strcoll(s1, s2); }
                template <typename T1, typename T2>
                int strcoll(const T1& s1, const T2& s2) const { return __get__()->strcoll(as_cstr(s1), as_cstr(s2)); }
                bool operator()(const char *s1, const char *s2) const override { return __get__()->strcoll(s1, s2) < 0; }
                template <typename T1, typename T2>
                bool operator()(const T1& s1, const T2& s2) const { return __get__()->strcoll(as_cstr(s1), as_cstr(s2)) < 0; }

                bool to_upper(char *s) const override { return __get__()->to_upper(s); }
                bool to_upper(String& s) const { return __get__()->to_upper((char *) s.c_str()); }

                bool to_lower(char *s) const override { return __get__()->to_lower(s); }
                bool to_lower(String& s) const { return __get__()->to_lower((char *) s.c_str()); }

                bool fold_case(char *s) const override { return __get__()->fold_case(s); }
                bool fold_case(String& s) const { return __get__()->fold_case((char *) s.c_str()); }

                char decimal_point() const override { return __get__()->decimal_point(); }
                char thousands_sep() const override { return __get__()->thousands_sep(); }
                const char *date_format() const override { return __get__()->date_format(); }
                const char *time_format() const override { return __get__()->time_format(); }
                const char *date_time_format() const override { return __get__()->date_time_format(); }
                const char *encoding() const override { return __get__()->encoding(); }

                // global locale
                static locale& global() noexcept {
                    static locale global_loc(&__ascii_locale__());
                    return global_loc;
                }

            private:
                explicit locale(locale_base *impl) noexcept : __impl__(impl) {}
        };

    }

#endif
