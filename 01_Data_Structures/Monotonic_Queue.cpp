// Use when:
//   - sliding-window maximum: the max of every k consecutive elements
//   - DP $dp_i = c_i + \max_{i-k \le j < i} dp_j$ (best of the last k states)
// Note: max only: for a minimum, push -x and negate top().

#include <bits/stdc++.h>
using namespace std;

template <typename T = int> struct Monotonic_Queue {
    vector<T> a;
    vector<int> b;
    int l = 0;

    void push(T val) { // adds val at the back
        int cnt = 0;
        while ((int)a.size() > l && a.back() <= val) {
            cnt += b.back() + 1;
            a.pop_back(), b.pop_back();
        }
        a.push_back(val), b.push_back(cnt);
    }
    T top() { return a[l]; } // max of everything in the queue
    void pop() {             // drop the oldest element
        if (l >= (int)a.size()) return;
        if (b[l] > 0) {
            b[l]--;
            return;
        }
        l++;
    }
    bool empty() { return l >= (int)a.size(); } // returns whether the queue is empty
};
