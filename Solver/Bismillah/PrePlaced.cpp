#include "nqueens.h"
#include <vector>
#include <utility>

struct PreplacedSolver {
    enum { SWITCH_AT = 5 };
    int n;
    unsigned full;
    int path[16];
    bool mirror;
    std::vector<std::vector<int>>* out;

    void emit() {
        out->emplace_back(path, path + n);
        if (mirror) {
            out->emplace_back(path, path + n);
            std::vector<int>& m = out->back();
            for (int i = 0; i < n; i++) m[i] = n - 1 - m[i];
        }
    }

    unsigned availAt(int r, unsigned cols, unsigned d1, unsigned d2) const {
        return full & ~(cols | (d1 >> r) | (d2 >> (n - 1 - r)));
    }

    void plain(unsigned rows, unsigned cols, unsigned d1, unsigned d2) {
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
            plain(rest, cols | bit, d1 | (1u << (r + c)), d2 | (1u << (c - r + n - 1)));
        }
    }

    void dfs(unsigned rows, unsigned cols, unsigned d1, unsigned d2) {
        if (__builtin_popcount(rows) <= SWITCH_AT) {
            plain(rows, cols, d1, d2);
            return;
        }
        int pick = 0;
        unsigned pickAvail = 0;
        int bestCount = 99;
        for (unsigned rr = rows; rr; rr &= rr - 1) {
            int r = __builtin_ctz(rr);
            unsigned a = availAt(r, cols, d1, d2);
            int c = __builtin_popcount(a);
            if (c < bestCount) {
                bestCount = c;
                pick = r;
                pickAvail = a;
                if (c <= 1) break;
            }
        }
        if (bestCount == 0) return;
        unsigned rest = rows & ~(1u << pick);
        while (pickAvail) {
            unsigned bit = pickAvail & -pickAvail;
            pickAvail ^= bit;
            int c = __builtin_ctz(bit);
            path[pick] = c;
            dfs(rest, cols | bit, d1 | (1u << (pick + c)), d2 | (1u << (c - pick + n - 1)));
        }
    }
};

std::vector<std::vector<int>> solvePreplaced(int n, const std::vector<std::pair<int, int>>& preplaced) {
    std::vector<std::vector<int>> res;
    if (n < 1 || n > 16) return res;

    PreplacedSolver s;
    s.n = n;
    s.full = (1u << n) - 1;
    s.mirror = false;
    s.out = &res;

    unsigned rows = s.full, cols = 0, d1 = 0, d2 = 0;
    bool symmetric = true;
    for (const auto& p : preplaced) {
        int r = p.first, c = p.second;
        if (r < 0 || r >= n || c < 0 || c >= n) return res;
        unsigned bc = 1u << c, b1 = 1u << (r + c), b2 = 1u << (c - r + n - 1);
        if (!(rows & (1u << r)) || (cols & bc) || (d1 & b1) || (d2 & b2)) return res;
        rows &= ~(1u << r);
        cols |= bc;
        d1 |= b1;
        d2 |= b2;
        s.path[r] = c;
        if (2 * c != n - 1) symmetric = false;
    }
    if (!rows) {
        res.emplace_back(s.path, s.path + n);
        return res;
    }

    int r0 = __builtin_ctz(rows);
    unsigned rest = rows & (rows - 1);
    for (unsigned a = s.availAt(r0, cols, d1, d2); a; a &= a - 1) {
        int c = __builtin_ctz(a);
        if (symmetric && 2 * c > n - 1) continue;
        s.mirror = symmetric && 2 * c != n - 1;
        s.path[r0] = c;
        if (!rest) {
            s.emit();
            continue;
        }
        if (__builtin_popcount(rest) <= PreplacedSolver::SWITCH_AT) s.plain(rest, cols | (1u << c), d1 | (1u << (r0 + c)), d2 | (1u << (c - r0 + n - 1)));
        else s.dfs(rest, cols | (1u << c), d1 | (1u << (r0 + c)), d2 | (1u << (c - r0 + n - 1)));
    }
    return res;
}