// Matches the text typed into a song setting against the library. See song_match.h.
//
// No game or recomp headers here, so it can be compiled and tested on its own.
#include "song_match.h"

static char fold(char c) {
    if (c >= 'A' && c <= 'Z') {
        return (char)(c + ('a' - 'A'));
    }
    return c == '_' ? ' ' : c;
}

static unsigned int length(const char *s) {
    unsigned int n = 0;
    while (s[n] != '\0') {
        n++;
    }
    return n;
}

static int equal(const char *a, const char *b, unsigned int n) {
    unsigned int i;
    for (i = 0; i < n; i++) {
        if (fold(a[i]) != fold(b[i])) {
            return 0;
        }
    }
    return 1;
}

// Length without a trailing ".seq"
static unsigned int stem_length(const char *s, unsigned int n) {
    return (n >= 4 && equal(s + n - 4, ".seq", 4)) ? n - 4 : n;
}

// 1-based number, or 0 if the text isn't a number in 1..max
static unsigned int parse_number(const char *s, unsigned int n, unsigned int max) {
    unsigned int value = 0;
    unsigned int i;
    for (i = 0; i < n; i++) {
        if (s[i] < '0' || s[i] > '9') {
            return 0;
        }
        value = value * 10 + (unsigned int)(s[i] - '0');
        if (value > max) {
            return 0;
        }
    }
    return value;
}

int song_match(const char *query, const char *const *names, unsigned int count) {

    unsigned int len;
    unsigned int number;
    unsigned int i;
    unsigned int pos;

    if (query == 0) {
        return SONG_MATCH_DEFAULT;
    }

    while (*query == ' ') {
        query++;
    }

    len = length(query);

    while (len > 0 && query[len - 1] == ' ') {
        len--;
    }

    if (len == 0 || (len == 7 && equal(query, "default", 7))) {
        return SONG_MATCH_DEFAULT;
    }

    len = stem_length(query, len);

    if (len == 0) {
        return SONG_MATCH_NOT_FOUND;
    }

    for (i = 0; i < count; i++) {
        if (names[i] != 0 && stem_length(names[i], length(names[i])) == len && equal(names[i], query, len)) {
            return (int)i;
        }
    }

    number = parse_number(query, len, count);

    if (number != 0 && names[number - 1] != 0) {
        return (int)(number - 1);
    }

    for (i = 0; i < count; i++) {
        if (names[i] != 0 && stem_length(names[i], length(names[i])) >= len && equal(names[i], query, len)) {
            return (int)i;
        }
    }

    for (i = 0; i < count; i++) {

        unsigned int name_len;

        if (names[i] == 0) {
            continue;
        }

        name_len = stem_length(names[i], length(names[i]));

        for (pos = 1; pos + len <= name_len; pos++) {
            if (equal(names[i] + pos, query, len)) {
                return (int)i;
            }
        }

    }

    return SONG_MATCH_NOT_FOUND;

}
