// Use when: small two-player game, search the tree: value(s) = max_{s->c} gain(s, c) - value(c)
// Usage: set lambdas ab.moves(s) -> children ({} = over), ab.eval(s) -> score for the MOVER,
//        optional ab.key(s) (memo, must include whose turn), ab.gain(s, c)
//        ll v = ab.search(start) or ab.search(start, depth) (eval at the horizon)
// Time: O(b^d), ~O(b^(d/2)) with likely-best moves first
// Note: zero-sum only. Recursion depth = game length.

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
