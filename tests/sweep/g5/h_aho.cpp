#include <bits/stdc++.h>
using namespace std;
#define int long long
#include "../../../06_Strings/Aho_All_Pairs.cpp"
#include "common.h"
signed main() {
    int cases = 0;
    for (int it = 0; it < 4000; it++) {
        int n = rnd(0, 8), k = rnd(1, 3);
        vector<string> ps(n);
        for (auto &p : ps) p = rstr(rnd(1, 5), k);
        if (it % 7 == 0) for (auto &p : ps) p = string(rnd(1, 4), 'a');
        Aho_All_Pairs<16> A(ps);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
            bool br = ps[j].find(ps[i]) != string::npos;
            CHECK(A.occurs(i, j) == br, "i=%lld j=%lld %s in %s", i, j, ps[i].c_str(), ps[j].c_str());
            if (A.rep[j] == j && A.rep[i] == i && i != j)
                CHECK(A.in[j][i] == br, "in[] %s in %s", ps[i].c_str(), ps[j].c_str());
        }
        cases++;
    }
    { vector<string> e; Aho_All_Pairs<> A(e); }
    { vector<string> z = {"z", "zz", "yz"}; Aho_All_Pairs<> A(z); CHECK(A.occurs(0,1)&&A.occurs(0,2)&&!A.occurs(1,2),"z"); }
    printf("Aho_All_Pairs OK %lld\n", cases);
}
