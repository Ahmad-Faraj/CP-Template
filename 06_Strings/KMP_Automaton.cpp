// KMP Automaton: transition table aut[state][c] of the prefix function of a pattern p, where
// state = length of the longest prefix of p that is a suffix of what was read so far.
// Use when: DP over strings that must avoid / contain / count occurrences of a pattern
// ("number of length-n strings without p as a substring", "fill the '?' to maximise the number
// of occurrences of p"), dp[i][state] with O(1) transitions.
// Usage: KMP_Automaton<> A(p);                     // alphabet 'a'..'z'
//        int st = A.next(st, ch);                   // ch is a char; st == A.m means p just ended
//        A.aut[st][c];                              // c = ch - BASE, states 0..m
//        ll w = A.count_avoiding(n, mod);           // length-n strings with no occurrence of p
// Handles: overlapping occurrences (from state m the automaton falls back via the border),
//          pattern of one letter, n = 0.
// Time: build O(m K) | next O(1) | count_avoiding O(n m K)
// Indexing: states 0..m (m = |p|); state m is "p matched, ending here"
// Note: pattern must be non-empty and use only letters BASE..BASE+K-1. EDIT K / BASE for other
//       alphabets (e.g. K = 2, BASE = '0' for binary strings).

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <int K = 26, char BASE = 'a'> struct KMP_Automaton {
    string p;
    int m;
    vector<int> pi;
    vector<array<int, K>> aut;

    KMP_Automaton(const string& pat) : p(pat), m(pat.size()), pi(m, 0), aut(m + 1) {
        for (int i = 1; i < m; i++) {
            int j = pi[i - 1];
            while (j > 0 && p[i] != p[j]) j = pi[j - 1];
            if (p[i] == p[j]) j++;
            pi[i] = j;
        }
        for (int st = 0; st <= m; st++)
            for (int c = 0; c < K; c++) {
                if (st < m && p[st] - BASE == c) aut[st][c] = st + 1;
                else if (st == 0) aut[st][c] = 0;
                else aut[st][c] = aut[pi[st - 1]][c];
            }
    }
    int next(int st, char ch) const { return aut[st][ch - BASE]; }

    ll count_avoiding(int n, ll mod = 1000000007) const {
        vector<ll> dp(m + 1, 0), nd(m + 1);
        dp[0] = 1 % mod;
        for (int i = 0; i < n; i++) {
            fill(nd.begin(), nd.end(), 0);
            for (int st = 0; st < m; st++)
                if (dp[st])
                    for (int c = 0; c < K; c++) {
                        int to = aut[st][c];
                        if (to < m) nd[to] = (nd[to] + dp[st]) % mod;
                    }
            swap(dp, nd);
        }
        ll r = 0;
        for (int st = 0; st < m; st++) r = (r + dp[st]) % mod;
        return r;
    }
};
