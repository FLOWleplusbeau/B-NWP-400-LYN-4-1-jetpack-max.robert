// fix_char_traits.hpp
#ifndef FIX_CHAR_TRAITS_HPP
#define FIX_CHAR_TRAITS_HPP

#include <string>
#include <cstring>

namespace std {
    template<>
    struct char_traits<unsigned int> {
        typedef unsigned int char_type;
        typedef int int_type;
        typedef streamoff off_type;
        typedef streampos pos_type;
        typedef mbstate_t state_type;

        static void assign(char_type& c1, const char_type& c2) noexcept { c1 = c2; }
        static bool eq(const char_type& c1, const char_type& c2) noexcept { return c1 == c2; }
        static bool lt(const char_type& c1, const char_type& c2) noexcept { return c1 < c2; }
        static int compare(const char_type* s1, const char_type* s2, size_t n) {
            for (size_t i = 0; i < n; ++i) {
                if (lt(s1[i], s2[i])) return -1;
                if (lt(s2[i], s1[i])) return 1;
            }
            return 0;
        }
        static size_t length(const char_type* s) {
            size_t len = 0;
            while (!eq(s[len], char_type())) ++len;
            return len;
        }
        static const char_type* find(const char_type* s, size_t n, const char_type& a) {
            for (size_t i = 0; i < n; ++i)
                if (eq(s[i], a)) return &s[i];
            return nullptr;
        }
        static char_type* move(char_type* s1, const char_type* s2, size_t n) {
            if (n == 0) return s1;
            return (char_type*)memmove(s1, s2, n * sizeof(char_type));
        }
        static char_type* copy(char_type* s1, const char_type* s2, size_t n) {
            if (n == 0) return s1;
            return (char_type*)memcpy(s1, s2, n * sizeof(char_type));
        }
        static char_type* assign(char_type* s, size_t n, char_type a) {
            for (size_t i = 0; i < n; ++i) s[i] = a;
            return s;
        }
        static int_type not_eof(const int_type& c) noexcept { return eq_int_type(c, eof()) ? ~eof() : c; }
        static char_type to_char_type(const int_type& c) noexcept { return char_type(c); }
        static int_type to_int_type(const char_type& c) noexcept { return int_type(c); }
        static bool eq_int_type(const int_type& c1, const int_type& c2) noexcept { return c1 == c2; }
        static int_type eof() noexcept { return int_type(EOF); }
    };
}

#endif // FIX_CHAR_TRAITS_HPP
