// Use when:
//   - "who wins" and positions can repeat, so plain win/lose recursion or Grundy loops
//   - token moves on a directed graph, a player who cannot move loses, infinite play = draw
// Note: 0-based. Neither winning[v] nor losing[v] = draw. Recursive dfs: big stack for n ~ 1e5.

#include <bits/stdc++.h>
using namespace std;

struct Games_On_Graph {
    int n;
    vector<vector<int>> adj_rev;
    vector<bool> winning, losing, visited;
    vector<int> degree;

    Games_On_Graph(int n) : n(n), adj_rev(n), winning(n), losing(n), visited(n), degree(n) {}

    // the mover at u may go to v
    void add_move(int u, int v) { adj_rev[v].push_back(u), degree[u]++; }

    void dfs(int v) { // internal
        visited[v] = true;
        for (int u : adj_rev[v]) {
            if (!visited[u]) {
                if (losing[v])
                    winning[u] = true;
                else if (--degree[u] == 0)
                    losing[u] = true;
                else
                    continue;
                dfs(u);
            }
        }
    }

    void run() { // call once after all moves: fills winning / losing
        for (int v = 0; v < n; v++)
            if (degree[v] == 0) losing[v] = true;
        for (int v = 0; v < n; v++)
            if (degree[v] == 0 && !visited[v]) dfs(v);
    }

    // returns true if v is neither winning nor losing
    bool draw(int v) const { return !winning[v] && !losing[v]; }
};
