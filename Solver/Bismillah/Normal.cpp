#include "nqueens.h"
#include <vector>

struct Solver {
    int n, n1, n2;
    unsigned full;
    int path[12];
    std::vector<std::vector<int>>* out;

    template <bool Mirror>
    inline void emit() const {
        out->emplace_back(path, path + n);
        if constexpr (Mirror) {
            int rev[12];
            for (int i = 0; i < n; ++i) rev[i] = n1 - path[i];
            out->emplace_back(rev, rev + n);
        }
    }

    template <bool Mirror>
    void dfs(int r, unsigned cols, unsigned d1, unsigned d2, unsigned avail) {
        if (r == n2) {
            while (avail) {
                unsigned bit = avail & -avail;
                avail &= avail - 1;
                unsigned last = full & ~(cols | bit | ((d1 | bit) << 1) | ((d2 | bit) >> 1));
                if (last) {
                    path[n2] = __builtin_ctz(bit);
                    path[n1] = __builtin_ctz(last);
                    emit<Mirror>();
                }
            }
            return;
        }
        while (avail) {
            unsigned bit = avail & -avail;
            avail &= avail - 1;
            unsigned nc = cols | bit;
            unsigned nd1 = (d1 | bit) << 1;
            unsigned nd2 = (d2 | bit) >> 1;
            unsigned na = full & ~(nc | nd1 | nd2);
            if (na) {
                path[r] = __builtin_ctz(bit);
                dfs<Mirror>(r + 1, nc, nd1, nd2, na);
            }
        }
    }
};

std::vector<std::vector<int>> solveNQueens(int n) {
    if (n == 1) return {{0}};
    if (n < 4 || n > 12) return {};

    constexpr int KNOWN[13] = {0, 1, 0, 0, 2, 10, 4, 40, 92, 352, 724, 2680, 14200};
    std::vector<std::vector<int>> res;
    res.reserve(KNOWN[n]);

    Solver s{n, n - 1, n - 2, (1u << n) - 1, {}, &res};
    int half = n >> 1;

    for (int c = 0; c < half; ++c) {
        unsigned bit = 1u << c;
        s.path[0] = c;
        unsigned na = s.full & ~(bit | (bit << 1) | (bit >> 1));
        if (na) s.dfs<true>(1, bit, bit << 1, bit >> 1, na);
    }
    if (n & 1) {
        unsigned bit = 1u << half;
        s.path[0] = half;
        unsigned na = s.full & ~(bit | (bit << 1) | (bit >> 1));
        if (na) s.dfs<false>(1, bit, bit << 1, bit >> 1, na);
    }
    return res;
}