// Use when: win / lose / draw when positions can repeat (move graph with cycles), Grundy fails
// Usage: g.add_move(u, v); g.run() once; g.winning[v] / g.losing[v] / g.draw(v) · 0-based
// Note: no moves = mover loses. Recursive dfs: big stack for n ~ 1e5.

#include <bits/stdc++.h>
using namespace std;

struct Games_On_Graph {
    int n;
    vector<vector<int>> adj_rev;
    vector<bool> winning, losing, visited;
    vector<int> degree;

    Games_On_Graph(int n) : n(n), adj_rev(n), winning(n), losing(n), visited(n), degree(n) {}

    void add_move(int u, int v) { adj_rev[v].push_back(u), degree[u]++; }

    void dfs(int v) {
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

    void run() {
        for (int v = 0; v < n; v++)
            if (degree[v] == 0) losing[v] = true;
        for (int v = 0; v < n; v++)
            if (degree[v] == 0 && !visited[v]) dfs(v);
    }

    bool draw(int v) const { return !winning[v] && !losing[v]; }
};
