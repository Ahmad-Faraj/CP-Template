// Use when: ~1e7 numbers in or out and cin is too slow.
// Usage: fast_io::read(x) (false at EOF); fast_io::write(x, ' '); fast_io::write_double(d, 9)
// Note: never mix with cin / cout / scanf / printf. Interactive: fast_io::flush() after answers.

#include <bits/stdc++.h>
using namespace std;

namespace fast_io {
const int SZ = 1 << 16;
char ibuf[SZ], obuf[SZ];
int ipos = 0, ilen = 0, opos = 0;

inline int get_char() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, SZ, stdin), ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}

template <class T> bool read(T &x) { // integers
    int c = get_char();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == -1) return false;
        c = get_char();
    }
    bool neg = c == '-';
    if (neg) c = get_char();
    x = 0;
    for (; c >= '0' && c <= '9'; c = get_char()) x = x * 10 + (c - '0');
    if (neg) x = -x;
    return true;
}

bool read(string &s) { // next whitespace-separated token
    int c = get_char();
    while (c != -1 && isspace(c)) c = get_char();
    if (c == -1) return false;
    s.clear();
    for (; c != -1 && !isspace(c); c = get_char()) s += (char)c;
    return true;
}

bool read(double &d) {
    string s;
    if (!read(s)) return false;
    d = strtod(s.c_str(), nullptr);
    return true;
}

inline void flush() {
    fwrite(obuf, 1, opos, stdout), opos = 0;
    fflush(stdout);
}

inline void write_char(char c) {
    if (opos == SZ) flush();
    obuf[opos++] = c;
}

template <class T> void write(T x, char end = '\n') { // integers
    char s[48];
    int n = 0;
    if (x < 0) {
        write_char('-');
        do s[n++] = char('0' - x % 10), x /= 10;
        while (x);
    } else {
        do s[n++] = char('0' + x % 10), x /= 10;
        while (x);
    }
    while (n) write_char(s[--n]);
    if (end) write_char(end);
}

void write(const string &s, char end = '\n') {
    for (char c : s) write_char(c);
    if (end) write_char(end);
}

void write(const char *s, char end = '\n') { write(string(s), end); }

void write_double(double x, int prec = 9, char end = '\n') {
    char s[64];
    snprintf(s, sizeof s, "%.*f", (int32_t)prec, x);
    write(string(s), end);
}

struct Flusher {
    ~Flusher() { flush(); }
} flusher;
} // namespace fast_io
