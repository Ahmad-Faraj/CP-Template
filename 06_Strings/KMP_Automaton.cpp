// Use when: dp[i][state] over strings that avoid / contain / count a pattern p ("length-n
// strings without p").
// Usage: KMP_Automaton<> A(p); st = A.next(st, ch); st == m: p just ended; states 0..m
//        A.count_avoiding(n, mod) · 'a'..'z' (EDIT K / BASE, e.g. K = 2, BASE = '0')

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
