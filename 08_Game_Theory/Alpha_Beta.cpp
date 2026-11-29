// Alpha Beta: generic minimax search (negamax form) with alpha-beta pruning and a memo table.
// Use when: small two-player perfect-information games where you must search the tree: "both play
//           optimally, what is the final score / difference", tic-tac-toe-like boards, picking
//           ends of an array with a weird score, depth-limited search with a heuristic.
// Usage: Alpha_Beta<State> ab;
//        ab.moves = [&](const State &s) { return vector<State>{...}; }; // children, {} = game over
//        ab.eval  = [&](const State &s) -> ll { ... };  // score FOR THE PLAYER TO MOVE at s
//        ab.key   = [&](const State &s) -> unsigned long long { ... };  // optional: enables memo
//        ab.gain  = [&](const State &s, const State &c) -> ll { ... };  // optional: points the
//                   // mover earns by moving s -> c (value = gain - value of c for the opponent)
//        ll v = ab.search(start);              // full depth: value for the player to move
//        ll v = ab.search(start, depth);       // depth-limited, eval at the horizon
// Handles: terminal states (eval called), draws (return 0), transpositions (memo with bounds),
//          score-per-move games via gain ("take from either end, maximise your sum minus theirs").
// Time: O(b^d) worst, about O(b^(d/2)) with good move order (put likely-best moves first)
// Indexing: none
// Note: zero-sum only: a child's value is negated for the parent. If your score is "first
//       player's total", eval must flip the sign when it is the second player's turn.
//       Recursion depth = game length. key must identify the state AND the player to move.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <class State> struct Alpha_Beta {
    static constexpr ll INF = LLONG_MAX / 4;
    function<vector<State>(const State &)> moves;
    function<ll(const State &)> eval;
    function<unsigned long long(const State &)> key; // leave empty to disable the memo
    function<ll(const State &, const State &)> gain; // leave empty: moves earn nothing
    struct Entry {
        ll value;
        int depth, flag; // flag 0 exact, 1 lower bound, 2 upper bound
    };
    unordered_map<unsigned long long, Entry> memo;

    ll negamax(const State &s, int depth, ll alpha, ll beta) {
        ll alpha0 = alpha;
        unsigned long long k = 0;
        if (key) {
            k = key(s);
            auto it = memo.find(k);
            if (it != memo.end() && it->second.depth >= depth) {
                const Entry &e = it->second;
                if (e.flag == 0) return e.value;
                if (e.flag == 1) alpha = max(alpha, e.value);
                else beta = min(beta, e.value);
                if (alpha >= beta) return e.value;
            }
        }
        vector<State> ch;
        if (depth > 0) ch = moves(s);
        if (ch.empty()) return eval(s);
        ll best = -INF;
        for (const State &c : ch) {
            ll g = gain ? gain(s, c) : 0;
            ll v = g - negamax(c, depth - 1, g - beta, g - alpha);
            best = max(best, v);
            alpha = max(alpha, v);
            if (alpha >= beta) break;
        }
        if (key) memo[k] = {best, depth, best <= alpha0 ? 2 : best >= beta ? 1 : 0};
        return best;
    }

    ll search(const State &s, int depth = INT_MAX / 2) {
        memo.clear();
        return negamax(s, depth, -INF, INF);
    }
};
