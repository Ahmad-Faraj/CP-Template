// Use when: "is s[l..r] balanced" with changes (CF 380C, SPOJ BRCKTS), longest balanced
//           subsequence of s[l..r], fewest insertions to balance it.
// Usage: Bracket_Segment_Tree st(s); auto nd = st.query(l, r);  // nd.open, nd.close, nd.pairs
// Indexing: 1-based [l, r] · Note: one bracket type only.

#include <bits/stdc++.h>
using namespace std;

struct Bracket_Segment_Tree {
    struct Node {
        int open = 0, close = 0, pairs = 0; // unmatched '(' at the end, unmatched ')' at the start
    };
    static Node merge(const Node &a, const Node &b) {
        int m = min(a.open, b.close);
        return {a.open + b.open - m, a.close + b.close - m, a.pairs + b.pairs + m};
    }
    static Node leaf(char c) {
        Node x;
        if (c == '(') x.open = 1;
        if (c == ')') x.close = 1;
        return x;
    }

    int n;
    string s;
    vector<Node> t;

    Bracket_Segment_Tree(const string &str) : n((int)str.size()), s(str), t(2 * str.size()) {
        for (int i = 0; i < n; i++) t[n + i] = leaf(s[i]);
        for (int i = n - 1; i >= 1; i--) t[i] = merge(t[2 * i], t[2 * i + 1]);
    }

    void set(int i, char c) {
        int p = i - 1 + n;
        s[i - 1] = c;
        for (t[p] = leaf(c), p >>= 1; p >= 1; p >>= 1) t[p] = merge(t[2 * p], t[2 * p + 1]);
    }
    void flip(int i) { set(i, s[i - 1] == '(' ? ')' : '('); }

    Node query(int l, int r) { // left-to-right order is kept
        Node L, R;
        for (l += n - 1, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) L = merge(L, t[l++]);
            if (r & 1) R = merge(t[--r], R);
        }
        return merge(L, R);
    }
    bool balanced(int l, int r) {
        Node x = query(l, r);
        return x.open == 0 && x.close == 0;
    }
    int longest(int l, int r) { return 2 * query(l, r).pairs; }
    int insertions(int l, int r) {
        Node x = query(l, r);
        return x.open + x.close;
    }
};
