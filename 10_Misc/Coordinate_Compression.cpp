// Use when:
//   - values up to 1e9 index an array / Fenwick tree, but only n <= ~2e5 of them occur
//   - offline sweeps over coordinates: count points below x, events sorted by position
// Note: rank(x) of a value never added is where it WOULD sit (rank(50) = 2): check contains(x).

#include <bits/stdc++.h>
using namespace std;

template <typename T = int> struct Coordinate_Compression {
    vector<T> values;
    bool built = false;

    Coordinate_Compression() {}
    Coordinate_Compression(const vector<T> &v) : values(v) { build(); }

    void add(T x) { // adds a value (duplicates fine); rank() rebuilds itself
        values.push_back(x);
        built = false;
    }

    void add(const vector<T> &v) { // adds every value of v
        values.insert(values.end(), v.begin(), v.end());
        built = false;
    }

    void build() { // sort and drop duplicates; safe to call more than once
        sort(values.begin(), values.end());
        values.erase(unique(values.begin(), values.end()), values.end());
        built = true;
    }

    int rank(T x) { // 0-based position of x among the distinct values
        if (!built) build();
        return (int)(lower_bound(values.begin(), values.end(), x) - values.begin());
    }

    bool contains(T x) { // whether x was ever added; check this before trusting rank()
        if (!built) build();
        auto it = lower_bound(values.begin(), values.end(), x);
        return it != values.end() && *it == x;
    }

    T value_at(int r) { // the original value with this rank, the inverse of rank()
        if (!built) build();
        return values[r];
    }

    vector<int> compress(const vector<T> &v) { // every element replaced by its rank
        if (!built) build();
        vector<int> out;
        out.reserve(v.size());
        for (const T &x : v) out.push_back(rank(x));
        return out;
    }

    int count_below(T x) { // how many distinct values are strictly less than x
        if (!built) build();
        return (int)(lower_bound(values.begin(), values.end(), x) - values.begin());
    }

    int count_at_most(T x) { // how many distinct values are <= x
        if (!built) build();
        return (int)(upper_bound(values.begin(), values.end(), x) - values.begin());
    }

    int size() { // returns the number of distinct values
        if (!built) build();
        return (int)values.size();
    }
};
