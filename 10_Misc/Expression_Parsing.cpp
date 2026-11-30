// Use when: evaluate a formula string with + - * / % ^, brackets and unary minus.
// Usage: Expression_Parsing<ll>::evaluate("2*(3+-4)^2"); Expression_Parsing<double> for reals
//        2^3^2 = 2^9, -2^2 = -4. EDIT apply() / precedence() for new operators.
// Note: x / 0 and x % 0 crash, overflow and syntax are not checked.

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <class T> struct Expression_Parsing {
    static int precedence(char op) { // unary minus / plus sit at 3: above * /, below ^
        if (op == '+' || op == '-') return 1;
        if (op == '*' || op == '/' || op == '%') return 2;
        if (op == 'u' || op == 'p') return 3;
        if (op == '^') return 4;
        return 0;
    }
    static bool unary(char op) { return op == 'u' || op == 'p'; }

    static T apply(char op, T a, T b) {
        if (op == '+') return a + b;
        if (op == '-') return a - b;
        if (op == '*') return a * b;
        if (op == '/') return a / b;
        if constexpr (is_integral_v<T>) {
            if (op == '%') return a % b;
            if (op == '^') {
                T r = 1;
                for (; b > 0; b >>= 1, a *= a)
                    if (b & 1) r *= a;
                return r;
            }
        } else {
            if (op == '%') return fmod(a, b);
            if (op == '^') return pow(a, b);
        }
        return 0;
    }

    static void collapse(vector<T> &vals, vector<char> &ops) {
        char op = ops.back();
        ops.pop_back();
        if (unary(op)) {
            if (op == 'u') vals.back() = -vals.back();
            return;
        }
        T b = vals.back();
        vals.pop_back();
        vals.back() = apply(op, vals.back(), b);
    }

    static T evaluate(const string &s) {
        vector<T> vals;
        vector<char> ops;
        bool expect_operand = true; // a '-' here is unary
        for (size_t i = 0; i < s.size(); i++) {
            char c = s[i];
            if (isspace((unsigned char)c)) continue;
            if (isdigit((unsigned char)c) || c == '.') {
                size_t j = i;
                while (j < s.size() && (isdigit((unsigned char)s[j]) || s[j] == '.')) j++;
                string tok = s.substr(i, j - i);
                if constexpr (is_integral_v<T>) vals.push_back((T)stoll(tok));
                else vals.push_back((T)stold(tok));
                i = j - 1;
                expect_operand = false;
            } else if (c == '(') {
                ops.push_back('(');
                expect_operand = true;
            } else if (c == ')') {
                while (!ops.empty() && ops.back() != '(') collapse(vals, ops);
                if (!ops.empty()) ops.pop_back();
                expect_operand = false;
            } else {
                char op = c;
                if (expect_operand && (c == '-' || c == '+')) op = c == '-' ? 'u' : 'p';
                if (!unary(op)) { // a prefix operator never pops: its operand is not read yet
                    while (!ops.empty() && ops.back() != '(') {
                        int pt = precedence(ops.back()), pc = precedence(op);
                        if (pt > pc || (pt == pc && op != '^')) collapse(vals, ops);
                        else break;
                    }
                }
                ops.push_back(op);
                expect_operand = true;
            }
        }
        while (!ops.empty()) collapse(vals, ops);
        return vals.empty() ? T(0) : vals.back();
    }
};
