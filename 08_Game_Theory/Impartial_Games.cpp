// Use when:
//   - one pile, remove any amount from a fixed list of allowed amounts (subtraction game)
//   - several independent games, a move is made in one of them: XOR the Grundy values
//   - Nim: who wins and which move wins
//   - a game given as an explicit acyclic graph of positions (Grundy_Graph, 0-based)
// Usage: compute_grundy(h, moves, dp): dp size > h, filled with -1
// Note: "last move loses" (misere): flipping the normal answer is WRONG in general; only plain
//       Nim has a simple rule: misere_disjunctive_long(piles).
// Note: normal_selective_variant is for Nim piles only. Grundy_Graph recurses.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int mex(const vector<int> &values) { // smallest non-negative integer not in values
    vector<char> seen(values.size() + 1, 0);
    for (int v : values)
        if (v >= 0 && v <= (int)values.size()) seen[v] = 1;
    int m = 0;
    while (seen[m]) m++;
    return m;
}

// subtraction game: from h you may remove any mv in moves (mv >= 1, h >= mv). dp sized > h, all -1.
int compute_grundy(int h, const vector<int> &moves, vector<int> &dp) {
    if (dp[h] != -1) return dp[h];
    int lo = h;
    while (lo > 0 && dp[lo - 1] == -1) lo--;
    vector<char> seen(moves.size() + 2);
    for (int x = lo; x <= h; x++) { // bottom-up: no deep recursion, no allocation per state
        fill(seen.begin(), seen.end(), 0);
        for (int mv : moves)
            if (x >= mv && dp[x - mv] >= 0 && dp[x - mv] <= (int)moves.size()) seen[dp[x - mv]] = 1;
        int g = 0;
        while (seen[g]) g++;
        dp[x] = g;
    }
    return dp[h];
}

// Grundy values on an explicit acyclic move graph, memoised
struct Grundy_Graph {
    vector<vector<int>> moves;
    vector<int> value;

    Grundy_Graph(int n) : moves(n), value(n, -1) {}

    void add_move(int from, int to) { moves[from].push_back(to); } // the mover at from may go to to

    int grundy(int s) { // returns the Grundy value of position s
        if (value[s] != -1) return value[s];
        vector<int> reach;
        for (int t : moves[s]) reach.push_back(grundy(t));
        return value[s] = mex(reach);
    }
};

ll nim_value(const vector<ll> &piles) { // XOR of the Grundy values = Grundy value of the sum
    ll x = 0;
    for (ll p : piles) x ^= p;
    return x;
}

// Disjunctive, normal play: move in exactly one game. Pass pile sizes or Grundy values.
bool normal_disjunctive_long(const vector<ll> &piles) { return nim_value(piles) != 0; }

// Misere Nim (taking the last object loses): XOR rule unless every pile is <= 1.
bool misere_disjunctive_long(const vector<ll> &piles) {
    bool all_small = true;
    ll ones = 0;
    for (ll p : piles) {
        if (p > 1) all_small = false;
        ones += p == 1;
    }
    if (all_small) return ones % 2 == 0;
    return nim_value(piles) != 0;
}

// a winning Nim move as (pile index, how many to take); {-1, 0} when the position is lost
pair<int, ll> nim_winning_move(const vector<ll> &piles) {
    ll x = nim_value(piles);
    if (x == 0) return {-1, 0};
    for (int i = 0; i < (int)piles.size(); i++)
        if ((piles[i] ^ x) < piles[i]) return {i, piles[i] - (piles[i] ^ x)};
    return {-1, 0};
}

// Selective, normal play: move in any non-empty set of games. Lost iff every Grundy value is 0.
bool normal_selective_long(const vector<int> &grundies) {
    for (int g : grundies)
        if (g != 0) return true;
    return false;
}

// Nim where you take from at least one but not all piles: lost iff all piles are equal.
bool normal_selective_variant(const vector<ll> &piles) {
    for (ll p : piles)
        if (p != piles[0]) return true;
    return false;
}
