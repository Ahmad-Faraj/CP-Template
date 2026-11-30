// Use when:
//   - "build road a-b; how many components, how big is the largest" (CSES 1676)
//   - "are a and b connected?" while edges are only added
//   - Kruskal minimum spanning tree
// Note: nodes 1..n; DSU<int, 0> for 0..n-1.

#include <bits/stdc++.h>
using namespace std;

template <typename T = int, int Base = 1> struct DSU {

    vector<T> parent, Gsize, nxt, tail, pos, roots;

    DSU(int MaxNodes) {
        parent = Gsize = roots = tail = pos = nxt = vector<T>(MaxNodes + Base);
        for (int i = Base; i < MaxNodes + Base; i++) {
            parent[i] = roots[i] = pos[i] = tail[i] = i;
            nxt[i] = -1, Gsize[i] = 1;
        }
    }

    T find_leader(int node) { // returns the leader (representative) of node's group
        return parent[node] = (parent[node] == node ? node : find_leader(parent[node]));
    }

    // returns whether u and v are in the same group
    bool is_same_sets(int u, int v) { return find_leader(u) == find_leader(v); }

    void union_sets(int u, int v) { // merges the groups of u and v
        int leader_u = find_leader(u), leader_v = find_leader(v);
        if (leader_u == leader_v) return;
        if (Gsize[leader_u] < Gsize[leader_v]) swap(leader_u, leader_v);
        int p = pos[leader_v];
        Gsize[leader_u] += Gsize[leader_v];
        parent[leader_v] = leader_u;
        roots[p] = roots.back();
        pos[roots[p]] = p;
        roots.pop_back();
        nxt[tail[leader_u]] = leader_v;
        tail[leader_u] = tail[leader_v];
    }

    void print() { // prints every group, one per line
        for (int root = Base; root < (int)roots.size(); root++) {
            for (int u = roots[root]; ~u; u = nxt[u]) cout << u << " \n"[!~nxt[u]];
        }
    }

    vector<vector<int>> get_components() { // returns the members of every group
        vector<vector<int>> components;
        for (int root = Base; root < (int)roots.size(); root++) {
            vector<int> component;
            for (int u = roots[root]; ~u; u = nxt[u]) component.push_back(u);
            components.push_back(component);
        }
        return components;
    }

    int get_size(int u) { return Gsize[find_leader(u)]; } // returns the size of u's group

    int get_components_number() { return (int)roots.size() - Base; } // returns the number of groups
};