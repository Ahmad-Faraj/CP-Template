// Graph Counting: number of labelled graphs of each kind on n vertices (connected, DAG, bipartite,
// forests, rooted trees / forests), all mod a prime, tables for every n <= N.
// Use when: "how many connected graphs on n labelled vertices", "count acyclic orientations /
//           DAGs", "count bipartite graphs", "number of forests", "rooted labelled trees",
//           vertices are distinguishable (labelled), answer modulo 1e9+7 / 998244353.
// Usage: Graph_Counting gc(N, mod);           // tables for 0 <= n <= N
//        gc.graphs[n];          // all simple graphs, 2^C(n,2)
//        gc.connected[n];       // connected simple graphs
//        gc.even_graphs[n];     // every degree even (Eulerian, not nec. connected), 2^C(n-1,2)
//        gc.dag[n];             // DAGs (acyclic directed, no 2-cycles)
//        gc.two_colored[n];     // graphs + a proper 2-colouring of the vertices
//        gc.bipartite[n];  gc.connected_bipartite[n];
//        gc.forests[n];         // unrooted forests (acyclic simple graphs)
//        gc.trees(n);  gc.rooted_trees(n);    // n^(n-2), n^(n-1)
//        gc.rooted_forests(n);                // (n+1)^(n-1), any number of trees
//        gc.rooted_forests_k(n, k);           // exactly k rooted trees: C(n-1,k-1) n^(n-k)
//        gc.forests_with_roots(n, k);         // k fixed vertices in different trees: k n^(n-k-1)
//        gc.ncr(n, r);
// Handles: n = 0 (empty graph counts as 1 everywhere: connected[0] = 0), n = 1, k = 0, k > n.
// Time: build O(N^2 log mod) (the 2^(k(n-k)) powers) | trees / formulas O(log n)
// Indexing: n = number of labelled vertices
// Note: mod must be PRIME and > N. Build at N = 3000 takes ~0.8 s.
//       To count connected X from all X use the same "log" trick as connected[]:
//       conn[n] = all[n] - sum_{k=1}^{n-1} C(n-1, k-1) conn[k] all[n-k].

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Graph_Counting {
    int N;
    ll mod;
    vector<ll> fact, ifact;
    vector<ll> graphs, connected, even_graphs, dag, two_colored, bipartite, connected_bipartite,
        forests;

    ll power(ll b, ll e) const {
        ll r = 1 % mod;
        b %= mod;
        if (b < 0) b += mod;
        for (; e > 0; e >>= 1, b = b * b % mod)
            if (e & 1) r = r * b % mod;
        return r;
    }
    ll ncr(ll n, ll r) const {
        if (r < 0 || r > n || n < 0) return 0;
        return fact[n] * ifact[r] % mod * ifact[n - r] % mod;
    }

    Graph_Counting(int N, ll mod = 1000000007) : N(N), mod(mod) {
        fact.assign(N + 1, 1), ifact.assign(N + 1, 1);
        for (int i = 1; i <= N; i++) fact[i] = fact[i - 1] * i % mod;
        ifact[N] = power(fact[N], mod - 2);
        for (int i = N; i > 0; i--) ifact[i - 1] = ifact[i] * i % mod;

        graphs.assign(N + 1, 0), connected.assign(N + 1, 0), even_graphs.assign(N + 1, 0);
        for (ll n = 0; n <= N; n++) {
            graphs[n] = power(2, n * (n - 1) / 2);
            even_graphs[n] = n == 0 ? 1 : power(2, (n - 1) * (n - 2) / 2);
        }
        for (int n = 1; n <= N; n++) { // remove graphs where vertex 1's component has size k < n
            ll s = 0;
            for (int k = 1; k < n; k++)
                s = (s + ncr(n - 1, k - 1) * connected[k] % mod * graphs[n - k]) % mod;
            connected[n] = (graphs[n] - s + mod) % mod;
        }

        // DAG: inclusion-exclusion over the set of sources
        dag.assign(N + 1, 0);
        dag[0] = 1;
        for (int n = 1; n <= N; n++) {
            ll s = 0;
            for (int k = 1; k <= n; k++) {
                ll t = ncr(n, k) * power(2, (ll)k * (n - k)) % mod * dag[n - k] % mod;
                s = (k & 1) ? (s + t) % mod : (s - t + mod) % mod;
            }
            dag[n] = s;
        }

        // bipartite: coloured -> connected coloured -> /2 -> exp back
        two_colored.assign(N + 1, 0);
        for (int n = 0; n <= N; n++) {
            ll s = 0;
            for (int k = 0; k <= n; k++)
                s = (s + ncr(n, k) * power(2, (ll)k * (n - k))) % mod;
            two_colored[n] = s;
        }
        vector<ll> cc(N + 1, 0);
        for (int n = 1; n <= N; n++) {
            ll s = 0;
            for (int k = 1; k < n; k++)
                s = (s + ncr(n - 1, k - 1) * cc[k] % mod * two_colored[n - k]) % mod;
            cc[n] = (two_colored[n] - s + mod) % mod;
        }
        ll inv2 = power(2, mod - 2);
        connected_bipartite.assign(N + 1, 0);
        for (int n = 1; n <= N; n++) connected_bipartite[n] = cc[n] * inv2 % mod;
        bipartite.assign(N + 1, 0);
        bipartite[0] = 1;
        for (int n = 1; n <= N; n++) {
            ll s = 0;
            for (int k = 1; k <= n; k++)
                s = (s + ncr(n - 1, k - 1) * connected_bipartite[k] % mod * bipartite[n - k]) % mod;
            bipartite[n] = s;
        }

        // forests: the component of vertex 1 is a tree of size k
        forests.assign(N + 1, 0);
        forests[0] = 1;
        for (int n = 1; n <= N; n++) {
            ll s = 0;
            for (int k = 1; k <= n; k++)
                s = (s + ncr(n - 1, k - 1) * trees(k) % mod * forests[n - k]) % mod;
            forests[n] = s;
        }
    }

    ll trees(ll n) const { return n <= 1 ? 1 % mod : power(n, n - 2); }
    ll rooted_trees(ll n) const { return n == 0 ? 0 : power(n, n - 1); }
    ll rooted_forests(ll n) const { return n == 0 ? 1 % mod : power(n + 1, n - 1); }
    ll rooted_forests_k(ll n, ll k) const { // forests of exactly k rooted trees
        if (n == 0) return k == 0 ? 1 % mod : 0;
        if (k <= 0 || k > n) return 0;
        return ncr(n - 1, k - 1) * power(n, n - k) % mod;
    }
    ll forests_with_roots(ll n, ll k) const { // k given vertices all in different trees
        if (k <= 0 || k > n) return k == 0 && n == 0 ? 1 % mod : 0;
        if (k == n) return 1 % mod;
        return k % mod * power(n, n - k - 1) % mod;
    }
};
