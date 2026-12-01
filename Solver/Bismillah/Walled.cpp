
#include "nqueens.h"

#include <string>
#include <utility>
#include <vector>


struct Set {
  unsigned long long a, b, c;
  bool empty() const { return !(a | b | c); }
  int first() const { return a ? __builtin_ctzll(a) : b ? 64 + __builtin_ctzll(b) : 128 + __builtin_ctzll(c); }
  void add(int v) { (v < 64 ? a : v < 128 ? b : c) |= 1ULL << (v & 63); }
  void del(int v) { (v < 64 ? a : v < 128 ? b : c) &= ~(1ULL << (v & 63)); }
  Set operator&(const Set& o) const { return Set{a & o.a, b & o.b, c & o.c}; }
  Set minus(const Set& o) const { return Set{a & ~o.a, b & ~o.b, c & ~o.c}; }
};

struct Solver {
  int n, V, best, pick[160], cell[144];
  bool collect, tomita;
  Set adj[144];
  std::vector<std::vector<std::pair<int, int> > > out;

  void build(const std::vector<std::string>& g) {
    const int dr[4] = {0, 1, 1, 1}, dc[4] = {1, 0, 1, -1};
    int id[144], rows = 0, cols = 0;
    for (int r = 0; r < n; ++r)
      for (int c = 0; c < n; ++c) {
        rows += g[r][c] != 'W' && (c == 0 || g[r][c - 1] == 'W');  
        cols += g[r][c] != 'W' && (r == 0 || g[r - 1][c] == 'W');  
      }
 
    V = 0;
    for (int i = 0; i < n; ++i)
      for (int j = 0; j < n; ++j) {
        int r = cols < rows ? j : i, c = cols < rows ? i : j;
        if (g[r][c] != 'W') cell[V++] = r * n + c;
      }
    if (tomita) { 
      int deg[144];
      for (int v = 0; v < V; ++v) {
        deg[v] = 0;
        for (int f = 0; f < 4; ++f)
          for (int s = -1; s <= 1; s += 2)
            for (int r = cell[v] / n + s * dr[f], c = cell[v] % n + s * dc[f]; r >= 0 && r < n && c >= 0 && c < n && g[r][c] != 'W'; r += s * dr[f], c += s * dc[f]) ++deg[v];
      }
      for (int i = 1; i < V; ++i) {
        int d = deg[i], x = cell[i], j = i - 1;
        for (; j >= 0 && deg[j] > d; --j) { deg[j + 1] = deg[j]; cell[j + 1] = cell[j]; }
        deg[j + 1] = d; cell[j + 1] = x;
      }
    }
    for (int v = 0; v < V; ++v) id[cell[v]] = v;
    for (int v = 0; v < V; ++v) {
      adj[v] = Set{0, 0, 0};
      for (int f = 0; f < 4; ++f)
        for (int s = -1; s <= 1; s += 2)
          for (int r = cell[v] / n + s * dr[f], c = cell[v] % n + s * dc[f]; r >= 0 && r < n && c >= 0 && c < n && g[r][c] != 'W'; r += s * dr[f], c += s * dc[f])
            adj[v].add(id[r * n + c]);
    }
  }

  
  void search(Set P, int size) {
    if (P.empty()) {
      if (!collect) { if (size > best) best = size; }
      else if (size == best) {
        std::vector<std::pair<int, int> > b;
        b.reserve(size);
        for (int i = 0; i < size; ++i) b.push_back(std::make_pair(cell[pick[i]] / n, cell[pick[i]] % n));
        out.push_back(std::move(b));
      }
      return;
    }
    unsigned char order[144], col[144];
    int cnt = 0, k = 0, small = 1000;
    Set U = P, smallest;
    while (!U.empty()) {
      Set Q = U, cls = Set{0, 0, 0};
      int sz = 0;
      ++k;
      while (!Q.empty()) { int v = Q.first(); order[cnt] = v; col[cnt++] = k; cls.add(v); ++sz; U.del(v); Q = Q & adj[v]; }
      if (sz < small) { small = sz; smallest = cls; }
    }
    int slack = size + k - (collect ? best : best + 1);  
    if (slack < 0) return;
    if (tomita) { 
      for (int i = cnt - 1; i >= 0 && size + col[i] >= (collect ? best : best + 1); --i) {
        int v = order[i];
        Set Q = P.minus(adj[v]);
        Q.del(v);
        pick[size] = v;
        search(Q, size + 1);
        P.del(v);
      }
      return;
    }
    
    for (Set C = smallest; !C.empty();) {
      int v = C.first();
      C.del(v);
      Set Q = P.minus(adj[v]);
      Q.del(v);
      pick[size] = v;
      search(Q, size + 1);
    }
    if (slack > 0) search(P.minus(smallest), size);
  }
};

std::vector<std::vector<std::pair<int, int> > > solveWalled(int n, const std::vector<std::string>& grid) {
  Solver s;
  s.n = n;
  s.best = 0;
  int walls = 0;
  for (int r = 0; r < n; ++r) for (int c = 0; c < n; ++c) walls += grid[r][c] == 'W';
  s.tomita = walls * 5 >= n * 7;  
  s.build(grid);
  Set all = Set{0, 0, 0};
  for (int v = 0; v < s.V; ++v) all.add(v);
  s.collect = false;
  s.search(all, 0);  
  s.collect = true;
  s.search(all, 0); 
  return std::move(s.out);
}