// Use when:
//   - "are these two trees the same up to renumbering", rooted or not
//   - group subtrees by shape
// Note: canonical_unrooted needs nodes 1..n. O(n * height) time AND memory: a 5e4 path takes
//       5.6 s / 2.5 GB - deep trees need hashing.

#include <bits/stdc++.h>
using namespace std;

string canonical_rooted(const vector<vector<int>> &adj, int node, int par = -1) {
    vector<string> children;
    for (int child : adj[node])
        if (child != par) children.push_back(canonical_rooted(adj, child, node));
    sort(children.begin(), children.end());
    string ret = "(";
    for (auto &c : children) ret += c;
    return ret + ")";
}

string node_rep(vector<vector<string>> &rep, int node) { // internal
    sort(rep[node].begin(), rep[node].end());
    string ret = "(";
    for (auto &c : rep[node]) ret += c;
    return ret + ")";
}

string canonical_unrooted(const vector<vector<int>> &adj, int n) {
    if (n == 1) return "()";
    vector<int> degree(n + 1);
    for (int i = 1; i <= n; i++) degree[i] = (int)adj[i].size();
    queue<int> leafs;
    int remaining = n;
    for (int i = 1; i <= n; i++)
        if (degree[i] <= 1) leafs.push(i);
    vector<vector<string>> rep(n + 1);
    while (remaining > 2) {
        int layer = (int)leafs.size();
        while (layer--) {
            int leaf = leafs.front();
            leafs.pop();
            --remaining;
            string s = node_rep(rep, leaf);
            for (int p : adj[leaf]) {
                rep[p].push_back(s);
                if (--degree[p] == 1) leafs.push(p);
            }
        }
    }
    int r1 = leafs.front();
    leafs.pop();
    int r2 = leafs.empty() ? -1 : leafs.front();
    string s1 = node_rep(rep, r1);
    if (r2 == -1) return s1;
    string s2 = node_rep(rep, r2);
    rep[r1].push_back(s2);
    rep[r2].push_back(s1);
    return min(node_rep(rep, r1), node_rep(rep, r2));
}
