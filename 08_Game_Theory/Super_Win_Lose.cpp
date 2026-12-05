// Use when:
//   - several piles, "whoever empties a pile first wins" (or loses: misere = true)
//   - any sum of games stopped by the first finished component; plain Grundy XOR is wrong there
// Usage: get_moves(s) = states reachable from s (empty = finished)
// Note: moves must be acyclic. An explicit stack handles long chains.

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

    int evaluate(int state, bool misere) { // internal, postorder evaluation of the move DAG
        auto &memo = misere ? memo_misere : memo_normal;
        if (memo.count(state)) return memo[state];
        struct Frame {
            int state;
            vector<int> moves;
            size_t next;
            unordered_set<int> values;
        };
        vector<Frame> stack;
        stack.push_back({state, get_moves(state), 0, {}});
        while (!stack.empty()) {
            auto &f = stack.back();
            if (f.moves.empty() || f.next == f.moves.size()) {
                memo[f.state] = f.moves.empty() ? (misere ? SW : SL) : mex(f.values);
                stack.pop_back();
                continue;
            }
            int to = f.moves[f.next];
            if (!memo.count(to)) {
                stack.push_back({to, get_moves(to), 0, {}});
                continue;
            }
            int val = memo[to];
            f.next++;
            if (!misere && val == SL) {
                memo[f.state] = SW;
                stack.pop_back();
            } else if (val != SW) f.values.insert(val);
        }
        return memo[state];
    }

    int grundy_normal(int state) { return evaluate(state, false); } // internal
    int grundy_misere(int state) { return evaluate(state, true); } // internal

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
