# Template source audit

All active templates are listed below. Git history is recoverable lineage, not independent verification.
An archived origin claim is preserved as a claim; it does not establish an unchanged implementation.
A reviewed comparison records what matches and what changed. Existing tests remain necessary.
No template badges or algorithms were changed by this audit.

Templates: **282**. Archived lineage notes: **129**.
Whole-file token comparisons are a diagnostic only: includes, aliases and identifiers are retained.
Different wrappers can prevent whole-file matches without changing the underlying algorithm.
The detailed manual comparisons below assess those adaptations; absence of a comparison is not a failing test.

| Source result | Count |
|---|---:|
| archived origin claim; comparison pending | 117 |
| external origin not recorded | 147 |
| reviewed source comparison | 18 |

## Reviewed comparisons

These comparisons establish algorithm relationships and list the differences. They do not invent provenance.
Sources are pinned in audit.json; statuses below describe upstream evidence, not an AC of every local method.

### DSU_Range_Parallel

Relationship: Archive explicitly names Library Checker's range_parallel_unionfind reference implementation.

References: [library-checker: data_structure/range_parallel_unionfind/sol/correct.cpp](https://github.com/yosupo06/library-checker-problems/blob/73876f1cbcf082d2b22722924b924d3d65a2f00e/data_structure/range_parallel_unionfind/sol/correct.cpp)

Upstream evidence: Pinned official problem repository labels this solution correct.cpp; this is reference-solution evidence rather than an online AC of our wrapper.

Changes / scope: Same per-power-of-two union-find layers and recursive two-half propagation after a new layer merge. API changes two half-open intervals into a,b,len, adds find/same/size/components and an overload without callback. Callback still receives kept and removed representatives. Internal DSU union-by-size/path-halving follows the reference. Valid intervals are required.

Conclusion: Documented reference adaptation. Compared the range decomposition, deduplication and representative callback. Existing online AC and official/local checks support the local interface.

### Treap_Implicit

Relationship: Archive records Mazen Treap++ plus Shohag reversal, merged with one affine tag.

References: [owner: other/mazen/Treap++.cpp](https://github.com/Ahmad-Faraj/CP-Template/blob/3943a953e2565e77f57346c40b3a56dd9e9ee22b/other/mazen/Treap%2B%2B.cpp); [shohag: Data Structures/Implicit Treap.cpp](https://github.com/ShahjalalShohag/code-library/blob/0884be6ab81fce26b8bba76d6013b3fcaadd92fd/Data%20Structures/Implicit%20Treap.cpp)

Upstream evidence: Local frozen teammate source and a public reference implementation; no per-method accepted verdict is inferred from either source name.

Changes / scope: Pointer nodes replaced by vector indices; node state reduced to value/sum/size and affine/reversal tags. Affine composition, single pending-tag flag and the range wrapper combine behaviors that were separate upstream. Split/merge preserve implicit index ordering; reversal swaps children and propagates a flag. Erased nodes remain allocated. Caller type T determines overflow/modular behavior.

Conclusion: Substantial merged adaptation, not an unchanged verified treap. Existing official dynamic-sequence affine/reversal data and local tests remain necessary.

### Segment_Tree_Iterative

Relationship: Archive explicitly records normalize version plus KACTL's corrected ordered query loop.

References: [kactl: content/data-structures/SegmentTree.h](https://github.com/kth-competitive-programming/kactl/blob/2477f65afd5fed842f9fb5ee8d6998053c7cea39/content/data-structures/SegmentTree.h)

Upstream evidence: KACTL SegmentTree header says stress-tested.

Changes / scope: Query uses the same left accumulator and prepended right accumulator, with inclusive local r converted to half-open r+1. Local storage rounds n to a power of two, adds build(vector), and defaults to sum/zero instead of max/INT_MIN. Edits to merge require a matching identity and associative operation; the source does not verify arbitrary caller edits.

Conclusion: Reviewed ordered-query adaptation. Existing local tests include noncommutative-order coverage; existing judge evidence is retained.

### Segment_Tree_Lazy_Generic

Relationship: AtCoder Library adaptation explicitly recorded in archive/README.md.

References: [acl: atcoder/lazysegtree.hpp](https://github.com/atcoder/ac-library/blob/864245a00b00dd008d1abfdc239618fdb7d139da/atcoder/lazysegtree.hpp); [acl: test/unittest/lazysegtree_test.cpp](https://github.com/atcoder/ac-library/blob/864245a00b00dd008d1abfdc239618fdb7d139da/test/unittest/lazysegtree_test.cpp)

Upstream evidence: ACL includes unit tests and example judge drivers; this is stronger than a source-name citation alone.

Changes / scope: M::S/F and static methods replace ACL template function parameters; sz/lg construction replaces internal bit helpers; push_to/push_range factor repeated loops; pull renames update. Compared set/get, both apply overloads, prod/all_prod, max_right/min_left and tag composition order. Bounds and predicate assertions are omitted. User-supplied monoid/action laws and predicate monotonicity remain required.

Conclusion: Reviewed adaptation across its exposed operations, not byte-for-byte ACL. Existing local and official-data tests remain the evidence for this interface.

### LCA

Relationship: Archive identifies the normalize branch as the immediate source. cp-algorithms is an independent binary-lifting reference, not an established historical source of this file.

References: [cp-algorithms: src/graph/lca_binary_lifting.md](https://github.com/cp-algorithms/cp-algorithms/blob/9392ad98aabadd2bc2feab65b91881918dfe560e/src/graph/lca_binary_lifting.md)

Upstream evidence: Article explains both ancestor-table and depth-equalization variants; this is algorithm reference material, not a verdict for our implementation.

Changes / scope: Local get_lca uses depth alignment then simultaneous descending lifts, matching the article's depth variant rather than its tin/tout query. Iterative traversal, node-0 sentinel, dynamic LOG, kth_ancestor returning -1 and distance wrapper are local interface choices. build resets the selected root depth and ancestor row, including after rerooting. Input must be a tree; queries need built/reachable nodes and nonnegative k.

Conclusion: Algorithm cross-check supports the binary-lifting implementation, but cannot transfer an unchanged-upstream claim. Existing official/local checks, including the reroot regression, remain the verification.

### Block_Cut_Tree

Relationship: Shohag origin explicitly recorded in archive/README.md.

References: [shohag: Graph Theory/Block Cut Tree.cpp](https://github.com/ShahjalalShohag/code-library/blob/0884be6ab81fce26b8bba76d6013b3fcaadd92fd/Graph%20Theory/Block%20Cut%20Tree.cpp)

Upstream evidence: Reference contains a Codeforces Gym 102512 A problem link and problem driver; a problem link alone is not an accepted-submission record.

Changes / scope: Retains low-link/vertex-stack block extraction, replaces global fixed arrays with a struct, handles disconnected/isolated vertices and ignores loops. Output representation changes to a vertex node for every original vertex plus a node for every block; articulation flags follow block membership. Original compressed block/articulation representation and LCA problem driver are not retained. DFS remains recursive with its documented stack requirement.

Conclusion: Documented adaptation with substantial representation changes. Existing official biconnected-component data and local tests support the local version; the source is not unchanged.

### Floyd_Warshall

Relationship: Archive records normalize plus KACTL's negative-infinity clamp; other API methods are local additions.

References: [kactl: content/graph/FloydWarshall.h](https://github.com/kth-competitive-programming/kactl/blob/2477f65afd5fed842f9fb5ee8d6998053c7cea39/content/graph/FloydWarshall.h)

Upstream evidence: KACTL header says slightly tested, so its name alone is not strong all-method verification.

Changes / scope: Build retains guarded triple relaxation and clamps at -INF. Local code uses 1-based nodes and next-hop paths. Unlike KACTL, it does not overwrite all negative-cycle-affected pairs with -INF; callers use affected_by_negative_cycle. Incremental add_edge_after_build is absent from this upstream file. Numeric/path semantics therefore differ beyond the shared recurrence.

Conclusion: Only the main relaxation/clamp has this upstream relationship. Local path, cycle-reporting and incremental-update methods rely on existing local tests.

### Max_Clique

Relationship: Local Solver explicitly identifies KACTL MaxCliqueDyn; compared against KACTL MaximumClique.h.

References: [kactl: content/graph/MaximumClique.h](https://github.com/kth-competitive-programming/kactl/blob/2477f65afd5fed842f9fb5ee8d6998053c7cea39/content/graph/MaximumClique.h)

Upstream evidence: The upstream implementation header says stress-tested.

Changes / scope: Core init/expand coloring and pruning follow KACTL; macros are expanded and types are explicit. Wrapper adds 1-based edges/results, self-loop filtering, sorting, empty-graph handling and complement construction for independent sets. A fresh Solver is created for each call. The upstream header carries a GPL3+ license notice; provenance does not remove that notice's significance.

Conclusion: Reviewed adaptation; upstream core evidence plus existing local graph/brute-force checks support use within MAXN. Wrappers are local changes.

### Li_Chao_Persistent

Relationship: Shohag persistent Li Chao source is explicitly recorded in archive/README.md.

References: [shohag: Dynamic Programming Optimizations/Persistent Li Chao Tree.cpp](https://github.com/ShahjalalShohag/code-library/blob/0884be6ab81fce26b8bba76d6013b3fcaadd92fd/Dynamic%20Programming%20Optimizations/Persistent%20Li%20Chao%20Tree.cpp)

Upstream evidence: Reference contains a tree-DP problem driver. This audit does not infer an online AC from that driver.

Changes / scope: Fixed global node pool becomes a vector; copies the old node before descending, preserving its other child. Explicit parent-version insertion permits branching versions; iterative query and version-0 empty sentinel replace global state. Midpoint uses l+(r-l)/2 and domain coordinates use ll. Infinity and products must obey documented bounds; R-L must be representable.

Conclusion: Reviewed copy-on-write adaptation. Comparisons at l/m, line swap and chosen child agree with upstream. Local version-management changes rely on existing official/local tests.

### Line_Container

Relationship: KACTL-derived core, also documented as Hamza's KACTL LineContainer in the preparation research. Code comparison supports the relationship; this is not an unchanged file.

References: [kactl: content/data-structures/LineContainer.h](https://github.com/kth-competitive-programming/kactl/blob/2477f65afd5fed842f9fb5ee8d6998053c7cea39/content/data-structures/LineContainer.h); [kactl: stress-tests/data-structures/LineContainer.cpp](https://github.com/kth-competitive-programming/kactl/blob/2477f65afd5fed842f9fb5ee8d6998053c7cea39/stress-tests/data-structures/LineContainer.cpp)

Upstream evidence: KACTL header says stress-tested and the pinned checkout contains its stress test.

Changes / scope: LC_Line/Line_Container renaming; max/min selection via is_max; min insertion negates both coefficients and query negates the answer. Floor division, isect, insertion pruning and maximum-query lookup preserve the upstream operations. Arithmetic must fit in signed long long, including negation and intersection differences.

Conclusion: Reviewed adaptation. KACTL supports the maximum-hull core; the minimum wrapper is a local addition. Fresh official line_add_get_min data and local tests already cover the adapted code. No blanket upstream verification claim.

### Aho_Corasick_Automaton

Relationship: cp-algorithms origin explicitly recorded in archive/README.md; local implementation uses the BFS transition-table variant.

References: [cp-algorithms: src/string/aho_corasick.md](https://github.com/cp-algorithms/cp-algorithms/blob/9392ad98aabadd2bc2feab65b91881918dfe560e/src/string/aho_corasick.md)

Upstream evidence: Article explains construction, suffix links and BFS transitions. It is not a recorded accepted verdict of all local extensions.

Changes / scope: Separate dynamic vectors for transitions/links/counts; vector order acts as BFS queue; adds indexed pattern terminals, aggregate counts and reverse propagation for per-pattern results. Fixed lowercase alphabet. Build once after all inserts; completed transitions and propagated counts mean insert/build reuse is not supported.

Conclusion: Documented algorithm adaptation, not a verbatim verified implementation. Existing local and official-data checks remain necessary for the counting extensions.

### Lyndon

Relationship: Code comparison matches cp-algorithms' Duval factorization and smallest-cyclic-shift implementation; original authorship is not independently recovered.

References: [cp-algorithms: src/string/lyndon_factorization.md](https://github.com/cp-algorithms/cp-algorithms/blob/9392ad98aabadd2bc2feab65b91881918dfe560e/src/string/lyndon_factorization.md)

Upstream evidence: An explanatory article containing algorithm code and correctness discussion; no per-method accepted verdict is asserted by this audit.

Changes / scope: Factorization returns (start,length) instead of substrings, then lyndon_words creates substrings. Minimum rotation returns its starting index rather than the rotated string. Compared the i/j/k loops and period advancement. Ordering uses plain char as upstream does; use the expected contest alphabet.

Conclusion: Reviewed reference relationship and simple wrappers. This article is not itself evidence that every local method was judge accepted; existing local tests remain the verification.

### Barrett

Relationship: Barrett and Fast_Mod explicitly name ACL and KACTL in code; Montgomery's historical external source is not recorded.

References: [acl: atcoder/internal_math.hpp](https://github.com/atcoder/ac-library/blob/864245a00b00dd008d1abfdc239618fdb7d139da/atcoder/internal_math.hpp); [acl: test/unittest/internal_math_test.cpp](https://github.com/atcoder/ac-library/blob/864245a00b00dd008d1abfdc239618fdb7d139da/test/unittest/internal_math_test.cpp); [kactl: content/various/FastMod.h](https://github.com/kth-competitive-programming/kactl/blob/2477f65afd5fed842f9fb5ee8d6998053c7cea39/content/various/FastMod.h); [kactl: stress-tests/various/FastMod.cpp](https://github.com/kth-competitive-programming/kactl/blob/2477f65afd5fed842f9fb5ee8d6998053c7cea39/stress-tests/various/FastMod.cpp)

Upstream evidence: ACL barrett has unit tests; KACTL FastMod declares proven correct/stress-tested and includes a stress test.

Changes / scope: Barrett factors ACL mul into a separate reduce(z), adds m==1 handling and uses GCC unsigned __int128 rather than the MSVC path. Fast_Mod corrects KACTL's potentially unreduced result with r>=b ? r-b : r, changing the return contract from [0,2b) to [0,b). Montgomery is a separate implementation, not verified by these two upstream references. Moduli must be positive; Montgomery requires odd m<2^62.

Conclusion: Partial source relationship only. Two cores have reviewed adaptations; Montgomery continues to rely on its existing local tests. Do not label the entire file unchanged ACL/KACTL.

### Berlekamp_Massey

Relationship: Code comparison identifies the KACTL BerlekampMassey and LinearRecurrence algorithms combined behind a runtime-modulus interface; not a recovered citation in the initial local file.

References: [kactl: content/numerical/BerlekampMassey.h](https://github.com/kth-competitive-programming/kactl/blob/2477f65afd5fed842f9fb5ee8d6998053c7cea39/content/numerical/BerlekampMassey.h); [kactl: content/numerical/LinearRecurrence.h](https://github.com/kth-competitive-programming/kactl/blob/2477f65afd5fed842f9fb5ee8d6998053c7cea39/content/numerical/LinearRecurrence.h); [kactl: stress-tests/numerical/BerlekampMassey.cpp](https://github.com/kth-competitive-programming/kactl/blob/2477f65afd5fed842f9fb5ee8d6998053c7cea39/stress-tests/numerical/BerlekampMassey.cpp); [kactl: stress-tests/numerical/LinearRecurrence.cpp](https://github.com/kth-competitive-programming/kactl/blob/2477f65afd5fed842f9fb5ee8d6998053c7cea39/stress-tests/numerical/LinearRecurrence.cpp)

Upstream evidence: Both upstream headers record exhaustive small-field brute-force checks, with stress-test sources present.

Changes / scope: Runtime prime modulus, normalized inputs, __int128 products, n+1 coefficient storage for find, empty/known-prefix handling, kth/find composition. kth_with preserves the upstream n+1 polynomial representation and k+1 exponent shift. Callers of kth_with must supply enough initial terms for a nonempty recurrence and k must be nonnegative with k+1 representable.

Conclusion: Reviewed adaptation, not an unchanged verified library. Existing local random recurrence checks remain relevant to the changed arithmetic and wrappers; no official-data or online-AC upgrade is made.

### Floor_Sum

Relationship: Direct code comparison matches ACL's floor-sum recurrence and signed-input correction. This relationship is not a recovered historical attribution.

References: [acl: atcoder/math.hpp](https://github.com/atcoder/ac-library/blob/864245a00b00dd008d1abfdc239618fdb7d139da/atcoder/math.hpp); [acl: atcoder/internal_math.hpp](https://github.com/atcoder/ac-library/blob/864245a00b00dd008d1abfdc239618fdb7d139da/atcoder/internal_math.hpp); [acl: test/unittest/math_test.cpp](https://github.com/atcoder/ac-library/blob/864245a00b00dd008d1abfdc239618fdb7d139da/test/unittest/math_test.cpp)

Upstream evidence: ACL math unit tests include floor_sum.

Changes / scope: safe_mod is inlined as ((a%m)+m)%m; assertions are removed; loop statements are compacted; helper uses ull aliases. Same a>=m/b>=m reductions and n=y_max/m, b=y_max%m, swap(m,a) recurrence. Like ACL, arithmetic wraps modulo 2^64; callers expecting an ordinary signed result need it to fit long long. n<2^32 and 1<=m<2^32 remain required.

Conclusion: Reviewed ACL-equivalent recurrence with interface changes, not an unchanged upstream file. Local-test evidence is retained; no official-data or online-AC upgrade is made.

### Gaussian_Elimination_Mod

Relationship: Archive says Shohag modular Gauss plus KACTL inverse, but the current shared-rref implementation differs substantially from both references.

References: [shohag: Math/Gaussian Elimination Modular.cpp](https://github.com/ShahjalalShohag/code-library/blob/0884be6ab81fce26b8bba76d6013b3fcaadd92fd/Math/Gaussian%20Elimination%20Modular.cpp); [kactl: content/numerical/MatrixInverse-mod.h](https://github.com/kth-competitive-programming/kactl/blob/2477f65afd5fed842f9fb5ee8d6998053c7cea39/content/numerical/MatrixInverse-mod.h)

Upstream evidence: Shohag includes a solve driver; KACTL MatrixInverse-mod declares Slightly tested. These are not a blanket verification of the current combined API.

Changes / scope: Current rref uses first nonzero pivot, normalized rows and elimination of all other rows. It shares this core across rank/det/solve/inverse and adds a nullspace basis. KACTL's cited inverse instead uses row and column pivoting plus a permutation; that code is not preserved. Prime modulus<2^31 keeps ll products representable; rectangular matrices need consistent row widths.

Conclusion: Historical source claim confirmed, substantial adaptation identified. Trusted-source inheritance is insufficient here; existing official system/rank/determinant/inverse checks and local basis tests are the relevant evidence.

### Partitions

Relationship: Archive explicitly records Shohag's Partition Function as the origin.

References: [shohag: Number Theory/Partition Function.cpp](https://github.com/ShahjalalShohag/code-library/blob/0884be6ab81fce26b8bba76d6013b3fcaadd92fd/Number%20Theory/Partition%20Function.cpp)

Upstream evidence: Reference source contains a demonstration main and performance comment, not a recorded online verdict for the generalized local API.

Changes / scope: Fixed modint modulus replaced by positive runtime ll modulus; pentagonal numbers use ll; dummy (0,0) removed; sum uses sign-dependent modular addition. Compared both pentagonal-number branches and alternating signs. Modulus bound keeps modular additions representable.

Conclusion: Documented modified source, supported by existing local and official partition-function tests. The reference alone does not verify the changed modulus handling.

### Poly_Inverse

Relationship: Archive records Shohag polynomial inverse implemented on the repository's NTT.

References: [shohag: Math/Polynomial.cpp](https://github.com/ShahjalalShohag/code-library/blob/0884be6ab81fce26b8bba76d6013b3fcaadd92fd/Math/Polynomial.cpp); [owner: 07_Math/NTT.cpp](https://github.com/Ahmad-Faraj/CP-Template/blob/3943a953e2565e77f57346c40b3a56dd9e9ee22b/07_Math/NTT.cpp)

Upstream evidence: Shohag reference contains the Newton inverse recurrence. The local NTT is a separately tested dependency; no verification of every operation in Shohag's polynomial library is inferred.

Changes / scope: Shohag's b <- (2b-b*b*a) mod x^(2k) becomes b <- b*(2-a*b), with explicit vector truncation and local NTT calls. Plain residues replace modint and invalid/empty constant terms return {}. Modulus and transform-size limits come from NTT.cpp.

Conclusion: Documented recurrence adaptation with a changed convolution dependency. Existing official formal-power-series inverse checks exercise the composed implementation.

## Every active template

For files without a reviewed upstream comparison, unchanged upstream logic has not been established.
The original revision links identify what can actually be recovered; they are not claims of an external source.

| Template | Existing tests | Archived source note | Source comparison | Earliest recovered revision |
|---|---|---|---|---|
| [Binary_Trie](../../01_Data_Structures/Binary_Trie.cpp) | official data | merge of Binary_Trie_2 code + Binary_Trie | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/mazen/Binary_Trie.cpp) |
| [Cartesian_Tree](../../01_Data_Structures/Cartesian_Tree.cpp) | official data | own algorithm as a struct | archived origin claim; comparison pending | [c2d91c4](https://github.com/Ahmad-Faraj/CP-Template/blob/c2d91c45ff0b307000133737bd1886bdf29f9f5c/Data_Strucutre/Cartesian%20Tree.cpp) |
| [DSU](../../01_Data_Structures/DSU.cpp) | official data | main's own file + includes | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/copy/trees/DSU.cpp) |
| [DSU_Persistent](../../01_Data_Structures/DSU_Persistent.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/01_Data_Structures/DSU_Persistent.cpp) |
| [DSU_Range_Parallel](../../01_Data_Structures/DSU_Range_Parallel.cpp) | online AC | Library Checker range_parallel_unionfind reference (read only) | reviewed source comparison | [8f14cb0](https://github.com/Ahmad-Faraj/CP-Template/blob/8f14cb083ba21b2cf76bc354f8d9c74bc5062dbd/01_Data_Structures/DSU_Range_Parallel.cpp) |
| [DSU_Rollback](../../01_Data_Structures/DSU_Rollback.cpp) | official data | own, solve() removed | archived origin claim; comparison pending | [919f71a](https://github.com/Ahmad-Faraj/CP-Template/blob/919f71a6451640680e81d0958e155da7ea328b4e/Data_Strucutre/DSU_Rollback.cpp) |
| [DSU_Weighted](../../01_Data_Structures/DSU_Weighted.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/01_Data_Structures/DSU_Weighted.cpp) |
| [Disjoint_Sparse_Table](../../01_Data_Structures/Disjoint_Sparse_Table.cpp) | official data | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/01_Data_Structures/Disjoint_Sparse_Table.cpp) |
| [Dynamic_Diameter](../../01_Data_Structures/Dynamic_Diameter.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/01_Data_Structures/Dynamic_Diameter.cpp) |
| [Hash_Map](../../01_Data_Structures/Hash_Map.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/01_Data_Structures/Hash_Map.cpp) |
| [Indexed_Heap](../../01_Data_Structures/Indexed_Heap.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/01_Data_Structures/Indexed_Heap.cpp) |
| [Interval_Set](../../01_Data_Structures/Interval_Set.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/01_Data_Structures/Interval_Set.cpp) |
| [Kruskal_Reconstruction_Tree](../../01_Data_Structures/Kruskal_Reconstruction_Tree.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/01_Data_Structures/Kruskal_Reconstruction_Tree.cpp) |
| [MEX](../../01_Data_Structures/MEX.cpp) | online AC | normalize version | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Misc/MEX/MEX.cpp) |
| [MEX_All_Subarrays](../../01_Data_Structures/MEX_All_Subarrays.cpp) | local tests | own algorithm (CF 1436E) | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Misc/MEX/MEX_all_subarr.cpp) |
| [MEX_Range_Query](../../01_Data_Structures/MEX_Range_Query.cpp) | online AC | own algorithm | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Misc/MEX/MEX_rq.cpp) |
| [MEX_With_Updates](../../01_Data_Structures/MEX_With_Updates.cpp) | online AC | own + 2 fixes | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Misc/MEX/MEX_upd.cpp) |
| [Monotonic_Queue](../../01_Data_Structures/Monotonic_Queue.cpp) | online AC | own, vectors | archived origin claim; comparison pending | [685fb38](https://github.com/Ahmad-Faraj/CP-Template/blob/685fb387c43ec37f864fdf5bd83257f878ea9227/Data_Strucutre/Mono_Queue.cpp) |
| [Monotonic_Stack](../../01_Data_Structures/Monotonic_Stack.cpp) | online AC | own prev_smaller + 3 directions from normalize | archived origin claim; comparison pending | [685fb38](https://github.com/Ahmad-Faraj/CP-Template/blob/685fb387c43ec37f864fdf5bd83257f878ea9227/Data_Strucutre/Mono_Stack.cpp) |
| [Ordered_Set](../../01_Data_Structures/Ordered_Set.cpp) | official data | own + trivial fixes | archived origin claim; comparison pending | [919f71a](https://github.com/Ahmad-Faraj/CP-Template/blob/919f71a6451640680e81d0958e155da7ea328b4e/Data_Strucutre/Ordered_Set.cpp) |
| [Persistent_Array](../../01_Data_Structures/Persistent_Array.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/01_Data_Structures/Persistent_Array.cpp) |
| [Persistent_Heap](../../01_Data_Structures/Persistent_Heap.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/01_Data_Structures/Persistent_Heap.cpp) |
| [Persistent_Trie](../../01_Data_Structures/Persistent_Trie.cpp) | official data | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/01_Data_Structures/Persistent_Trie.cpp) |
| [Sliding_Median](../../01_Data_Structures/Sliding_Median.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/01_Data_Structures/Sliding_Median.cpp) |
| [Treap](../../01_Data_Structures/Treap.cpp) | official data | normalize version | archived origin claim; comparison pending | [52cec2a](https://github.com/Ahmad-Faraj/CP-Template/blob/52cec2ab90e46bcdb38898303a04d93ed69c0b5a/Data_Strucutre/Treap.cpp) |
| [Treap_Implicit](../../01_Data_Structures/Treap_Implicit.cpp) | official data | Mazen Treap++ + Shohag reverse flag, one affine tag | reviewed source comparison | [ccf2f42](https://github.com/Ahmad-Faraj/CP-Template/blob/ccf2f429a79633ed589d3534506c7f06fa45789f/01_Data_Structures/Treap_Implicit.cpp) |
| [Bracket_Segment_Tree](../../02_Range_Query/Bracket_Segment_Tree.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/02_Range_Query/Bracket_Segment_Tree.cpp) |
| [Fenwick_Tree](../../02_Range_Query/Fenwick_Tree.cpp) | official data | normalize branch version | archived origin claim; comparison pending | [22a3ab6](https://github.com/Ahmad-Faraj/CP-Template/blob/22a3ab63fe5000f94b50fe9706a21a1b9b716bd5/02_Range_Query/Fenwick_Tree.cpp) |
| [Fenwick_Tree_Range](../../02_Range_Query/Fenwick_Tree_Range.cpp) | official data | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/02_Range_Query/Fenwick_Tree_Range.cpp) |
| [Higher_Order_Difference](../../02_Range_Query/Higher_Order_Difference.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/02_Range_Query/Higher_Order_Difference.cpp) |
| [MO](../../02_Range_Query/MO.cpp) | local tests | normalize struct | archived origin claim; comparison pending | [6b7c092](https://github.com/Ahmad-Faraj/CP-Template/blob/6b7c09236bd2e4a2eed44bba3db0ee06cee577ad/Range_Query/MO.cpp) |
| [MO_On_Tree](../../02_Range_Query/MO_On_Tree.cpp) | online AC | Not recorded | external origin not recorded | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/mazen/MO_on_tree_edges.cpp) |
| [MO_Online](../../02_Range_Query/MO_Online.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/02_Range_Query/MO_Online.cpp) |
| [MO_Rollback](../../02_Range_Query/MO_Rollback.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/02_Range_Query/MO_Rollback.cpp) |
| [MO_With_Updates](../../02_Range_Query/MO_With_Updates.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/02_Range_Query/MO_With_Updates.cpp) |
| [Merge_Sort_Tree](../../02_Range_Query/Merge_Sort_Tree.cpp) | official data | own, cleaned | archived origin claim; comparison pending | [18f47e3](https://github.com/Ahmad-Faraj/CP-Template/blob/18f47e33a8a1d191793e01a408bf1f8a5dc3b510/Range_Query/Merge_Sort_Tree.cpp) |
| [Parallel_Binary_Search](../../02_Range_Query/Parallel_Binary_Search.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/02_Range_Query/Parallel_Binary_Search.cpp) |
| [Range_Distinct_Online](../../02_Range_Query/Range_Distinct_Online.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/02_Range_Query/Range_Distinct_Online.cpp) |
| [Range_Mode](../../02_Range_Query/Range_Mode.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/02_Range_Query/Range_Mode.cpp) |
| [SQRT_Decomposition](../../02_Range_Query/SQRT_Decomposition.cpp) | online AC | own as struct | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/mazen/SQRT_Decomposition.cpp) |
| [Segment_Tree](../../02_Range_Query/Segment_Tree.cpp) | official data | own + trivial | archived origin claim; comparison pending | [6b7c092](https://github.com/Ahmad-Faraj/CP-Template/blob/6b7c09236bd2e4a2eed44bba3db0ee06cee577ad/Range_Query/Segment_Tree.cpp) |
| [Segment_Tree_2D](../../02_Range_Query/Segment_Tree_2D.cpp) | online AC | own + init-order fix | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/mazen/2D_Segment_Tree.cpp) |
| [Segment_Tree_AP](../../02_Range_Query/Segment_Tree_AP.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/02_Range_Query/Segment_Tree_AP.cpp) |
| [Segment_Tree_Beats](../../02_Range_Query/Segment_Tree_Beats.cpp) | official data | own | archived origin claim; comparison pending | [18f47e3](https://github.com/Ahmad-Faraj/CP-Template/blob/18f47e33a8a1d191793e01a408bf1f8a5dc3b510/Range_Query/Segment_Tree_Beats.cpp) |
| [Segment_Tree_Dynamic](../../02_Range_Query/Segment_Tree_Dynamic.cpp) | online AC | own + fixes | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/mazen/Dynamic_Segment_Tree.cpp) |
| [Segment_Tree_Dynamic_2D](../../02_Range_Query/Segment_Tree_Dynamic_2D.cpp) | official data | own | archived origin claim; comparison pending | [0549656](https://github.com/Ahmad-Faraj/CP-Template/blob/05496564d79462c3851febe34a94dd9d32496537/Range_Query/Segment_Tree_Dynamic_2D.cpp) |
| [Segment_Tree_Graph](../../02_Range_Query/Segment_Tree_Graph.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/02_Range_Query/Segment_Tree_Graph.cpp) |
| [Segment_Tree_Historic](../../02_Range_Query/Segment_Tree_Historic.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/02_Range_Query/Segment_Tree_Historic.cpp) |
| [Segment_Tree_Iterative](../../02_Range_Query/Segment_Tree_Iterative.cpp) | official data | normalize version + KACTL query loop | reviewed source comparison | [22a3ab6](https://github.com/Ahmad-Faraj/CP-Template/blob/22a3ab63fe5000f94b50fe9706a21a1b9b716bd5/02_Range_Query/Segment_Tree_Iterative.cpp) |
| [Segment_Tree_Lazy](../../02_Range_Query/Segment_Tree_Lazy.cpp) | online AC | Not recorded | external origin not recorded | [6b7c092](https://github.com/Ahmad-Faraj/CP-Template/blob/6b7c09236bd2e4a2eed44bba3db0ee06cee577ad/Range_Query/Lazy_Segment_Tree.cpp) |
| [Segment_Tree_Lazy_Generic](../../02_Range_Query/Segment_Tree_Lazy_Generic.cpp) | official data | AtCoder Library lazy_segtree (no teammate or Shohag version is generic) | reviewed source comparison | [ccf2f42](https://github.com/Ahmad-Faraj/CP-Template/blob/ccf2f429a79633ed589d3534506c7f06fa45789f/02_Range_Query/Segment_Tree_Lazy_Generic.cpp) |
| [Segment_Tree_Lazy_Persistent](../../02_Range_Query/Segment_Tree_Lazy_Persistent.cpp) | online AC | Not recorded | external origin not recorded | [0549656](https://github.com/Ahmad-Faraj/CP-Template/blob/05496564d79462c3851febe34a94dd9d32496537/Range_Query/Lazy_Propagation_Persistent_.cpp) |
| [Segment_Tree_Matrix](../../02_Range_Query/Segment_Tree_Matrix.cpp) | local tests | Not recorded | external origin not recorded | [d9a428f](https://github.com/Ahmad-Faraj/CP-Template/blob/d9a428fdc3ce14cacfe47f55ff587a57e435357a/02_Range_Query/Segment_Tree_Matrix.cpp) |
| [Segment_Tree_Max_Subarray](../../02_Range_Query/Segment_Tree_Max_Subarray.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/02_Range_Query/Segment_Tree_Max_Subarray.cpp) |
| [Segment_Tree_Merging](../../02_Range_Query/Segment_Tree_Merging.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/02_Range_Query/Segment_Tree_Merging.cpp) |
| [Segment_Tree_Persistent](../../02_Range_Query/Segment_Tree_Persistent.cpp) | official data | Not recorded | external origin not recorded | [6b7c092](https://github.com/Ahmad-Faraj/CP-Template/blob/6b7c09236bd2e4a2eed44bba3db0ee06cee577ad/Range_Query/Segment_Tree_Persistent.cpp) |
| [Sparse_Table](../../02_Range_Query/Sparse_Table.cpp) | official data | normalize version | archived origin claim; comparison pending | [22a3ab6](https://github.com/Ahmad-Faraj/CP-Template/blob/22a3ab63fe5000f94b50fe9706a21a1b9b716bd5/02_Range_Query/Sparse_Table.cpp) |
| [Sparse_Table_2D](../../02_Range_Query/Sparse_Table_2D.cpp) | online AC | own, restructured | archived origin claim; comparison pending | [18f47e3](https://github.com/Ahmad-Faraj/CP-Template/blob/18f47e33a8a1d191793e01a408bf1f8a5dc3b510/Range_Query/Sparse_Table_2D.cpp) |
| [Wavelet_Tree](../../02_Range_Query/Wavelet_Tree.cpp) | official data | own + fixes | archived origin claim; comparison pending | [685fb38](https://github.com/Ahmad-Faraj/CP-Template/blob/685fb387c43ec37f864fdf5bd83257f878ea9227/Range_Query/Wavelet_Tree.cpp) |
| [XOR_Segment_Tree](../../02_Range_Query/XOR_Segment_Tree.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/02_Range_Query/XOR_Segment_Tree.cpp) |
| [Binary_Lifting](../../03_Trees/Binary_Lifting.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/03_Trees/Binary_Lifting.cpp) |
| [Centroid_Decomposition](../../03_Trees/Centroid_Decomposition.cpp) | online AC | own, cleaned | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/faraj/Graphs/centroid_decomposition.cpp) |
| [DSU_On_Tree](../../03_Trees/DSU_On_Tree.cpp) | online AC | own as struct (normalize counter) | archived origin claim; comparison pending | [919f71a](https://github.com/Ahmad-Faraj/CP-Template/blob/919f71a6451640680e81d0958e155da7ea328b4e/Tree/DSU_on_Tree.cpp) |
| [Diameter](../../03_Trees/Diameter.cpp) | online AC | own | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/faraj/Trees/Diameter.cpp) |
| [Dominator_Tree](../../03_Trees/Dominator_Tree.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/03_Trees/Dominator_Tree.cpp) |
| [Euler_Tour](../../03_Trees/Euler_Tour.cpp) | official data | own (tour only) | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/copy/trees/Euler_Tour.cpp) |
| [HLD](../../03_Trees/HLD.cpp) | official data | own + fixes | archived origin claim; comparison pending | [6b7c092](https://github.com/Ahmad-Faraj/CP-Template/blob/6b7c09236bd2e4a2eed44bba3db0ee06cee577ad/Range_Query/HLD.cpp) |
| [LCA](../../03_Trees/LCA.cpp) | official data | normalize version | reviewed source comparison | [22a3ab6](https://github.com/Ahmad-Faraj/CP-Template/blob/22a3ab63fe5000f94b50fe9706a21a1b9b716bd5/03_Trees/LCA.cpp) |
| [LCA_O1](../../03_Trees/LCA_O1.cpp) | official data | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/03_Trees/LCA_O1.cpp) |
| [Link_Cut_Tree](../../03_Trees/Link_Cut_Tree.cpp) | official data | own + 2 fixes | archived origin claim; comparison pending | [62593b5](https://github.com/Ahmad-Faraj/CP-Template/blob/62593b56d9aadd23c6a91b21de44d3646e7fcb54/Range_Query/LCT.cpp) |
| [Path_Intersection](../../03_Trees/Path_Intersection.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/03_Trees/Path_Intersection.cpp) |
| [Paths_Of_Each_Length](../../03_Trees/Paths_Of_Each_Length.cpp) | official data | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/03_Trees/Paths_Of_Each_Length.cpp) |
| [Prufer_Code](../../03_Trees/Prufer_Code.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/03_Trees/Prufer_Code.cpp) |
| [Rerooting](../../03_Trees/Rerooting.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/03_Trees/Rerooting.cpp) |
| [Small_To_Large](../../03_Trees/Small_To_Large.cpp) | online AC | own as Small_To_Large struct | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/copy/trees/DSU_on_Trees.cpp) |
| [Steiner_Marked_Nodes](../../03_Trees/Steiner_Marked_Nodes.cpp) | local tests | Not recorded | external origin not recorded | [d9a428f](https://github.com/Ahmad-Faraj/CP-Template/blob/d9a428fdc3ce14cacfe47f55ff587a57e435357a/03_Trees/Steiner_Marked_Nodes.cpp) |
| [Tree_Isomorphism](../../03_Trees/Tree_Isomorphism.cpp) | local tests | normalize version | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/mazen/Tree_Isomorphism.cpp) |
| [Tree_Path_Hash](../../03_Trees/Tree_Path_Hash.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/03_Trees/Tree_Path_Hash.cpp) |
| [Virtual_Tree](../../03_Trees/Virtual_Tree.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/03_Trees/Virtual_Tree.cpp) |
| [2_SAT](../../04_Graphs/2_SAT.cpp) | official data | own | archived origin claim; comparison pending | [685fb38](https://github.com/Ahmad-Faraj/CP-Template/blob/685fb387c43ec37f864fdf5bd83257f878ea9227/Graph/2_SAT.cpp) |
| [Articulation_Points](../../04_Graphs/Articulation_Points.cpp) | online AC | main's own file + includes | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/copy/graph/Art_Points.cpp) |
| [BFS_01](../../04_Graphs/BFS_01.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/04_Graphs/BFS_01.cpp) |
| [Bellman_Ford](../../04_Graphs/Bellman_Ford.cpp) | online AC | normalize version | archived origin claim; comparison pending | [22a3ab6](https://github.com/Ahmad-Faraj/CP-Template/blob/22a3ab63fe5000f94b50fe9706a21a1b9b716bd5/04_Graphs/Bellman_Ford.cpp) |
| [Bipartite_Check](../../04_Graphs/Bipartite_Check.cpp) | online AC | own as struct | archived origin claim; comparison pending | [0549656](https://github.com/Ahmad-Faraj/CP-Template/blob/05496564d79462c3851febe34a94dd9d32496537/Graph/Flows_and_Matching/Bipartite_Matching.cpp) |
| [Block_Cut_Tree](../../04_Graphs/Block_Cut_Tree.cpp) | official data | Shohag | reviewed source comparison | [8f14cb0](https://github.com/Ahmad-Faraj/CP-Template/blob/8f14cb083ba21b2cf76bc354f8d9c74bc5062dbd/04_Graphs/Block_Cut_Tree.cpp) |
| [Boruvka_MST](../../04_Graphs/Boruvka_MST.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/04_Graphs/Boruvka_MST.cpp) |
| [Bridges](../../04_Graphs/Bridges.cpp) | official data | normalize version | archived origin claim; comparison pending | [22a3ab6](https://github.com/Ahmad-Faraj/CP-Template/blob/22a3ab63fe5000f94b50fe9706a21a1b9b716bd5/04_Graphs/Bridges.cpp) |
| [Cactus](../../04_Graphs/Cactus.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/04_Graphs/Cactus.cpp) |
| [Chinese_Postman](../../04_Graphs/Chinese_Postman.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/04_Graphs/Chinese_Postman.cpp) |
| [Chromatic_Number](../../04_Graphs/Chromatic_Number.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/04_Graphs/Chromatic_Number.cpp) |
| [Complement_Graph_BFS](../../04_Graphs/Complement_Graph_BFS.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/04_Graphs/Complement_Graph_BFS.cpp) |
| [Cycle_Count](../../04_Graphs/Cycle_Count.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/04_Graphs/Cycle_Count.cpp) |
| [DAG_Reachability](../../04_Graphs/DAG_Reachability.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/04_Graphs/DAG_Reachability.cpp) |
| [DFS](../../04_Graphs/DFS.cpp) | online AC | own, header | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/copy/graph/DFS.cpp) |
| [Difference_Constraints](../../04_Graphs/Difference_Constraints.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/04_Graphs/Difference_Constraints.cpp) |
| [Dijkstra](../../04_Graphs/Dijkstra.cpp) | official data | normalize version | archived origin claim; comparison pending | [22a3ab6](https://github.com/Ahmad-Faraj/CP-Template/blob/22a3ab63fe5000f94b50fe9706a21a1b9b716bd5/04_Graphs/Dijkstra.cpp) |
| [Dynamic_Connectivity](../../04_Graphs/Dynamic_Connectivity.cpp) | local tests | own as a struct | archived origin claim; comparison pending | [62593b5](https://github.com/Ahmad-Faraj/CP-Template/blob/62593b56d9aadd23c6a91b21de44d3646e7fcb54/Range_Query/Dynamic_Connectivity.cpp) |
| [Euler_Path](../../04_Graphs/Euler_Path.cpp) | official data | normalize + KACTL edge ids | archived origin claim; comparison pending | [8f14cb0](https://github.com/Ahmad-Faraj/CP-Template/blob/8f14cb083ba21b2cf76bc354f8d9c74bc5062dbd/04_Graphs/Euler_Path.cpp) |
| [Flow_Lower_Bounds](../../04_Graphs/Flow_Lower_Bounds.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/04_Graphs/Flow_Lower_Bounds.cpp) |
| [Floyd_Warshall](../../04_Graphs/Floyd_Warshall.cpp) | online AC | normalize version + KACTL -INF clamp | reviewed source comparison | [22a3ab6](https://github.com/Ahmad-Faraj/CP-Template/blob/22a3ab63fe5000f94b50fe9706a21a1b9b716bd5/04_Graphs/Floyd_Warshall.cpp) |
| [General_Matching](../../04_Graphs/General_Matching.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/04_Graphs/General_Matching.cpp) |
| [Girth_And_Min_Cycle](../../04_Graphs/Girth_And_Min_Cycle.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/04_Graphs/Girth_And_Min_Cycle.cpp) |
| [Hopcroft_Karp](../../04_Graphs/Hopcroft_Karp.cpp) | online AC | own | archived origin claim; comparison pending | [919f71a](https://github.com/Ahmad-Faraj/CP-Template/blob/919f71a6451640680e81d0958e155da7ea328b4e/Graph/Matching/Karp.cpp) |
| [Hungarian](../../04_Graphs/Hungarian.cpp) | official data | own + fixes | archived origin claim; comparison pending | [919f71a](https://github.com/Ahmad-Faraj/CP-Template/blob/919f71a6451640680e81d0958e155da7ea328b4e/Graph/Matching/Hungarian.cpp) |
| [Johnson](../../04_Graphs/Johnson.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/04_Graphs/Johnson.cpp) |
| [K_Shortest_Paths](../../04_Graphs/K_Shortest_Paths.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/04_Graphs/K_Shortest_Paths.cpp) |
| [MST_Kruskal](../../04_Graphs/MST_Kruskal.cpp) | official data | normalize version | archived origin claim; comparison pending | [22a3ab6](https://github.com/Ahmad-Faraj/CP-Template/blob/22a3ab63fe5000f94b50fe9706a21a1b9b716bd5/04_Graphs/MST_Kruskal.cpp) |
| [Manhattan_MST](../../04_Graphs/Manhattan_MST.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/04_Graphs/Manhattan_MST.cpp) |
| [Matrix_Tree](../../04_Graphs/Matrix_Tree.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/04_Graphs/Matrix_Tree.cpp) |
| [Max_Clique](../../04_Graphs/Max_Clique.cpp) | local tests | Not recorded | reviewed source comparison | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/04_Graphs/Max_Clique.cpp) |
| [Max_Flow_Dinic](../../04_Graphs/Max_Flow_Dinic.cpp) | online AC | own + fix | archived origin claim; comparison pending | [919f71a](https://github.com/Ahmad-Faraj/CP-Template/blob/919f71a6451640680e81d0958e155da7ea328b4e/Graph/Flow/Dinic.cpp) |
| [Min_Cost_Max_Flow](../../04_Graphs/Min_Cost_Max_Flow.cpp) | online AC | own + guard | archived origin claim; comparison pending | [919f71a](https://github.com/Ahmad-Faraj/CP-Template/blob/919f71a6451640680e81d0958e155da7ea328b4e/Graph/Flow/MCMF.cpp) |
| [Min_Mean_Cycle](../../04_Graphs/Min_Mean_Cycle.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/04_Graphs/Min_Mean_Cycle.cpp) |
| [Minimum_Diameter_Spanning_Tree](../../04_Graphs/Minimum_Diameter_Spanning_Tree.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/04_Graphs/Minimum_Diameter_Spanning_Tree.cpp) |
| [Online_Bridges](../../04_Graphs/Online_Bridges.cpp) | online AC | own + fix | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/mazen/Online_Bridges.cpp) |
| [Prim_MST](../../04_Graphs/Prim_MST.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/04_Graphs/Prim_MST.cpp) |
| [Replacement_Paths](../../04_Graphs/Replacement_Paths.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/04_Graphs/Replacement_Paths.cpp) |
| [Residue_Dijkstra](../../04_Graphs/Residue_Dijkstra.cpp) | local tests | Not recorded | external origin not recorded | [d9a428f](https://github.com/Ahmad-Faraj/CP-Template/blob/d9a428fdc3ce14cacfe47f55ff587a57e435357a/04_Graphs/Residue_Dijkstra.cpp) |
| [SCC_Tarjan](../../04_Graphs/SCC_Tarjan.cpp) | official data | normalize version | archived origin claim; comparison pending | [22a3ab6](https://github.com/Ahmad-Faraj/CP-Template/blob/22a3ab63fe5000f94b50fe9706a21a1b9b716bd5/04_Graphs/SCC_Tarjan.cpp) |
| [SPFA](../../04_Graphs/SPFA.cpp) | online AC | normalize version | archived origin claim; comparison pending | [685fb38](https://github.com/Ahmad-Faraj/CP-Template/blob/685fb387c43ec37f864fdf5bd83257f878ea9227/Graph/SPFA.cpp) |
| [Stable_Marriage](../../04_Graphs/Stable_Marriage.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/04_Graphs/Stable_Marriage.cpp) |
| [Steiner_Tree](../../04_Graphs/Steiner_Tree.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/04_Graphs/Steiner_Tree.cpp) |
| [Stoer_Wagner](../../04_Graphs/Stoer_Wagner.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/04_Graphs/Stoer_Wagner.cpp) |
| [Strong_Orientation](../../04_Graphs/Strong_Orientation.cpp) | online AC | own as a struct | archived origin claim; comparison pending | [0549656](https://github.com/Ahmad-Faraj/CP-Template/blob/05496564d79462c3851febe34a94dd9d32496537/Graph/Strong_Orientation.cpp) |
| [Topological_Sort](../../04_Graphs/Topological_Sort.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/04_Graphs/Topological_Sort.cpp) |
| [Aliens_Trick](../../05_DP/Aliens_Trick.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/05_DP/Aliens_Trick.cpp) |
| [Bitmask_DP_Elevator_Rides](../../05_DP/Bitmask_DP_Elevator_Rides.cpp) | local tests | own | archived origin claim; comparison pending | [9971aed](https://github.com/Ahmad-Faraj/CP-Template/blob/9971aeda1a77f3bd1b15bcad087a790cf1583dc6/DP/minimum%20of%20elevator%20rides.cpp) |
| [Bounded_Knapsack](../../05_DP/Bounded_Knapsack.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/05_DP/Bounded_Knapsack.cpp) |
| [Broken_Profile_DP](../../05_DP/Broken_Profile_DP.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/05_DP/Broken_Profile_DP.cpp) |
| [CHT](../../05_DP/CHT.cpp) | online AC | own + 2 fixes | archived origin claim; comparison pending | [685fb38](https://github.com/Ahmad-Faraj/CP-Template/blob/685fb387c43ec37f864fdf5bd83257f878ea9227/DP/CHT.cpp) |
| [Classic_DP](../../05_DP/Classic_DP.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/05_DP/Classic_DP.cpp) |
| [DP_Over_Divisors](../../05_DP/DP_Over_Divisors.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/05_DP/DP_Over_Divisors.cpp) |
| [Deque_Trick](../../05_DP/Deque_Trick.cpp) | online AC | own | archived origin claim; comparison pending | [b278a87](https://github.com/Ahmad-Faraj/CP-Template/blob/b278a87088f4e3212c3803e89b95edbd7ea4f24b/DP/Deque%20Trick.cpp) |
| [Digit_DP](../../05_DP/Digit_DP.cpp) | local tests | normalize version as `digit_dp(l, r, k)` | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/copy/dp/Digit_DP.cpp) |
| [DnC_Optimization](../../05_DP/DnC_Optimization.cpp) | online AC | own, generic | archived origin claim; comparison pending | [685fb38](https://github.com/Ahmad-Faraj/CP-Template/blob/685fb387c43ec37f864fdf5bd83257f878ea9227/DP/Divide_and_Conquer.cpp) |
| [Dynamic_Submask_Count](../../05_DP/Dynamic_Submask_Count.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/05_DP/Dynamic_Submask_Count.cpp) |
| [Hamiltonian_Paths](../../05_DP/Hamiltonian_Paths.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/05_DP/Hamiltonian_Paths.cpp) |
| [Hirschberg](../../05_DP/Hirschberg.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/05_DP/Hirschberg.cpp) |
| [Knuth_Optimization](../../05_DP/Knuth_Optimization.cpp) | online AC | own, generic | archived origin claim; comparison pending | [685fb38](https://github.com/Ahmad-Faraj/CP-Template/blob/685fb387c43ec37f864fdf5bd83257f878ea9227/DP/Knuth.cpp) |
| [LIS](../../05_DP/LIS.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/05_DP/LIS.cpp) |
| [Li_Chao_Persistent](../../05_DP/Li_Chao_Persistent.cpp) | online AC | Shohag (Hamza's had a leaf-overwrite bug: lines y=-2x+1, 2x, 2x+2 on [0,2): query(0)=1 want 0) | reviewed source comparison | [8f14cb0](https://github.com/Ahmad-Faraj/CP-Template/blob/8f14cb083ba21b2cf76bc354f8d9c74bc5062dbd/05_DP/Li_Chao_Persistent.cpp) |
| [Li_Chao_Tree](../../05_DP/Li_Chao_Tree.cpp) | official data | own + fix | archived origin claim; comparison pending | [685fb38](https://github.com/Ahmad-Faraj/CP-Template/blob/685fb387c43ec37f864fdf5bd83257f878ea9227/DP/Li_Chao_Tree.cpp) |
| [Line_Container](../../05_DP/Line_Container.cpp) | official data | Not recorded | reviewed source comparison | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/05_DP/Line_Container.cpp) |
| [Min_Plus_Convex](../../05_DP/Min_Plus_Convex.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/05_DP/Min_Plus_Convex.cpp) |
| [Product_At_Least_K](../../05_DP/Product_At_Least_K.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/05_DP/Product_At_Least_K.cpp) |
| [SOS](../../05_DP/SOS.cpp) | online AC | own | archived origin claim; comparison pending | [685fb38](https://github.com/Ahmad-Faraj/CP-Template/blob/685fb387c43ec37f864fdf5bd83257f878ea9227/DP/SOS.cpp) |
| [Slope_Trick](../../05_DP/Slope_Trick.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/05_DP/Slope_Trick.cpp) |
| [Subset_Convolution](../../05_DP/Subset_Convolution.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/05_DP/Subset_Convolution.cpp) |
| [Subset_Sum_Bitset](../../05_DP/Subset_Sum_Bitset.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/05_DP/Subset_Sum_Bitset.cpp) |
| [Tree_Knapsack](../../05_DP/Tree_Knapsack.cpp) | local tests | Not recorded | external origin not recorded | [d9a428f](https://github.com/Ahmad-Faraj/CP-Template/blob/d9a428fdc3ce14cacfe47f55ff587a57e435357a/05_DP/Tree_Knapsack.cpp) |
| [Weighted_Job_Scheduling](../../05_DP/Weighted_Job_Scheduling.cpp) | online AC | own + fixes, as max_profit(jobs) | archived origin claim; comparison pending | [107cae8](https://github.com/Ahmad-Faraj/CP-Template/blob/107cae859aa6261483f04fb14d801f99625a4f92/DP/Weighted%20Job%20Scheduling.cpp) |
| [XOR_Equation](../../05_DP/XOR_Equation.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/05_DP/XOR_Equation.cpp) |
| [Aho_Corasick](../../06_Strings/Aho_Corasick.cpp) | online AC | own + trivial fixes | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/full/Strings/Aho_Corasick.cpp) |
| [Aho_Corasick_Automaton](../../06_Strings/Aho_Corasick_Automaton.cpp) | official data | cp-algorithms | reviewed source comparison | [8f14cb0](https://github.com/Ahmad-Faraj/CP-Template/blob/8f14cb083ba21b2cf76bc354f8d9c74bc5062dbd/06_Strings/Aho_Corasick_Automaton.cpp) |
| [Aho_Corasick_Dynamic](../../06_Strings/Aho_Corasick_Dynamic.cpp) | online AC | own + trivial fixes | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/full/Strings/Aho_Corasick_Dynamic.cpp) |
| [Aho_Corasick_Intervals](../../06_Strings/Aho_Corasick_Intervals.cpp) | online AC | own + fixes | archived origin claim; comparison pending | [99fbe02](https://github.com/Ahmad-Faraj/CP-Template/blob/99fbe02a021214679e920bd8d2f0aae07e8ad46e/Strings/Aho_with_delete.cpp) |
| [All_Substring_LCS](../../06_Strings/All_Substring_LCS.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/06_Strings/All_Substring_LCS.cpp) |
| [Bitset_LCS](../../06_Strings/Bitset_LCS.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/06_Strings/Bitset_LCS.cpp) |
| [Bitset_Matching](../../06_Strings/Bitset_Matching.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/06_Strings/Bitset_Matching.cpp) |
| [Booth](../../06_Strings/Booth.cpp) | online AC | own, headers | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/full/Strings/Booth.cpp) |
| [Cyclic_LCS](../../06_Strings/Cyclic_LCS.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/06_Strings/Cyclic_LCS.cpp) |
| [De_Bruijn](../../06_Strings/De_Bruijn.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/06_Strings/De_Bruijn.cpp) |
| [Distinct_Substrings_Range](../../06_Strings/Distinct_Substrings_Range.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/06_Strings/Distinct_Substrings_Range.cpp) |
| [Hashing](../../06_Strings/Hashing.cpp) | online AC | own + fixes | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/full/Strings/Hash.cpp) |
| [Hashing_2D](../../06_Strings/Hashing_2D.cpp) | local tests | own file + trivial fixes | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/full/Strings/Hash_2D.cpp) |
| [Hashing_Dynamic](../../06_Strings/Hashing_Dynamic.cpp) | online AC | own file + trivial fixes | archived origin claim; comparison pending | [919f71a](https://github.com/Ahmad-Faraj/CP-Template/blob/919f71a6451640680e81d0958e155da7ea328b4e/Strings/Hash_Dynamic.cpp) |
| [Hashing_Lazy_Segment_Tree](../../06_Strings/Hashing_Lazy_Segment_Tree.cpp) | local tests | own file + trivial fixes (+ equal() from normalize) | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/full/Strings/Hash_LazySegmentTree.cpp) |
| [Hashing_Updates_Reverse](../../06_Strings/Hashing_Updates_Reverse.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/06_Strings/Hashing_Updates_Reverse.cpp) |
| [KMP](../../06_Strings/KMP.cpp) | online AC | own + KMP_2 merged + fixes | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/full/Strings/KMP.cpp) |
| [KMP_Automaton](../../06_Strings/KMP_Automaton.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/06_Strings/KMP_Automaton.cpp) |
| [Lyndon](../../06_Strings/Lyndon.cpp) | local tests | Not recorded | reviewed source comparison | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/06_Strings/Lyndon.cpp) |
| [Manacher](../../06_Strings/Manacher.cpp) | official data | own, cleaned | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/full/Strings/Manachers.cpp) |
| [Palindrome_Factorization](../../06_Strings/Palindrome_Factorization.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/06_Strings/Palindrome_Factorization.cpp) |
| [Palindrome_Range_Queries](../../06_Strings/Palindrome_Range_Queries.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/06_Strings/Palindrome_Range_Queries.cpp) |
| [Palindromic_Tree](../../06_Strings/Palindromic_Tree.cpp) | official data | own, main removed, build() added | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/full/Strings/Palindromic_Tree.cpp) |
| [String_Period_Tools](../../06_Strings/String_Period_Tools.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/06_Strings/String_Period_Tools.cpp) |
| [Subsequence_Automaton](../../06_Strings/Subsequence_Automaton.cpp) | local tests | Not recorded | external origin not recorded | [d9a428f](https://github.com/Ahmad-Faraj/CP-Template/blob/d9a428fdc3ce14cacfe47f55ff587a57e435357a/06_Strings/Subsequence_Automaton.cpp) |
| [Suffix_Array](../../06_Strings/Suffix_Array.cpp) | official data | own + fixes | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/full/Strings/Suffix_Array.cpp) |
| [Suffix_Array_Integers](../../06_Strings/Suffix_Array_Integers.cpp) | official data | own + trivial fixes | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/full/Strings/Suffix_Array_Int.cpp) |
| [Suffix_Array_Queries](../../06_Strings/Suffix_Array_Queries.cpp) | official data | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/06_Strings/Suffix_Array_Queries.cpp) |
| [Suffix_Automaton](../../06_Strings/Suffix_Automaton.cpp) | official data | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/06_Strings/Suffix_Automaton.cpp) |
| [Trie](../../06_Strings/Trie.cpp) | online AC | normalize version | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/copy/strings/Trie.cpp) |
| [Wildcard_Matching](../../06_Strings/Wildcard_Matching.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/06_Strings/Wildcard_Matching.cpp) |
| [XOR_Hashing](../../06_Strings/XOR_Hashing.cpp) | online AC | normalize struct form | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/full/Strings/XOR_Hashing.cpp) |
| [Z_Function](../../06_Strings/Z_Function.cpp) | official data | own + fixes | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/full/Strings/Z-Algo.cpp) |
| [Barrett](../../07_Math/Barrett.cpp) | local tests | Not recorded | reviewed source comparison | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/07_Math/Barrett.cpp) |
| [Berlekamp_Massey](../../07_Math/Berlekamp_Massey.cpp) | local tests | Not recorded | reviewed source comparison | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/07_Math/Berlekamp_Massey.cpp) |
| [Binomial_Prefix_Queries](../../07_Math/Binomial_Prefix_Queries.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/07_Math/Binomial_Prefix_Queries.cpp) |
| [Binomial_Sums](../../07_Math/Binomial_Sums.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/07_Math/Binomial_Sums.cpp) |
| [CRT](../../07_Math/CRT.cpp) | online AC | normalize version | archived origin claim; comparison pending | [22a3ab6](https://github.com/Ahmad-Faraj/CP-Template/blob/22a3ab63fe5000f94b50fe9706a21a1b9b716bd5/07_Math/CRT.cpp) |
| [Combinatorics](../../07_Math/Combinatorics.cpp) | official data | own + fixes | archived origin claim; comparison pending | [62593b5](https://github.com/Ahmad-Faraj/CP-Template/blob/62593b56d9aadd23c6a91b21de44d3646e7fcb54/Math/Combinatorics.cpp) |
| [Differentiation](../../07_Math/Differentiation.cpp) | local tests | own | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Math/Calculus/Differentiation.cpp) |
| [Discrete_Log](../../07_Math/Discrete_Log.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/07_Math/Discrete_Log.cpp) |
| [Divisors_And_Factors](../../07_Math/Divisors_And_Factors.cpp) | online AC | own + one-line fixes | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Number_Theory/Divs_and_Factors.cpp) |
| [Du_Sieve](../../07_Math/Du_Sieve.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/07_Math/Du_Sieve.cpp) |
| [Euler_Phi](../../07_Math/Euler_Phi.cpp) | online AC | own, defensive i <= n/i | archived origin claim; comparison pending | [62593b5](https://github.com/Ahmad-Faraj/CP-Template/blob/62593b56d9aadd23c6a91b21de44d3646e7fcb54/Math/Phi.cpp) |
| [Expected_Value](../../07_Math/Expected_Value.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/07_Math/Expected_Value.cpp) |
| [Exponentiation](../../07_Math/Exponentiation.cpp) | online AC | own + fixes | archived origin claim; comparison pending | [62593b5](https://github.com/Ahmad-Faraj/CP-Template/blob/62593b56d9aadd23c6a91b21de44d3646e7fcb54/Math/Exponentiation.cpp) |
| [Extended_GCD](../../07_Math/Extended_GCD.cpp) | online AC | own, ll | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Number_Theory/Exctended_GCD.cpp) |
| [FFT](../../07_Math/FFT.cpp) | official data | own + precomputed roots (from main's FFT_Mod) | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Math/Convolution/FFT.cpp) |
| [FWHT](../../07_Math/FWHT.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/07_Math/FWHT.cpp) |
| [Factoradic](../../07_Math/Factoradic.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/07_Math/Factoradic.cpp) |
| [Faulhaber](../../07_Math/Faulhaber.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/07_Math/Faulhaber.cpp) |
| [Fibonacci](../../07_Math/Fibonacci.cpp) | local tests | own + modulus | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Number_Theory/Fib.cpp) |
| [Floor_Sum](../../07_Math/Floor_Sum.cpp) | local tests | Not recorded | reviewed source comparison | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/07_Math/Floor_Sum.cpp) |
| [Freivalds](../../07_Math/Freivalds.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/07_Math/Freivalds.cpp) |
| [Gaussian_Elimination](../../07_Math/Gaussian_Elimination.cpp) | online AC | normalize version (Gauss + Gauss_XOR) | archived origin claim; comparison pending | [3b46333](https://github.com/Ahmad-Faraj/CP-Template/blob/3b46333a5f8eaa3bc6361e1e06867b30da42f2c2/Math/Gaussian_Elimination.cpp) |
| [Gaussian_Elimination_Mod](../../07_Math/Gaussian_Elimination_Mod.cpp) | official data | Shohag modular Gauss + KACTL inverse | reviewed source comparison | [ccf2f42](https://github.com/Ahmad-Faraj/CP-Template/blob/ccf2f429a79633ed589d3534506c7f06fa45789f/07_Math/Gaussian_Elimination_Mod.cpp) |
| [Graph_Counting](../../07_Math/Graph_Counting.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/07_Math/Graph_Counting.cpp) |
| [Harmonic_Blocks](../../07_Math/Harmonic_Blocks.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/07_Math/Harmonic_Blocks.cpp) |
| [Inclusion_Exclusion](../../07_Math/Inclusion_Exclusion.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/07_Math/Inclusion_Exclusion.cpp) |
| [Integer_Roots](../../07_Math/Integer_Roots.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/07_Math/Integer_Roots.cpp) |
| [Integration](../../07_Math/Integration.cpp) | local tests | own | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Math/Calculus/Integration.cpp) |
| [LDE_All_Solutions](../../07_Math/LDE_All_Solutions.cpp) | online AC | own + zero-coefficient cases | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Number_Theory/LDE/LDE_all_sol.cpp) |
| [LDE_N_Vars](../../07_Math/LDE_N_Vars.cpp) | local tests | own + one-line guard | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Number_Theory/LDE/LDE_n_vars.cpp) |
| [LDE_N_Vars_Non_Negative](../../07_Math/LDE_N_Vars_Non_Negative.cpp) | online AC | own | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Number_Theory/LDE/LDE_n_vars_nonneg.cpp) |
| [Lagrange_Interpolation](../../07_Math/Lagrange_Interpolation.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/07_Math/Lagrange_Interpolation.cpp) |
| [Linear_Sieve](../../07_Math/Linear_Sieve.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/07_Math/Linear_Sieve.cpp) |
| [Lucas](../../07_Math/Lucas.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/07_Math/Lucas.cpp) |
| [Matrix_Power](../../07_Math/Matrix_Power.cpp) | official data | Mazen + Matrix_Jumper | archived origin claim; comparison pending | [8f14cb0](https://github.com/Ahmad-Faraj/CP-Template/blob/8f14cb083ba21b2cf76bc354f8d9c74bc5062dbd/07_Math/Matrix_Power.cpp) |
| [Mod_Arithmetic](../../07_Math/Mod_Arithmetic.cpp) | online AC | macros -> functions | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Number_Theory/Mod_Arith.cpp) |
| [Mod_Int](../../07_Math/Mod_Int.cpp) | online AC | 7oSkaaa (other/hossam) + fixes (negatives kept negative; += int unreduced; negative power returned 1) | archived origin claim; comparison pending | [8f14cb0](https://github.com/Ahmad-Faraj/CP-Template/blob/8f14cb083ba21b2cf76bc354f8d9c74bc5062dbd/07_Math/Mod_Int.cpp) |
| [Modular_AP_Tools](../../07_Math/Modular_AP_Tools.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/07_Math/Modular_AP_Tools.cpp) |
| [NTT](../../07_Math/NTT.cpp) | official data | own | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Math/Convolution/NTT.cpp) |
| [NTT_Any_Mod](../../07_Math/NTT_Any_Mod.cpp) | official data | own as struct, modulus a parameter | archived origin claim; comparison pending | [52cec2a](https://github.com/Ahmad-Faraj/CP-Template/blob/52cec2ab90e46bcdb38898303a04d93ed69c0b5a/Math/Convolution/NTT_With_any_MOD.cpp) |
| [Partitions](../../07_Math/Partitions.cpp) | official data | Shohag "Partition Function" (plain ll) | reviewed source comparison | [8842a35](https://github.com/Ahmad-Faraj/CP-Template/blob/8842a35fb3f420a07f30cd25814929173b96eee8/07_Math/Partitions.cpp) |
| [Pisano_Period](../../07_Math/Pisano_Period.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/07_Math/Pisano_Period.cpp) |
| [Poly_Inverse](../../07_Math/Poly_Inverse.cpp) | official data | Shohag inverse on repo NTT | reviewed source comparison | [8f14cb0](https://github.com/Ahmad-Faraj/CP-Template/blob/8f14cb083ba21b2cf76bc354f8d9c74bc5062dbd/07_Math/Poly_Inverse.cpp) |
| [Poly_Ops](../../07_Math/Poly_Ops.cpp) | official data | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/07_Math/Poly_Ops.cpp) |
| [Prime_Counting](../../07_Math/Prime_Counting.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/07_Math/Prime_Counting.cpp) |
| [Primitive_Root](../../07_Math/Primitive_Root.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/07_Math/Primitive_Root.cpp) |
| [Pythagorean_Triples](../../07_Math/Pythagorean_Triples.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/07_Math/Pythagorean_Triples.cpp) |
| [Sieve](../../07_Math/Sieve.cpp) | official data | normalize version | archived origin claim; comparison pending | [22a3ab6](https://github.com/Ahmad-Faraj/CP-Template/blob/22a3ab63fe5000f94b50fe9706a21a1b9b716bd5/07_Math/Sieve.cpp) |
| [Stern_Brocot](../../07_Math/Stern_Brocot.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/07_Math/Stern_Brocot.cpp) |
| [Stirling_Bell](../../07_Math/Stirling_Bell.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/07_Math/Stirling_Bell.cpp) |
| [Subset_Sum_Count](../../07_Math/Subset_Sum_Count.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/07_Math/Subset_Sum_Count.cpp) |
| [Sum_Of_Two_Squares](../../07_Math/Sum_Of_Two_Squares.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/07_Math/Sum_Of_Two_Squares.cpp) |
| [Tonelli_Shanks](../../07_Math/Tonelli_Shanks.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/07_Math/Tonelli_Shanks.cpp) |
| [XOR_Basis](../../07_Math/XOR_Basis.cpp) | online AC | normalize version + features of both | archived origin claim; comparison pending | [22a3ab6](https://github.com/Ahmad-Faraj/CP-Template/blob/22a3ab63fe5000f94b50fe9706a21a1b9b716bd5/07_Math/XOR_Basis.cpp) |
| [XOR_Basis_Range](../../07_Math/XOR_Basis_Range.cpp) | online AC | Not recorded | external origin not recorded | [22a3ab6](https://github.com/Ahmad-Faraj/CP-Template/blob/22a3ab63fe5000f94b50fe9706a21a1b9b716bd5/07_Math/XOR_Basis_Range.cpp) |
| [Games_On_Graph](../../08_Game_Theory/Games_On_Graph.cpp) | online AC | own as struct | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/full/game_theory/games_on_graph.cpp) |
| [Hackenbush](../../08_Game_Theory/Hackenbush.cpp) | online AC | normalize version | archived origin claim; comparison pending | [52cec2a](https://github.com/Ahmad-Faraj/CP-Template/blob/52cec2ab90e46bcdb38898303a04d93ed69c0b5a/Game_Theory/Hackenbush.cpp) |
| [Impartial_Games](../../08_Game_Theory/Impartial_Games.cpp) | online AC | own correct parts + normalize Grundy | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/full/game_theory/impartial_games.cpp) |
| [Matching_Game](../../08_Game_Theory/Matching_Game.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/04_Graphs/General_Matching.cpp) |
| [Nim_Variants](../../08_Game_Theory/Nim_Variants.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/08_Game_Theory/Nim_Variants.cpp) |
| [Super_Win_Lose](../../08_Game_Theory/Super_Win_Lose.cpp) | local tests | own, as a struct | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/faraj/game_theory/super_win_lose.cpp) |
| [Wythoff](../../08_Game_Theory/Wythoff.cpp) | local tests | own + exact floor_k_phi from normalize | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/faraj/game_theory/wythoff.cpp) |
| [Circles](../../09_Geometry/Circles.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/09_Geometry/Circles.cpp) |
| [Closest_Pair](../../09_Geometry/Closest_Pair.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/09_Geometry/Closest_Pair.cpp) |
| [Convex_Hull](../../09_Geometry/Convex_Hull.cpp) | official data | own, header | archived origin claim; comparison pending | [685fb38](https://github.com/Ahmad-Faraj/CP-Template/blob/685fb387c43ec37f864fdf5bd83257f878ea9227/Geometry/Convex_Hull.cpp) |
| [Convex_Hull_2](../../09_Geometry/Convex_Hull_2.cpp) | official data | own + small fixes | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/other/mazen/Geometry/ConvexHull.cpp) |
| [Convex_Polygon_Tools](../../09_Geometry/Convex_Polygon_Tools.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/09_Geometry/Convex_Polygon_Tools.cpp) |
| [Geometry_Lib](../../09_Geometry/Geometry_Lib.cpp) | online AC | own + 2 fixes | archived origin claim; comparison pending | [685fb38](https://github.com/Ahmad-Faraj/CP-Template/blob/685fb387c43ec37f864fdf5bd83257f878ea9227/Geometry/Geometry.cpp) |
| [Half_Plane_Intersection](../../09_Geometry/Half_Plane_Intersection.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/09_Geometry/Half_Plane_Intersection.cpp) |
| [Line_Sweep_Rectangles](../../09_Geometry/Line_Sweep_Rectangles.cpp) | official data | own algorithm as Rect_Union::area | archived origin claim; comparison pending | [ff76c91](https://github.com/Ahmad-Faraj/CP-Template/blob/ff76c916ff8cd1c5ade3597819a4d0844fe5c149/Geometry/Line_sweep.cpp) |
| [Max_Manhattan_Distance](../../09_Geometry/Max_Manhattan_Distance.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/09_Geometry/Max_Manhattan_Distance.cpp) |
| [Pick_And_Lattice](../../09_Geometry/Pick_And_Lattice.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/09_Geometry/Pick_And_Lattice.cpp) |
| [Points_And_Polygons](../../09_Geometry/Points_And_Polygons.cpp) | online AC | own, header | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Geomatry/Points_and_Polygons.cpp) |
| [Segment_Intersections](../../09_Geometry/Segment_Intersections.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/09_Geometry/Segment_Intersections.cpp) |
| [Triangle_Tools](../../09_Geometry/Triangle_Tools.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/09_Geometry/Triangle_Tools.cpp) |
| [All_Permutations](../../10_Misc/All_Permutations.cpp) | local tests | own, printing -> visitor | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Number_Theory/Permutation.cpp) |
| [Bases](../../10_Misc/Bases.cpp) | local tests | own + fixes | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Number_Theory/Misc/Bases.cpp) |
| [Big_Int](../../10_Misc/Big_Int.cpp) | official data | own + fixes | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Misc/Big_Int.cpp) |
| [Bit_Tricks](../../10_Misc/Bit_Tricks.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/10_Misc/Bit_Tricks.cpp) |
| [Bits](../../10_Misc/Bits.cpp) | local tests | macros -> functions | archived origin claim; comparison pending | [62593b5](https://github.com/Ahmad-Faraj/CP-Template/blob/62593b56d9aadd23c6a91b21de44d3646e7fcb54/Misc/Bits.cpp) |
| [Coordinate_Compression](../../10_Misc/Coordinate_Compression.cpp) | online AC | normalize version | archived origin claim; comparison pending | [22a3ab6](https://github.com/Ahmad-Faraj/CP-Template/blob/22a3ab63fe5000f94b50fe9706a21a1b9b716bd5/10_Misc/Coordinate_Compression.cpp) |
| [Dates](../../10_Misc/Dates.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/10_Misc/Dates.cpp) |
| [Expression_Parsing](../../10_Misc/Expression_Parsing.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/10_Misc/Expression_Parsing.cpp) |
| [Fast_IO](../../10_Misc/Fast_IO.cpp) | online AC | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/10_Misc/Fast_IO.cpp) |
| [Fraction](../../10_Misc/Fraction.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/10_Misc/Fraction.cpp) |
| [Fractional_Programming](../../10_Misc/Fractional_Programming.cpp) | local tests | Not recorded | external origin not recorded | [d9a428f](https://github.com/Ahmad-Faraj/CP-Template/blob/d9a428fdc3ce14cacfe47f55ff587a57e435357a/10_Misc/Fractional_Programming.cpp) |
| [Gray_Code](../../10_Misc/Gray_Code.cpp) | local tests | own, g/rev_g -> gray/rev_gray | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Misc/Gray_Code.cpp) |
| [Inversions](../../10_Misc/Inversions.cpp) | online AC | own + one fix | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Misc/Inversions.cpp) |
| [Josephus](../../10_Misc/Josephus.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/10_Misc/Josephus.cpp) |
| [Knight_Moves](../../10_Misc/Knight_Moves.cpp) | local tests | Not recorded | external origin not recorded | [e435320](https://github.com/Ahmad-Faraj/CP-Template/blob/e43532005d5ab4aed82dafbcfd5dc01de4ca5830/10_Misc/Knight_Moves.cpp) |
| [Logarithmic_Subarray_Aggregator](../../10_Misc/Logarithmic_Subarray_Aggregator.cpp) | online AC | own, generic op | archived origin claim; comparison pending | [82518ee](https://github.com/Ahmad-Faraj/CP-Template/blob/82518ee07c027fe12bf58f5c23013c7a9ee0bacc/Misc/Logarithmic%20Subarray%20Aggregator.cpp) |
| [Meet_In_The_Middle](../../10_Misc/Meet_In_The_Middle.cpp) | online AC | own | archived origin claim; comparison pending | [0549656](https://github.com/Ahmad-Faraj/CP-Template/blob/05496564d79462c3851febe34a94dd9d32496537/Misc/Meet_in_the_Middle.cpp) |
| [Misc_Helpers](../../10_Misc/Misc_Helpers.cpp) | local tests | own + fixes | archived origin claim; comparison pending | [06f95af](https://github.com/Ahmad-Faraj/CP-Template/blob/06f95af04f0ef86225ba2c2033f80ad20f27cf1a/Number_Theory/Misc.cpp) |
| [Negative_Base](../../10_Misc/Negative_Base.cpp) | local tests | Not recorded | external origin not recorded | [2d1dc9b](https://github.com/Ahmad-Faraj/CP-Template/blob/2d1dc9b00f8da10759b62693031ca4832e3a6cb9/10_Misc/Negative_Base.cpp) |
| [Permutation_Cycles](../../10_Misc/Permutation_Cycles.cpp) | online AC | own + fixes | archived origin claim; comparison pending | [0549656](https://github.com/Ahmad-Faraj/CP-Template/blob/05496564d79462c3851febe34a94dd9d32496537/Misc/Permutation_Cycles.cpp) |
| [Random](../../10_Misc/Random.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/10_Misc/Random.cpp) |
| [Ternary_Search](../../10_Misc/Ternary_Search.cpp) | local tests | Not recorded | external origin not recorded | [56a7c44](https://github.com/Ahmad-Faraj/CP-Template/blob/56a7c44fdf3ea6271bde8577395c092209a450f8/10_Misc/Ternary_Search.cpp) |
