// Use when: DP over typed characters that must avoid / contain patterns (count length-L strings
// with no pattern inside), matrix power on states.
// Usage: AhoCorasickAutomaton ac(patterns); s = ac.go(s, ch) (state 0 = empty);
//        ac.cnt[s] = patterns ending at s · or insert(p, idx) each, then build() once
// Note: 'a'..'z' (EDIT K / BASE). order = BFS order (link[v] before v): sum along link in reverse.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct AhoCorasickAutomaton {
    static constexpr int K = 26;
    static constexpr char BASE = 'a';
    vector<array<int, K>> nxt;
    vector<int> link, cnt, order, node_of;

    AhoCorasickAutomaton() { add_node(); }
    AhoCorasickAutomaton(const vector<string> &patterns) {
        add_node();
        for (int i = 0; i < (int)patterns.size(); i++) insert(patterns[i], i);
        build();
    }

    int add_node() {
        array<int, K> a;
        a.fill(-1);
        nxt.push_back(a), link.push_back(0), cnt.push_back(0);
        return (int)nxt.size() - 1;
    }
    int size() const { return nxt.size(); }

    int insert(const string &s, int idx) { // returns the terminal state of s
        int v = 0;
        for (char ch : s) {
            int c = ch - BASE;
            if (nxt[v][c] == -1) {
                int u = add_node();
                nxt[v][c] = u;
            }
            v = nxt[v][c];
        }
        cnt[v]++;
        if ((int)node_of.size() <= idx) node_of.resize(idx + 1, -1);
        node_of[idx] = v;
        return v;
    }

    void build() {
        order.assign(1, 0);
        for (int i = 0; i < (int)order.size(); i++) {
            int u = order[i];
            for (int c = 0; c < K; c++) {
                int v = nxt[u][c];
                if (v != -1) {
                    link[v] = u == 0 ? 0 : nxt[link[u]][c];
                    cnt[v] += cnt[link[v]];
                    order.push_back(v);
                } else nxt[u][c] = u == 0 ? 0 : nxt[link[u]][c];
            }
        }
    }

    int go(int s, char ch) const { return nxt[s][ch - BASE]; }

    ll total_matches(const string &text) const { // occurrences of all patterns, overlaps included
        ll res = 0;
        for (int i = 0, s = 0; i < (int)text.size(); i++) s = go(s, text[i]), res += cnt[s];
        return res;
    }

    vector<ll> occurrences(const string &text) const { // res[idx] = occurrences of pattern idx
        vector<ll> hit(size(), 0);
        for (int i = 0, s = 0; i < (int)text.size(); i++) hit[s = go(s, text[i])]++;
        for (int i = size() - 1; i > 0; i--) hit[link[order[i]]] += hit[order[i]];
        vector<ll> res(node_of.size(), 0);
        for (int i = 0; i < (int)node_of.size(); i++)
            if (node_of[i] != -1) res[i] = hit[node_of[i]];
        return res;
    }
};
