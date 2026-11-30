// Use when: sliding-window maximum, "max of the last k elements" as the window advances.
// Usage: Monotonic_Queue<int> q;   // pop() removes the OLDEST element, top() = max
// Note: for a minimum, push -x and negate top().

#include <bits/stdc++.h>
using namespace std;

template <typename T = int> struct Monotonic_Queue {
    vector<T> a;
    vector<int> b;
    int l = 0;

    void push(T val) {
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
    bool empty() { return l >= (int)a.size(); }
};
