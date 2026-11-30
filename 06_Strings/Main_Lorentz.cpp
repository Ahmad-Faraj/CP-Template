// What: all squares uu (one string written twice in a row) in s, as groups of starts.
// Use when:
//   - find / count squares (tandem repeats) like "aa", "abab" in a string
//   - is there any substring that is some string repeated twice
// Usage: for (auto [lo, hi, half] : tandem_repeats(s)) // s.substr(i, 2 half) = uu, i in [lo, hi]
// Note: there can be ~n^2 such substrings: count them as sum of hi - lo + 1, do not list them.
//       0-based.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Main_Lorentz {
    vector<array<int, 3>> groups;

    // internal: z_function, get_z, add, solve (tandem_repeats below is the entry)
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
