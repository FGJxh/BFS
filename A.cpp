#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> bfs(int start , vector<vector<int>>& graph , int n) {
    vector<int> dist(n + 1, -1);
    dist[start] = 0;
    queue<int> q;
    q.push(start);
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (int x : graph[v]) {
            if (dist[x] == -1) {
                dist[x] = dist[v] + 1;
                q.push(x);
            }
        }
    }
    return dist;
}
int main() {
    int n , x;
    cin >> n >> x;
    vector<vector<int>> graph(n+1);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int number;
            cin >> number;
            if (number == 1) {
                graph[i].push_back(j);
            }
        }
    }
    vector<int> dist = bfs(x , graph , n);
    for (int i = 1; i <= n; i++) {
        cout << dist[i] << " ";
    }
    return 0;
}