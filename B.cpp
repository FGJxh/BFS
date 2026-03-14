#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <string>
using namespace std;

int getWeight(char c) {
    if (c == '.') return 1;
    if (c == 'W') return 2;
    return -1;
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    int x, y, x2, y2;
    cin >> n >> m;
    cin >> x >> y >> x2 >> y2;
    x--; y--; x2--; y2--;
    vector<string> map(n);
    for (int i = 0; i < n; i++) {
        cin >> map[i];
    }
    vector<vector<int>> dist(n, vector<int>(m, -1));
    vector<vector<pair<int, int>>> prev(n, vector<pair<int, int>>(m, {-1, -1}));
    int dx[] = {1, -1, 0, 0};
    int dy[] = {0, 0, 1, -1};
    char dir[] = {'S', 'N', 'E', 'W'};
    priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<pair<int, pair<int, int>>>> pq;
    dist[x][y] = 0;
    pq.push({0, {x, y}});
    while (!pq.empty()) {
        auto [d, pos] = pq.top();
        auto [i, j] = pos;
        pq.pop();
        if (d > dist[i][j]) continue;
        for (int d = 0; d < 4; d++) {
            int ni = i + dx[d];
            int nj = j + dy[d];
            if (ni < 0 || ni >= n || nj < 0 || nj >= m) continue;
            if (map[ni][nj] == '#') continue;
            int weight = getWeight(map[ni][nj]);
            int new_dist = dist[i][j] + weight;
            if (dist[ni][nj] == -1 || new_dist < dist[ni][nj]) {
                dist[ni][nj] = new_dist;
                prev[ni][nj] = {i, j};
                pq.push({new_dist, {ni, nj}});
            }
        }
    }
    if (dist[x2][y2] == -1) {
        cout << -1 << endl;
        return 0;
    }
    cout << dist[x2][y2] << endl;
    string path;
    int i = x2, j = y2;
    while (i != x || j != y) {
        auto [pi, pj] = prev[i][j];
        if (pi == i - 1) path += 'S';
        else if (pi == i + 1) path += 'N';
        else if (pj == j - 1) path += 'E';
        else if (pj == j + 1) path += 'W';
        i = pi;
        j = pj;
    }
    reverse(path.begin(), path.end());
    cout << path << endl;
    return 0;
}