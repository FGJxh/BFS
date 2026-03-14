#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> matrix(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> matrix[i][j];
        }
    }
    vector<vector<int>> dist(n, vector<int>(m, -1));
    vector<vector<bool>> visited(n, vector<bool>(m, false));
    queue<pair<int, int>> q;
    dist[0][0] = 0;
    visited[0][0] = true;
    q.push({0, 0});
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};
    while (!q.empty()) {
        auto [i, j] = q.front();
        q.pop();
        for (int d = 0; d < 4; d++) {
            int ni = i, nj = j;
            while (true) {
                int next_ni = ni + dx[d];
                int next_nj = nj + dy[d];
                if (next_ni < 0 || next_ni >= n || next_nj < 0 || next_nj >= m) {
                    break;
                }
                if (matrix[next_ni][next_nj] == 1) {
                    break;
                }
                ni = next_ni;
                nj = next_nj;
                if (matrix[ni][nj] == 2) {
                    cout << dist[i][j] + 1 << endl;
                    return 0;
                }
            }
            if (!visited[ni][nj]) {
                visited[ni][nj] = true;
                dist[ni][nj] = dist[i][j] + 1;
                q.push({ni, nj});
            }
        }
    }
    return 0;
}