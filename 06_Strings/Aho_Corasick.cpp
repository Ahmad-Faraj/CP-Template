// Use when:
//   - many patterns, one text: which patterns occur and where
//   - count the occurrences of each pattern in a text
// Note: 'a'..'z', non-empty patterns. Output can reach |text| sqrt(2 sum |p|) (memory too).

#include <bits/stdc++.h>
using namespace std;

struct AhoCorasick {
    struct Node {
        Node *fail;
        Node *child[26];
        vector<int> patIdx;
        vector<char> chars;
        Node() {
            memset(child, 0, sizeof(child));
            fail = 0;
        }
    };
    Node *root;

    AhoCorasick() { root = new Node(); }

    AhoCorasick(const vector<string> &patterns) {
        root = new Node();
        for (int i = 0; i < (int)patterns.size(); i++) insert(patterns[i], i);
        build();
    }

    void insert(const string &s, int idx) { // add pattern s with id idx
        Node *cur = root;
        for (char ch : s) {
            int c = ch - 'a';
            if (!cur->child[c]) {
                cur->child[c] = new Node();
                cur->chars.push_back(c);
            }
            cur = cur->child[c];
        }
        cur->patIdx.push_back(idx);
    }

    void build() { // call once after the last insert
        queue<Node *> q;
        for (int i = 0; i < 26; i++) {
            if (root->child[i]) root->child[i]->fail = root, q.push(root->child[i]);
            else root->child[i] = root;
        }
        while (!q.empty()) {
            Node *cur = q.front();
            q.pop();
            for (int c : cur->chars) {
                Node *next = cur->child[c], *fail = cur->fail;
                while (fail != root && !fail->child[c]) fail = fail->fail;
                next->fail = fail->child[c] ? fail->child[c] : root;
                for (int j : next->fail->patIdx) next->patIdx.push_back(j);
                q.push(next);
            }
        }
    }

    vector<vector<int>> search(const string &s) { // res[i] = ids of patterns ending at i
        vector<vector<int>> res(s.size());
        Node *cur = root;
        for (int i = 0; i < (int)s.size(); i++) {
            int c = s[i] - 'a';
            while (cur != root && !cur->child[c]) cur = cur->fail;
            if (cur->child[c]) cur = cur->child[c];
            for (int j : cur->patIdx) res[i].push_back(j);
        }
        return res;
    }
};
