#include <iostream>
#include <vector>
#include <set>
#include <queue>
using namespace std;

int main() {
    int n , m;
    cin >> n >> m;
    vector<vector<pair<int , int>>> graph(n + 1);
    set<pair<int , int>> s;
    vector<int> dist(n + 1 , -1);
    for (int i = 0; i < m; i++) {
        int u , v , c;
        cin >> u >> v >> c;
        graph[u].push_back({v , c});
        graph[v].push_back({u , c});
    }
    s.insert({0 , 1});
    dist[1] = 0;
    while (!s.empty()) {
        auto [d , v] = *s.begin();
        s.erase(s.begin());
        for (auto [to , w] : graph[v]) {
            
            int next = d + w;
            if (dist[to] == -1 || next < dist[to]) {
                if (dist[to] != -1) {
                    s.erase({dist[to] , to});
                }
                dist[to] = next;
                s.insert({next , to});
            }
        }
    }
    cout << dist[n];
    return 0;
}