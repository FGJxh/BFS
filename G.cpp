#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<string> grid(n);
    for (int i = 0; i < n; ++i) {
        cin >> grid[i];
    }
    vector<vector<int>> id(n, vector<int>(m, -1));
    int V = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (grid[i][j] != '.') {
                id[i][j] = V++;
            }
        }
    }
    if (V == 0) {
        cout << "0\n";
        return 0;
    }
    vector<int> x(V), y(V), dir(V);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (grid[i][j] != '.') {
                int v = id[i][j];
                x[v] = i;
                y[v] = j;
                char c = grid[i][j];
                if (c == 'N') {
                    dir[v] = 0;
                } else if (c == 'S') {
                    dir[v] = 1;
                } else if (c == 'E') {
                    dir[v] = 2;
                } else {
                    dir[v] = 3;
                }
            }
        }
    }
    vector<vector<int>> rows(n), cols(m);
    for (int v = 0; v < V; ++v) {
        rows[x[v]].push_back(v);
        cols[y[v]].push_back(v);
    }
    for (int i = 0; i < n; ++i) {
        sort(rows[i].begin(), rows[i].end(),
             [&](int a, int b) { return y[a] < y[b]; });
    }
    for (int j = 0; j < m; ++j) {
        sort(cols[j].begin(), cols[j].end(),
             [&](int a, int b) { return x[a] < x[b]; });
    }
    vector<int> row_prev(V, -1), row_next(V, -1);
    vector<int> col_prev(V, -1), col_next(V, -1);
    for (int i = 0; i < n; ++i) {
        const auto& lst = rows[i];
        for (size_t p = 0; p < lst.size(); ++p) {
            int v = lst[p];
            if (p > 0) {
                row_prev[v] = lst[p - 1];
            }
            if (p + 1 < lst.size()) {
                row_next[v] = lst[p + 1];
            }
        }
    }
    for (int j = 0; j < m; ++j) {
        const auto& lst = cols[j];
        for (size_t p = 0; p < lst.size(); ++p) {
            int v = lst[p];
            if (p > 0) {
                col_prev[v] = lst[p - 1];
            }
            if (p + 1 < lst.size()) {
                col_next[v] = lst[p + 1];
            }
        }
    }
    queue<int> q;
    vector<char> alive(V, 1);
    vector<char> in_queue(V, 0);
    for (int v = 0; v < V; ++v) {
        int d = dir[v];
        bool free = false;
        if (d == 0) {
            free = (col_prev[v] == -1);
        } else if (d == 1) {
            free = (col_next[v] == -1);
        } else if (d == 2) {
            free = (row_next[v] == -1);
        } else {
            free = (row_prev[v] == -1);
        }
        if (free) {
            q.push(v);
            in_queue[v] = 1;
        }
    }
    int ans = 0;
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        in_queue[v] = 0;
        if (!alive[v]) {
            continue;
        }
        alive[v] = 0;
        ++ans;
        int rp = row_prev[v];
        int rn = row_next[v];
        int cp = col_prev[v];
        int cn = col_next[v];
        if (rp != -1) {
            row_next[rp] = rn;
        }
        if (rn != -1) {
            row_prev[rn] = rp;
        }
        if (cp != -1) {
            col_next[cp] = cn;
        }
        if (cn != -1) {
            col_prev[cn] = cp;
        }
        auto check = [&](int u) {
            if (u == -1) return;
            if (!alive[u]) return;
            int d = dir[u];
            bool free = false;
            if (d == 0) {
                free = (col_prev[u] == -1);
            } else if (d == 1) {
                free = (col_next[u] == -1);
            } else if (d == 2) {
                free = (row_next[u] == -1);
            } else {
                free = (row_prev[u] == -1);
            }
            if (free && !in_queue[u]) {
                in_queue[u] = 1;
                q.push(u);
            }
        };
        check(rp);
        check(rn);
        check(cp);
        check(cn);
    }
    cout << ans << '\n';
    return 0;
}