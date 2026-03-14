#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string num1, num2;
    cin >> num1 >> num2;
    int start = stoi(num1);
    int target = stoi(num2);
    vector<int> dist(10000, -1);
    vector<int> prev(10000, -1);
    queue<int> q;
    dist[start] = 0;
    q.push(start);
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        string s = to_string(current);
        string next_str;
        int next_num;
        if (s[0] != '9') {
            next_str = s;
            next_str[0]++;
            next_num = stoi(next_str);
            if (dist[next_num] == -1) {
                dist[next_num] = dist[current] + 1;
                prev[next_num] = current;
                q.push(next_num);
                if (next_num == target) break;
            }
        }
        if (s[3] != '1') {
            next_str = s;
            next_str[3]--;
            next_num = stoi(next_str);
            if (dist[next_num] == -1) {
                dist[next_num] = dist[current] + 1;
                prev[next_num] = current;
                q.push(next_num);
                if (next_num == target) break;
            }
        }
        next_str = s[3] + s.substr(0, 3);
        next_num = stoi(next_str);
        if (dist[next_num] == -1) {
            dist[next_num] = dist[current] + 1;
            prev[next_num] = current;
            q.push(next_num);
            if (next_num == target) break;
        }
        next_str = s.substr(1, 3) + s[0];
        next_num = stoi(next_str);
        if (dist[next_num] == -1) {
            dist[next_num] = dist[current] + 1;
            prev[next_num] = current;
            q.push(next_num);
            if (next_num == target) break;
        }
    }
    vector<int> path;
    int current = target;
    while (current != start) {
        path.push_back(current);
        current = prev[current];
    }
    path.push_back(start);
    reverse(path.begin(), path.end());
    for (int num : path) {
        cout << num << "\n";
    }
    return 0;
}