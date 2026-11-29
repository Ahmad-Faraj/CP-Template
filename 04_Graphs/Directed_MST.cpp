// Directed MST: minimum-cost arborescence (every node reachable from root by chosen edges, each
//               non-root node gets exactly one incoming edge), Chu-Liu / Edmonds (Tarjan).
// Use when: "one-way roads, connect everything from the capital as cheaply as possible",
//           "minimum spanning tree of a directed graph rooted at r", "each node picks one parent".
// Usage: Directed_MST d(n); d.add_edge(u, v, w, id = -1);
//        ll cost = d.solve(root);     // -1 if some node is unreachable from root
//        d.par[v] : parent of v in the arborescence (par[root] = root);  d.par_id[v] : its edge id
// Handles: multi-edges, self loops, negative weights, n = 1.
// Time: O(m log m)
// Indexing: 1-based nodes 1..n (0-based input: pass u + 1, v + 1)
// Note: weights must satisfy |w| * n < 1e18. Unrooted version: add a fake root 0 with an edge of
//       weight BIG to every node and subtract BIG from the answer.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Directed_MST {
    struct edge {
        int u, v;
        ll w, ow; // reduced weight, original weight
        int id;
        bool operator>(const edge &o) const { return w > o.w; }
    };
    struct PQ { // min-heap with a lazy add, merged small-to-large
        ll sum = 0;
        priority_queue<edge, vector<edge>, greater<edge>> Q;
        void push(edge x) { x.w -= sum, Q.push(x); }
        edge pop() {
            edge a = Q.top();
            Q.pop();
            a.w += sum;
            return a;
        }
        int size() const { return Q.size(); }
        void add(ll x) { sum += x; }
        void merge(PQ &x) {
            if (size() < x.size()) swap(sum, x.sum), swap(Q, x.Q);
            while (x.size()) {
                edge t = x.pop();
                t.w -= sum;
                Q.push(t);
            }
        }
    };

    int n; // internal vertices 0..n; vertex 0 hangs off the root with a free edge
    vector<edge> edges;
    vector<int> par, par_id;

    Directed_MST(int n) : n(n + 1) {}

    void add_edge(int u, int v, ll w, int id = -1) { edges.push_back({u, v, w, w, id}); }

    ll solve(int root) {
        const ll INF = (ll)2e18 / 2;
        int N = n;
        vector<int> link(2 * N, -1), up(2 * N, -1);
        vector<edge> pe(2 * N);
        vector<vector<int>> child(2 * N);
        vector<PQ> Q(2 * N);
        vector<int> dsu(2 * N, -1);
        auto root_of = [&](int x) {
            int r = x;
            while (dsu[r] >= 0) r = dsu[r];
            while (dsu[x] >= 0) {
                int nx = dsu[x];
                dsu[x] = r, x = nx;
            }
            return r;
        };
        for (auto e : edges) Q[e.v].push(e);
        Q[0].push({root, 0, 0, 0, -2}); // free edge root -> 0
        for (int i = 0; i < N; i++) Q[(i + 1) % N].push({i, (i + 1) % N, INF, INF, -3});
        int super = N, head = 0;
        while (Q[head].size()) {
            edge x = Q[head].pop();
            int nr = root_of(x.u);
            if (nr == head) continue;
            link[head] = nr, pe[head] = x;
            if (link[nr] == -1) head = nr;
            else {
                int j = nr;
                do {
                    Q[j].add(-pe[j].w);
                    Q[super].merge(Q[j]);
                    child[super].push_back(j);
                    j = root_of(link[j]);
                } while (j != nr);
                for (int c : child[super]) up[c] = super, dsu[c] = super;
                head = super++;
            }
        }
        vector<int> res(2 * N, -1), rid(2 * N, -1);
        vector<ll> rw(2 * N, 0);
        queue<int> q;
        q.push(root);
        while (q.size()) {
            int u = q.front();
            q.pop();
            while (up[u] != -1) {
                for (int v : child[up[u]])
                    if (v != u) {
                        res[pe[v].v] = pe[v].u, rid[pe[v].v] = pe[v].id, rw[pe[v].v] = pe[v].ow;
                        q.push(pe[v].v);
                        up[v] = -1;
                    }
                u = up[u];
            }
        }
        par.assign(n, -1), par_id.assign(n, -1);
        ll cost = 0;
        for (int v = 1; v < n; v++) {
            if (v == root) continue;
            if (rid[v] == -3) return -1; // only the fake INF edge reaches v
            par[v] = res[v], par_id[v] = rid[v], cost += rw[v];
        }
        par[root] = root;
        return cost;
    }
};
