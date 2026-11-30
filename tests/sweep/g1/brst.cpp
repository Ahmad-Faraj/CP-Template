#include "pre.h"
#include "../../../02_Range_Query/Bracket_Segment_Tree.cpp"
#include "post.h"
signed main() {
    { Bracket_Segment_Tree e(""); CHECK(e.balanced(1, 0)); CHECK(e.longest(1, 0) == 0); }
    const char cs[] = "()x";
    for (cs_ = 0; cs_ < 4000; cs_++) {
        int n = rnd(1, 9); string s; for (int i = 0; i < n; i++) s += cs[rnd(0, cs_ % 5 ? 1 : 2)];
        Bracket_Segment_Tree st(s);
        for (int q = 0; q < 30; q++) {
            int op = rnd(0, 3);
            if (op == 0) { int i = rnd(1, n); char c = cs[rnd(0, 1)]; st.set(i, c); s[i - 1] = c; }
            else if (op == 1) { int i = rnd(1, n); if (s[i - 1] == 'x') continue; st.flip(i); s[i - 1] = s[i - 1] == '(' ? ')' : '('; }
            int l = rnd(1, n), r = rnd(1, n); if (rnd(0, 6) && l > r) swap(l, r);
            int bal = 0, mn = 0, open = 0, close = 0, pairs = 0;
            for (int i = l; i <= r; i++) { char c = s[i - 1]; if (c == '(') open++; else if (c == ')') { if (open) open--, pairs++; else close++; } }
            (void)bal; (void)mn;
            auto nd = st.query(l, r); CHECK(nd.open == open && nd.close == close && nd.pairs == pairs);
            CHECK(st.balanced(l, r) == (open == 0 && close == 0)); CHECK(st.longest(l, r) == 2 * pairs); CHECK(st.insertions(l, r) == open + close);
        }
    }
    puts("OK");
}
