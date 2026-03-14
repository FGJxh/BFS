#include <iostream>
#include <vector>
#include <deque>
#include <map>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<tuple<int, int, int>> edges(m);
    map<pair<int, int>, int> pair_id;
    int pair_cnt = 0;
    for (int i = 0; i < m; ++i) {
        int u, v, c;
        cin >> u >> v >> c;
        edges[i] = {u, v, c};
        if (!pair_id.count({u, c})) {
            pair_id[{u, c}] = pair_cnt++;
        }
        if (!pair_id.count({v, c})) {
            pair_id[{v, c}] = pair_cnt++;
        }
    }
    int total = n + pair_cnt;
    vector<vector<pair<int, int>>> graph(total + 1);
    for (auto [u, v, c] : edges) {
        int id_u = n + pair_id[{u, c}] + 1;
        int id_v = n + pair_id[{v, c}] + 1;
        graph[id_u].emplace_back(id_v, 0);
        graph[id_v].emplace_back(id_u, 0);
    }
    for (auto [key, id] : pair_id) {
        int station = key.first;
        int comp = key.second;
        int node = n + id + 1;
        graph[node].emplace_back(station, 0);
        graph[station].emplace_back(node, 1);
    }
    const int INF = 1e9;
    vector<int> dist(total + 1, INF);
    deque<int> dq;
    dist[1] = 0;
    dq.push_back(1);
    while (!dq.empty()) {
        int v = dq.front();
        dq.pop_front();
        int d = dist[v];
        for (auto [to, w] : graph[v]) {
            if (dist[to] > d + w) {
                dist[to] = d + w;
                if (w == 0)
                    dq.push_front(to);
                else
                    dq.push_back(to);
            }
        }
    }
    int ans = dist[n];
    for (auto [key, id] : pair_id) {
        if (key.first == n) {
            int node = n + id + 1;
            if (dist[node] < ans) ans = dist[node];
        }
    }
    if (ans == INF) {
        cout << -1;
    } else {
        cout << ans << endl;
    }
    return 0;
}