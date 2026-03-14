#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int main() {
    string x;
    cin >> x;
    int k , D;
    cin >> k;
    cin >> D;
    vector<int> numbers(D);
    for (int i = 0; i < D; i++) {
        cin >> numbers[i];
    }
    sort(numbers.begin() , numbers.end());
    int start = 0;
    for (char c : x) {
        int num = c - '0';
        start = (start * 10 + num) % k;
    }
    if (start == 0) {
        cout << x;
        return 0;
    }
    vector<int> dist(k , -1);
    vector<int> prev(k , -1);
    vector<int> visited(k , false);
    vector<char> digit(k , 0);
    queue<int> q;
    bool found = false;
    q.push(start);
    dist[start] = 0;
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (int d = 0; d < D; d++) {
            int next_ost = (v * 10 + numbers[d]) % k;
            if (dist[next_ost] == -1) {
                dist[next_ost] = dist[v] + 1;
                prev[next_ost] = v;
                digit[next_ost] = numbers[d] + '0';
                q.push(next_ost);
            }
            if (next_ost == 0) {
                if (prev[0] == -1) {
                    prev[0] = v;
                    digit[0] = numbers[d] + '0';
                }
                found = true;
                break;
            }
        }
        if (found) {
            break;
        }
    }
    if (!found || prev[0] == -1) {
        cout << -1;
        return 0;
    }
    string answer = "";
    int current = 0;
    while (current != start) {
        answer += digit[current];
        current = prev[current];
    }
    reverse(answer.begin() , answer.end());
    cout << x << answer;
    return 0;
}