#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <map>
using namespace std;

int main() {
    int n , k , m;
    cin >> n >> k;
    vector<int> enterance(k);
    for (int i = 0; i < k; i++) {
        cin >> enterance[i];
    }
    cin >> m;
    vector<vector<int>> graph(n + 1);
    vector<int> dist(n + 1, -1);
    queue<int> q;
    vector<int> nearset(n + 1 , -1);
    for (int exit : enterance) {
        dist[exit] = 0;
        nearset[exit] = exit;
        q.push(exit);
    }
    for (int i = 0; i < m; i++) {
        int from , to;
        cin >> from >> to;
        graph[from].push_back(to);
        graph[to].push_back(from);
    }
    while (!q.empty()) {
        int current_bunker = q.front();
        q.pop();
        for (int x : graph[current_bunker]) {
            if (dist[x] == -1) {
                dist[x] = dist[current_bunker] + 1;
                nearset[x] = nearset[current_bunker];
                q.push(x);
            } else if (dist[x] == dist[current_bunker] + 1 && nearset[current_bunker] < nearset[x]) {
                nearset[x] = nearset[current_bunker];
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        cout << dist[i] << " ";
    }
    cout << "\n";
    for (int i = 1; i <= n; i++) {
        cout << nearset[i] << " ";
    }
    return 0;
}