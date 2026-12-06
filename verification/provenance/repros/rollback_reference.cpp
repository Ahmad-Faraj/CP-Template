// Compare the pinned old reference with the current template without editing either.
// Default: current template. Override SOURCE_PATH to include the reference instead.
#ifndef SOURCE_PATH
#define SOURCE_PATH "../../../01_Data_Structures/DSU_Rollback.cpp"
#endif
#include SOURCE_PATH

int main() {
    DSU d(4);
    d.join(1, 2); // {1,2}, {3}, {4}
    d.join(3, 4); // {1,2}, {3,4}
    d.join(1, 3); // {1,2,3,4}
    d.find(4);    // must not leave an unlogged path-compression change
    d.rollback(1); // undo only join(1,3): {1,2}, {3,4}
    bool a = d.same(3, 4), b = d.same(1, 4);
    std::cout << a << ' ' << b << '\n'; // expected: 1 0
    return a && !b ? 0 : 1;
}
