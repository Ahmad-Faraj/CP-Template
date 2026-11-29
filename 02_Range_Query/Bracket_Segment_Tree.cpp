// Bracket Segment Tree: bracket string with point updates; on s[l..r] answers "is it a regular
//                       bracket sequence", the longest regular subsequence, and the fix cost.
// Use when: "is the substring [l, r] balanced" with changes / flips (CF 380C Sereja and
//           Brackets, SPOJ BRCKTS), "maximum length of a correct bracket subsequence in [l, r]",
//           "minimum insertions to make [l, r] correct".
// Usage: Bracket_Segment_Tree st(s);       (string of '(' and ')', positions 1..n)
//        st.set(i, c); st.flip(i);         // c = '(' or ')'
//        st.balanced(l, r);                // true iff s[l..r] is a regular sequence
//        st.longest(l, r);                 // length of the longest regular subsequence
//        st.insertions(l, r);              // '(' + ')' to insert so s[l..r] becomes regular
//        auto nd = st.query(l, r);         // nd.open, nd.close (unmatched), nd.pairs
// Handles: empty range (l > r: balanced, 0), odd lengths, any other char counted as nothing.
// Time: build O(n) | set, flip, query O(log n)
// Indexing: 1-based inclusive [l, r]
// Note: one bracket type only. For several types ("([)]" is wrong) use a stack or hashing.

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
