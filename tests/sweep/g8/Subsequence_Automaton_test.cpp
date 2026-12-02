#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "06_Strings/Subsequence_Automaton.cpp"
mt19937 rng(10);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
bool sub(const string &t, const string &s) {
    size_t j = 0;
    for (char c : s)
        if (j < t.size() && t[j] == c) j++;
    return j == t.size();
}
signed main() {
    for (int it = 0; it < 3000; it++) {
        int n = rnd(0, 10), A = rnd(1, 3);
        string s;
        for (int i = 0; i < n; i++) s += char('a' + rnd(0, A - 1));
        Subsequence_Automaton S(s);
        set<string> all;
        for (int m = 0; m < (1 << n); m++) {
            string t;
            for (int i = 0; i < n; i++)
                if (m >> i & 1) t += s[i];
            all.insert(t);
        }
        assert(S.count_distinct(1000000007) == (ll)all.size() - 1);
        assert(S.count_distinct(1000000007, true) == (ll)all.size());
        assert(S.count_distinct(7) == ((ll)all.size() - 1) % 7);
        for (int q = 0; q < 20; q++) {
            string t;
            int L = rnd(0, 5);
            for (int i = 0; i < L; i++) t += char('a' + rnd(0, A));
            assert(S.is_subseq(t) == sub(t, s));
        }
    }
    for (int it = 0; it < 300; it++) { // shortest_missing vs brute over lengths 1..3
        int n = rnd(0, 120);
        string s;
        for (int i = 0; i < n; i++) s += char('a' + rnd(0, 25));
        if (rnd(0, 1)) {
            string full;
            for (int r = 0; r < 2; r++)
                for (int c = 0; c < 26; c++) full += char('a' + c);
            s = full + s;
        }
        Subsequence_Automaton S(s);
        string got = S.shortest_missing(), exp;
        for (int L = 1; L <= 3 && exp.empty(); L++) {
            string t(L, 'a');
            while (true) {
                if (!sub(t, s)) { exp = t; break; }
                int i = L - 1;
                while (i >= 0 && t[i] == 'z') t[i--] = 'a';
                if (i < 0) break;
                t[i]++;
            }
        }
        if (!exp.empty()) assert(got == exp);
        else assert(got.size() > 3 && !sub(got, s));
    }
    puts("Subsequence_Automaton OK");
}
