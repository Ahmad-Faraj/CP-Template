// shared helpers for g5 harnesses (included AFTER the template)
mt19937 rng_h(12345);
long long rnd(long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng_h); }
string rstr(int n, int k, char base = 'a') { string s; for (int i = 0; i < n; i++) s += char(base + rnd(0, k - 1)); return s; }
#define CHECK(c, ...) do { if (!(c)) { fprintf(stderr, "FAIL %s line %d: ", #c, __LINE__); fprintf(stderr, __VA_ARGS__); fprintf(stderr, "\n"); exit(1); } } while (0)
