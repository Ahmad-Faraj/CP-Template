mt19937_64 rng_(12345);
long long rnd(long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng_); }
#define CHECK(...) do { if (!(__VA_ARGS__)) { fprintf(stderr, "FAIL line %d: %s (case %lld)\n", __LINE__, #__VA_ARGS__, (long long)cs_); exit(1); } } while (0)
long long cs_ = 0;
