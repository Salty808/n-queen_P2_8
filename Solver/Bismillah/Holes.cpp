#include "nqueens.h"
#include <vector>
#include <string>
#include <cstdint>

std::vector<std::vector<int>> solveHoles(int n, const std::vector<std::string>& grid) {
    if (n <= 0 || n == 2 || n == 3) return {};
    if (n == 1) {
        if (grid[0][0] == 'H') return {};
        return {{0}};
    }

    uint16_t row_open[12];
    for (int r = 0; r < n; ++r) {
        uint16_t m = 0;
        for (int c = 0; c < n; ++c) {
            if (grid[r][c] != 'H') m |= static_cast<uint16_t>(1u << c);
        }
        if (m == 0) return {};
        row_open[r] = m;
    }

    const int n_m1 = n - 1;
    const int n_m2 = n - 2;
    uint16_t st_avail[12], st_cols[12], st_d1[12], st_d2[12];

    int total = 0;
    {
        int r = 0;
        uint16_t cols = 0, d1 = 0, d2 = 0, avail = row_open[0];
        while (true) {
            if (r == n_m2) {
                while (avail) {
                    uint16_t bit = static_cast<uint16_t>(avail & -avail);
                    avail = static_cast<uint16_t>(avail & (avail - 1));
                    uint16_t last = static_cast<uint16_t>(
                        row_open[n_m1] & ~(cols | bit | ((d1 | bit) << 1) | ((d2 | bit) >> 1))
                    );
                    total += (last != 0);
                }
                if (--r < 0) break;
                avail = st_avail[r];
                cols = st_cols[r];
                d1 = st_d1[r];
                d2 = st_d2[r];
            } else if (avail) {
                uint16_t bit = static_cast<uint16_t>(avail & -avail);
                avail = static_cast<uint16_t>(avail & (avail - 1));
                st_avail[r] = avail;
                st_cols[r] = cols;
                st_d1[r] = d1;
                st_d2[r] = d2;
                cols = static_cast<uint16_t>(cols | bit);
                d1 = static_cast<uint16_t>((d1 | bit) << 1);
                d2 = static_cast<uint16_t>((d2 | bit) >> 1);
                ++r;
                avail = static_cast<uint16_t>(row_open[r] & ~(cols | d1 | d2));
            } else {
                if (--r < 0) break;
                avail = st_avail[r];
                cols = st_cols[r];
                d1 = st_d1[r];
                d2 = st_d2[r];
            }
        }
    }

    if (total == 0) return {};

    std::vector<std::vector<int>> res;
    res.reserve(total);

    uint8_t board[12];
    int r = 0;
    uint16_t cols = 0, d1 = 0, d2 = 0, avail = row_open[0];
    while (true) {
        if (r == n_m2) {
            while (avail) {
                uint16_t bit = static_cast<uint16_t>(avail & -avail);
                avail = static_cast<uint16_t>(avail & (avail - 1));
                uint16_t last = static_cast<uint16_t>(
                    row_open[n_m1] & ~(cols | bit | ((d1 | bit) << 1) | ((d2 | bit) >> 1))
                );
                if (last) {
                    board[n_m2] = static_cast<uint8_t>(__builtin_ctz(bit));
                    board[n_m1] = static_cast<uint8_t>(__builtin_ctz(last));
                    res.emplace_back(n);
                    int* dst = res.back().data();
                    for (int i = 0; i < n; ++i) dst[i] = board[i];
                }
            }
            if (--r < 0) break;
            avail = st_avail[r];
            cols = st_cols[r];
            d1 = st_d1[r];
            d2 = st_d2[r];
        } else if (avail) {
            uint16_t bit = static_cast<uint16_t>(avail & -avail);
            avail = static_cast<uint16_t>(avail & (avail - 1));
            st_avail[r] = avail;
            st_cols[r] = cols;
            st_d1[r] = d1;
            st_d2[r] = d2;
            board[r] = static_cast<uint8_t>(__builtin_ctz(bit));
            cols = static_cast<uint16_t>(cols | bit);
            d1 = static_cast<uint16_t>((d1 | bit) << 1);
            d2 = static_cast<uint16_t>((d2 | bit) >> 1);
            ++r;
            avail = static_cast<uint16_t>(row_open[r] & ~(cols | d1 | d2));
        } else {
            if (--r < 0) break;
            avail = st_avail[r];
            cols = st_cols[r];
            d1 = st_d1[r];
            d2 = st_d2[r];
        }
    }

    return res;
}