// Use when: brute force over every distinct order (n <= ~10), or apply a shuffle k (1e18) times.
// Usage: all_permutations(v, [&](const auto &p) {...}); permute(seq, perm, k)
//        applyPermutation(s, p)[i] = s[p[i]]

#include <bits/stdc++.h>
using namespace std;

template <class C, class F> void all_permutations(C a, F visit) { // C = vector<...> or string
    sort(a.begin(), a.end());
    do {
        visit(a);
    } while (next_permutation(a.begin(), a.end()));
}

// Applies one permutation to a sequence
vector<int> applyPermutation(const vector<int> &sequence, const vector<int> &permutation) {
    vector<int> newSequence(sequence.size());
    for (int i = 0; i < (int)sequence.size(); i++) newSequence[i] = sequence[permutation[i]];
    return newSequence;
}

// Applies a permutation k times
vector<int> permute(vector<int> sequence, vector<int> permutation, long long k) {
    while (k > 0) {
        if (k & 1) sequence = applyPermutation(sequence, permutation);
        permutation = applyPermutation(permutation, permutation);
        k >>= 1;
    }
    return sequence;
}
