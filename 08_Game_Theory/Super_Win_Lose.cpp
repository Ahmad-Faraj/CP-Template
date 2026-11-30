// Use when:
//   - several piles, "whoever empties a pile first wins" (or loses: misere = true)
//   - any sum of games stopped by the first finished component; plain Grundy XOR is wrong there
// Usage: get_moves(s) = states reachable from s (empty = finished)
// Note: moves must be acyclic. Recursive: depth up to the longest chain.

#include <bits/stdc++.h>
using namespace std;

struct Super_Win_Lose {
    static constexpr int SL = 100000000;
    static constexpr int SW = SL + 1;

    function<vector<int>(int)> get_moves;
    unordered_map<int, int> memo_normal, memo_misere;

    Super_Win_Lose(function<vector<int>(int)> f) : get_moves(f) {}

    static int mex(const unordered_set<int> &s) { // internal
        for (int i = 0;; ++i)
            if (!s.count(i)) return i;
    }

    int grundy_normal(int state) { // internal (SL / SW = finishing loses / wins at once)
        if (memo_normal.count(state)) return memo_normal[state];
        auto moves = get_moves(state);
        if (moves.empty()) return memo_normal[state] = SL;
        unordered_set<int> next;
        for (int to : moves) {
            int val = grundy_normal(to);
            if (val == SL) return memo_normal[state] = SW;
            if (val != SW) next.insert(val);
        }
        return memo_normal[state] = mex(next);
    }

    int grundy_misere(int state) { // internal
        if (memo_misere.count(state)) return memo_misere[state];
        auto moves = get_moves(state);
        if (moves.empty()) return memo_misere[state] = SW;
        unordered_set<int> next;
        for (int to : moves) {
            int val = grundy_misere(to);
            if (val != SW) next.insert(val);
        }
        return memo_misere[state] = mex(next);
    }

    // returns true if the mover wins
    bool first_player_wins(const vector<int> &states, bool misere = false) {
        bool sl = false, sw = false;
        int xor_sum = 0;
        for (int s : states) {
            int g = misere ? grundy_misere(s) : grundy_normal(s);
            if (g == SL) sl = true;
            else if (g == SW) sw = true;
            else xor_sum ^= g;
        }
        if (sl) return false;
        if (sw) return true;
        return xor_sum != 0;
    }
};
