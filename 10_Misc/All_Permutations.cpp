// Use when:
//   - brute force over all orders of n <= ~10 items (each distinct order once, sorted first)
//   - "the same shuffle is done k times (k up to 1e18), print the final deck"
// Example: v = {1, 2, 2} -> 122 212 221
// Note: 0-based perm; one step is new[i] = old[perm[i]] (pull), not "old[i] moves to perm[i]".

#include <bits/stdc++.h>
using namespace std;

// calls visit(p) once per distinct order of a, ascending
template <class C, class F> void all_permutations(C a, F visit) { // C = vector<...> or string
    sort(a.begin(), a.end());
    do {
        visit(a);
    } while (next_permutation(a.begin(), a.end()));
}

// Applies one permutation to a sequence: returns new, new[i] = sequence[permutation[i]]
vector<int> applyPermutation(const vector<int> &sequence, const vector<int> &permutation) {
    vector<int> newSequence(sequence.size());
    for (int i = 0; i < (int)sequence.size(); i++) newSequence[i] = sequence[permutation[i]];
    return newSequence;
}

// Applies a permutation k times: returns the sequence after k steps, O(n log k)
vector<int> permute(vector<int> sequence, vector<int> permutation, long long k) {
    while (k > 0) {
        if (k & 1) sequence = applyPermutation(sequence, permutation);
        permutation = applyPermutation(permutation, permutation);
        k >>= 1;
    }
    return sequence;
}
