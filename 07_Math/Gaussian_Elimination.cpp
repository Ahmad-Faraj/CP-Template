// Use when:
//   - a system like "2x + y = 5, x - y = 1" with real coefficients, n, m up to a few hundred
//   - expected values on a general graph: E[v] = 1 + average of E[neighbours]
//   - lights-out / switch puzzles: each switch flips a set of bits (Gauss_XOR, m <= 64)
// Usage: aug = n rows of m coeffs + rhs; g.kind = 0 none, 1 one, 2 infinitely many
//        Gauss_XOR gx(rows, m), rows[i] = {mask of variables, rhs bit};  gx.solvable, gx.answer
// Note: |v| < EPS counts as zero; scale EPS with the input. Free variables come back as 0.

#include <bits/stdc++.h>
using namespace std;

const double EPS = 1e-9;

enum Solutions { NO_SOLUTION = 0, ONE_SOLUTION = 1, INFINITE_SOLUTIONS = 2 };

struct Gauss {
    int rank = 0;
    double determinant = 0; // only meaningful for a square system
    Solutions kind = NO_SOLUTION;
    vector<double> answer;

    Gauss(vector<vector<double>> aug, int n, int m) {
        answer.assign(m, 0.0);
        vector<int> where(m, -1);
        determinant = 1.0;
        int row = 0;
        for (int col = 0; col < m && row < n; col++) {
            int pivot = row;
            for (int i = row; i < n; i++)
                if (fabs(aug[i][col]) > fabs(aug[pivot][col])) pivot = i;
            if (fabs(aug[pivot][col]) < EPS) {
                determinant = 0;
                continue;
            }
            if (pivot != row) {
                swap(aug[pivot], aug[row]);
                determinant = -determinant;
            }
            determinant *= aug[row][col];
            where[col] = row;
            for (int i = 0; i < n; i++) {
                if (i == row) continue;
                double factor = aug[i][col] / aug[row][col];
                for (int j = col; j <= m; j++) aug[i][j] -= aug[row][j] * factor;
            }
            row++;
        }
        rank = row;
        if (n != m || rank < m) determinant = 0;

        for (int col = 0; col < m; col++)
            if (where[col] != -1) answer[col] = aug[where[col]][m] / aug[where[col]][col];

        for (int i = 0; i < n; i++) {
            double sum = 0;
            for (int j = 0; j < m; j++) sum += answer[j] * aug[i][j];
            if (fabs(sum - aug[i][m]) > EPS) {
                kind = NO_SOLUTION;
                return;
            }
        }
        kind = rank < m ? INFINITE_SOLUTIONS : ONE_SOLUTION;
    }
};

// XOR-linear systems over GF(2): exact
struct Gauss_XOR {
    int rank = 0;
    bool solvable = true;
    vector<int> answer;

    Gauss_XOR(vector<pair<unsigned long long, int>> rows, int m) {
        answer.assign(m, 0);
        vector<int> where(m, -1);
        int row = 0, n = rows.size();
        for (int col = 0; col < m && row < n; col++) {
            int pivot = -1;
            for (int i = row; i < n; i++)
                if (rows[i].first >> col & 1) {
                    pivot = i;
                    break;
                }
            if (pivot == -1) continue;
            swap(rows[pivot], rows[row]);
            where[col] = row;
            for (int i = 0; i < n; i++)
                if (i != row && (rows[i].first >> col & 1)) {
                    rows[i].first ^= rows[row].first;
                    rows[i].second ^= rows[row].second;
                }
            row++;
        }
        rank = row;
        for (int col = 0; col < m; col++)
            if (where[col] != -1) answer[col] = rows[where[col]].second;
        for (int i = 0; i < n; i++)
            if (rows[i].first == 0 && rows[i].second != 0) solvable = false;
    }
};
