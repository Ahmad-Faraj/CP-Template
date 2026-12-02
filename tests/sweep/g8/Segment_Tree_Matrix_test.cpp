#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "02_Range_Query/Segment_Tree_Matrix.cpp"
mt19937 rng(12);
int rnd(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }
template <int K> void run() {
    using T = Segment_Tree_Matrix<K>;
    using Mat = typename T::Mat;
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 12);
        ll mod = rnd(0, 1) ? 1000000007 : rnd(2, 50);
        T st(n, mod);
        vector<Mat> a(n + 1, T::identity());
        for (int q = 0; q < 40; q++) {
            if (rnd(0, 1)) {
                int i = rnd(1, n);
                Mat m;
                for (auto &r : m)
                    for (auto &x : r) x = rnd(0, mod - 1);
                a[i] = m, st.set(i, m);
            } else {
                int l = rnd(1, n), r = rnd(l, n);
                Mat P = T::identity();
                for (int i = l; i <= r; i++) P = st.mul(P, a[i]);
                assert(st.query(l, r) == P);
            }
        }
    }
}
signed main() {
    run<1>(), run<2>(), run<3>();
    puts("Segment_Tree_Matrix OK");
}
