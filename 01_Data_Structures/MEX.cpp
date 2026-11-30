// Use when:
//   - "smallest number >= 0 not present"
//   - Grundy value of a game state = mex of the Grundy values of its moves

#include <bits/stdc++.h>
using namespace std;

int mex(const vector<int> &a) {
    int n = (int)a.size();
    vector<bool> seen(n + 2, false);
    for (int x : a)
        if (0 <= x && x <= n) seen[x] = true;
    int r = 0;
    while (seen[r]) r++;
    return r;
}
