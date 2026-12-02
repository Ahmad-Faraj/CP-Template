# Troubleshoot (before submit / WA / RE / TLE / MLE)

## Pre-submit
- Run the samples, then a few small hand cases if the samples are weak.
- TL close? Generate a max case and time it.
- Memory fine? Count the big arrays (`#define int long long` doubles every `int` array).
- Anything overflow? `1 << k` is still 32-bit: write `1LL << k`. Product of two values near 1e9 needs `% mod` before the next multiply.
- Submit the right file, right problem, right language.

## Interactive problems
- Flush after every query: `cout << "? " << x << endl;` (`endl` flushes; with `#define endl '\n'` add `cout.flush()`).
- Read the judge's reply before the next query; `-1` from the judge means exit at once (else you get WA, not TLE).
- Count queries: binary search on [1, 1e9] needs 30 queries, on 1e18 needs 60. Fits the limit?
- No `fast_io` freopen to files, and never wait for more input after printing the answer `! ...`.
- Test locally by writing a tiny judge that answers from a hidden value.

## Wrong answer
- Print your answer and debug output (to `cerr`); remove debug before submit.
- Multi-test: clearing all globals, vectors, adjacency lists, counters between test cases?
- Whole input range handled? n = 1, all equal, negative values, answer 0, max values.
- Read the full statement again. Understood it correctly? Output format (spaces, newlines, YES/Yes, -1 case)?
- Uninitialized variables? Overflow (`int` that is not `long long`, `__builtin_popcount` on a 64-bit value: use `popcountll`)?
- Mixed up n and m, i and j, 0-based and 1-based?
- Sure the algorithm works? Sure the STL functions do what you think (`lower_bound` vs `upper_bound`, `erase` on `multiset` removes all copies)?
- Add `assert`s, maybe resubmit.
- Make test cases and walk the algorithm through a simple one by hand.
- Explain the algorithm to a teammate; ask them to read the code.
- Go through this list again. Take a short walk.
- Still stuck: rewrite from scratch, or let a teammate do it.

## Runtime error
- Tested all corner cases locally?
- Uninitialized variables?
- Out of range on any vector / array? 1-based arrays need size n + 1.
- Any `assert` that can fail?
- Division or `% 0`?
- Infinite or too deep recursion (DFS on a path of 1e5..1e6 nodes)?
- Invalidated iterators or references (`push_back` while holding `&v[i]`, `erase` in a loop)?
- Too much memory (shows up as RE on some judges)?

## Time limit exceeded
- Infinite loop?
- What is the complexity? Does it fit n and the number of test cases?
- Copying big data? Pass vectors / strings by reference.
- Big input/output: `ios::sync_with_stdio(0); cin.tie(0);` and `'\n'`, not `endl`.
- `map` / `set` / `vector<vector>` too slow? Use arrays, sorting, or `unordered_map`.
- Multi-test: clearing a whole MAXN array each test case instead of only n + 1 entries?
- Ask teammates what they think of the algorithm.

## Memory limit exceeded
- What is the max memory the algorithm should need? (1e7 `long long` = 80 MB)
- Clearing all data structures between test cases?
