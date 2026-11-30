// Use when:
//   - cover / delete / mark the parts of a text matched by dictionary words
//   - dp over the text where a piece [start, end] must be a dictionary word
// Note: intervals 0-based inclusive, sorted by end; equal patterns give one interval.
//       search is O(|text| max |p|): fine for |p| <= ~100.

#include <bits/stdc++.h>
using namespace std;

struct Aho {
    struct Node {
        Node *fail = nullptr;
        Node *child[26];
        int patIdx = -1;
        vector<char> chars;
        Node() { memset(child, 0, sizeof child); }
        ~Node() {
            for (auto c : chars) delete child[(int)c];
        }
    };

    Node *root;
    Aho() { root = new Node(); }
    Aho(const vector<string> &patterns) {
        root = new Node();
        for (int i = 0; i < (int)patterns.size(); i++) insert(patterns[i], i);
        build();
    }
    Aho(const Aho &) = delete;
    Aho &operator=(const Aho &) = delete;
    ~Aho() { delete root; }

    void insert(const string &s, int idx) { // add pattern s with id idx
        Node *cur = root;
        for (int i = 0; i < (int)s.size(); i++) {
            int c = s[i] - 'a';
            if (!cur->child[c]) {
                cur->child[c] = new Node();
                cur->chars.push_back(c);
            }
            cur = cur->child[c];
        }
        cur->patIdx = idx;
    }

    void build() { // call once after the last insert
        queue<Node *> q;
        for (int i = 0; i < 26; i++) {
            if (root->child[i]) {
                root->child[i]->fail = root;
                q.push(root->child[i]);
            } else
                root->child[i] = root;
        }
        while (q.size()) {
            Node *cur = q.front();
            q.pop();
            for (int i = 0; i < (int)cur->chars.size(); i++) {
                int c = cur->chars[i];
                Node *next = cur->child[c], *fail = cur->fail;
                while (fail != root && !fail->child[c]) fail = fail->fail;
                next->fail = fail->child[c] ? fail->child[c] : root;
                q.push(next);
            }
        }
    }

    // patterns[idx] gives each interval's length; pass the same vector used to insert
    vector<pair<long long, long long>> search(const string &s, const vector<string> &patterns) {
        vector<pair<long long, long long>> intervals;
        Node *cur = root;
        for (int i = 0; i < (int)s.size(); i++) {
            int c = s[i] - 'a';
            while (cur != root && !cur->child[c]) cur = cur->fail;
            if (cur->child[c]) cur = cur->child[c];
            for (Node *t = cur; t != root; t = t->fail)
                if (t->patIdx != -1)
                    intervals.push_back({i - (long long)patterns[t->patIdx].size() + 1, i});
        }
        return intervals;
    }
};
