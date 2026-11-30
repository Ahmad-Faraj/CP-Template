// Use when: for every pair (i, j) of patterns, is p_i a substring of p_j; e.g. keep the most
// strings so none is inside another (CF 590E).
// Usage: Aho_All_Pairs<MAXK> A(patterns) (MAXK >= n); A.occurs(i, j); A.in[j] = bitset · 0-based
// Time: O(total length * 26 + n^3 / 64)
// Note: 'a'..'z' (EDIT K / BASE), non-empty patterns. Equal patterns occur in each other.

#include <bits/stdc++.h>
using namespace std;

template <int MAXK = 1024> struct Aho_All_Pairs {
    static const int K = 26;       // EDIT: alphabet size
    static const char BASE = 'a';  // EDIT: first letter
    vector<array<int, K>> to;
    vector<int> fail, term, dict;  // term[u]: pattern ending at u (-1), dict[u]: nearest terminal
    vector<int> rep;               // rep[i]: first pattern equal to patterns[i]
    vector<bitset<MAXK>> in;       // in[r][x]: rep x occurs in rep r

    Aho_All_Pairs(const vector<string> &ps) {
        int n = (int)ps.size();
        assert(n <= MAXK);
        to.assign(1, {}), term.assign(1, -1);
        rep.assign(n, 0);
        for (int i = 0; i < n; i++) {
            int u = 0;
            for (char ch : ps[i]) {
                int c = ch - BASE;
                if (!to[u][c]) to[u][c] = (int)to.size(), to.push_back({}), term.push_back(-1);
                u = to[u][c];
            }
            if (term[u] == -1) term[u] = i;
            rep[i] = term[u];
        }
        int S = (int)to.size();
        fail.assign(S, 0), dict.assign(S, 0);
        vector<int> bfs = {0};
        for (int h = 0; h < (int)bfs.size(); h++) {
            int u = bfs[h];
            for (int c = 0; c < K; c++) {
                int v = to[u][c];
                if (!v) { to[u][c] = u ? to[fail[u]][c] : 0; continue; }
                fail[v] = u ? to[fail[u]][c] : 0;
                dict[v] = term[fail[v]] != -1 ? fail[v] : dict[fail[v]];
                bfs.push_back(v);
            }
        }
        in.assign(n, bitset<MAXK>());
        for (int j = 0; j < n; j++) {
            if (rep[j] != j) continue;
            int u = 0;
            for (char ch : ps[j]) { // longest other pattern ending at each position
                u = to[u][ch - BASE];
                int t = (term[u] != -1 && term[u] != j) ? term[u] : term[dict[u]];
                if (t != -1) in[j][t] = 1;
            }
        }
        for (int k = 0; k < n; k++) {
            if (rep[k] != k) continue;
            for (int j = 0; j < n; j++)
                if (rep[j] == j && in[j][k]) in[j] |= in[k];
        }
    }

    bool occurs(int i, int j) { return rep[i] == rep[j] || in[rep[j]][rep[i]]; }
};
