// Main-Lorentz: all tandem repeats (squares uu) of a string, as O(n log n) groups
// {lo, hi, half}: for every i in [lo, hi], s.substr(i, 2 * half) is u + u with |u| = half.
// Use when: "find / count all squares (tandem repeats)", "substrings of the form xx", "does the
// string contain a repetition", longest / shortest square, squares through a position.
// Usage: vector<array<int, 3>> g = tandem_repeats(s);
//        for (auto [lo, hi, half] : g) count += hi - lo + 1;    // total number of squares
// Handles: n <= 1 (no squares), every square reported exactly once (groups are disjoint).
// Time: O(n log n) plus output size (groups); the number of squares itself can be Theta(n^2)
// Indexing: 0-based starts; a square occupies [i, i + 2 * half)
// Note: recursion depth only log n. Uses z-function on strings with '\0' as separator, so s must
//       not contain '\0'.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Main_Lorentz {
    vector<array<int, 3>> groups;

    static vector<int> z_function(const string& s) {
        int n = s.size();
        vector<int> z(n, 0);
        for (int i = 1, l = 0, r = 0; i < n; i++) {
            if (i < r) z[i] = min(r - i, z[i - l]);
            while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
            if (i + z[i] > r) l = i, r = i + z[i];
        }
        return z;
    }
    static int get_z(const vector<int>& z, int i) { return 0 <= i && i < (int)z.size() ? z[i] : 0; }

    void add(int shift, bool left, int cntr, int l, int k1, int k2) {
        int a = max<int>(1, l - k2), b = min<int>(l, k1);
        if (left && b == l) b--;
        if (a > b) return;
        int lo, hi;
        if (left) lo = cntr - b, hi = cntr - a;
        else lo = cntr - l - b + 1, hi = cntr - l - a + 1;
        groups.push_back({shift + lo, shift + hi, l});
    }

    void solve(const string& s, int shift) {
        int n = s.size();
        if (n <= 1) return;
        int nu = n / 2, nv = n - nu;
        string u = s.substr(0, nu), v = s.substr(nu);
        string ru(u.rbegin(), u.rend()), rv(v.rbegin(), v.rend());
        solve(u, shift);
        solve(v, shift + nu);
        string sep(1, '\0');
        vector<int> z1 = z_function(ru), z2 = z_function(v + sep + u),
                    z3 = z_function(ru + sep + rv), z4 = z_function(v);
        for (int cntr = 0; cntr < n; cntr++) {
            int l, k1, k2;
            if (cntr < nu) {
                l = nu - cntr;
                k1 = get_z(z1, nu - cntr);
                k2 = get_z(z2, nv + 1 + cntr);
            } else {
                l = cntr - nu + 1;
                k1 = get_z(z3, nu + 1 + nv - 1 - (cntr - nu));
                k2 = get_z(z4, (cntr - nu) + 1);
            }
            if (k1 + k2 >= l) add(shift, cntr < nu, cntr, l, k1, k2);
        }
    }
};

vector<array<int, 3>> tandem_repeats(const string& s) {
    Main_Lorentz ml;
    ml.solve(s, 0);
    return ml.groups;
}
