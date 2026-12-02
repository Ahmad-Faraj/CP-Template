# Edge-case sweep (2026-11-30)
Brute-force stress harnesses for the 176 templates marked ⚠, one folder per area
(g1 DS+RQ, g2 Trees/Game/Misc, g3 Graphs, g4 DP/Geometry, g5 Strings, g6/g7 Math,
g8 the 2026-12-02 additions).
Each harness includes the template after `#define int long long` and compares against a brute force on
small random and degenerate inputs. Build with sanitizers, e.g. from the repo root:
  g++ -std=c++20 -O1 -fsanitize=address,undefined -I. tests/sweep/g2/t_dominator.cpp -o /tmp/t && /tmp/t
Scope: realistic contest inputs only; speed not checked.
