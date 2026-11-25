#include "nqueens.h"
#include <vector>
#include <utility>

namespace {
int N;
unsigned FULL;
int path[16];
bool mirror;
std::vector<std::vector<int>>* out;

const int KNOWN[13] = {0, 1, 0, 0, 2, 10, 4, 40, 92, 352, 724, 2680, 14200};

inline void emit() {
    out->emplace_back(path, path + N);
    if (mirror) {
        std::vector<int> m(N);
        for (int i = 0; i < N; i++) m[i] = N - 1 - path[i];
        out->push_back(std::move(m));
    }
}

inline unsigned availAt(int r, unsigned cols, unsigned d1, unsigned d2) {
    return FULL & ~(cols | (d1 >> r) | (d2 >> (N - 1 - r)));
}

void dfs(unsigned rows, unsigned cols, unsigned d1, unsigned d2) {
    int r = __builtin_ctz(rows);
    unsigned rest = rows & (rows - 1);
    unsigned avail = availAt(r, cols, d1, d2);
    if (!rest) {
        if (avail) {
            path[r] = __builtin_ctz(avail);
            emit();
        }
        return;
    }
    while (avail) {
        unsigned bit = avail & -avail;
        avail ^= bit;
        int c = __builtin_ctz(bit);
        path[r] = c;
        dfs(rest, cols | bit, d1 | (1u << (r + c)), d2 | (1u << (c - r + N - 1)));
    }
}
}

std::vector<std::vector<int>> solvePreplaced(int n, const std::vector<std::pair<int, int>>& preplaced) {
    std::vector<std::vector<int>> res;
    if (n < 1 || n > 16) return res;
    N = n;
    FULL = (1u << n) - 1;

    int fixedCol[16];
    for (int i = 0; i < n; i++) fixedCol[i] = -1;

    unsigned cols = 0, d1 = 0, d2 = 0;
    bool symmetric = true;
    for (const auto& p : preplaced) {
        int r = p.first, c = p.second;
        if (r < 0 || r >= n || c < 0 || c >= n) return res;
        if (fixedCol[r] >= 0) return res;
        unsigned bc = 1u << c, b1 = 1u << (r + c), b2 = 1u << (c - r + n - 1);
        if ((cols & bc) || (d1 & b1) || (d2 & b2)) return res;
        cols |= bc;
        d1 |= b1;
        d2 |= b2;
        fixedCol[r] = c;
        if (2 * c != n - 1) symmetric = false;
    }

    unsigned rows = 0;
    for (int r = 0; r < n; r++) {
        if (fixedCol[r] >= 0) path[r] = fixedCol[r];
        else rows |= 1u << r;
    }
    if (!rows) {
        res.push_back(std::vector<int>(path, path + n));
        return res;
    }

    out = &res;
    if (preplaced.empty() && n <= 12) res.reserve(KNOWN[n]);

    int r0 = __builtin_ctz(rows);
    unsigned rest = rows & (rows - 1);
    unsigned a0 = availAt(r0, cols, d1, d2);
    for (unsigned a = a0; a; a &= a - 1) {
        int c = __builtin_ctz(a);
        if (symmetric && 2 * c > n - 1) continue;
        mirror = symmetric && 2 * c != n - 1;
        path[r0] = c;
        if (!rest) {
            emit();
            continue;
        }
        dfs(rest, cols | (1u << c), d1 | (1u << (r0 + c)), d2 | (1u << (c - r0 + n - 1)));
    }
    return res;
}