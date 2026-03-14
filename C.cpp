#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;

int main() {
    int n , x1 , y1, x2, y2;
    cin >> n;
    cin >> x1 >> y1;
    cin >> x2 >> y2;
    x1--; y1--;
    x2--; y2--;
    vector<vector<int>> dist(n , vector<int> (n , -1));
    vector<vector<pair<int , int>>> prev(n , vector<pair<int , int>>(n , {-1 , -1}));
    queue<pair<int , int>> q;
    q.push({x1, y1});
    dist[x1][y1] = 0;
    int dx[] = {-2, -2, -1, -1, 1, 1, 2, 2};
    int dy[] = {-1, 1, -2, 2, -2, 2, -1, 1};
    while (!q.empty()) {
        auto [i , j] = q.front();
        q.pop();
        for (int d = 0; d < 8; d++) {
            int ni = i + dx[d];
            int nj = j + dy[d];
            if (ni < 0 || ni >= n || nj < 0 || nj >= n) {
                continue;
            }
            if (dist[ni][nj] == -1) {
                dist[ni][nj] = dist[i][j] + 1;
                prev[ni][nj] = {i , j};
                q.push({ni , nj});
            }
        }
    }
    vector<pair<int, int>> path;
    int i = x2, j = y2;
    while (i != x1 || j != y1) {
        path.push_back({i, j});
        auto [pi, pj] = prev[i][j];
        i = pi;
        j = pj;
    }
    path.push_back({x1, y1});
    reverse(path.begin(), path.end());
    cout << dist[x2][y2] << "\n";
    for (auto [r, c] : path) {
        cout << r + 1 << " " << c + 1 << "\n";
    }
}