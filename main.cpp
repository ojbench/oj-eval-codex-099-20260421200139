#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    if (!(cin >> m >> n)) return 0;
    vector<vector<int>> a(m, vector<int>(n));
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) cin >> a[i][j];
    }

    vector<vector<char>> vis(m, vector<char>(n, 0));
    auto inside = [&](int x, int y) { return x >= 0 && x < m && y >= 0 && y < n; };
    long long best = 0;
    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};

    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            if (!vis[i][j] && a[i][j] > 0) {
                long long sum = 0;
                deque<pair<int,int>> dq;
                dq.emplace_back(i, j);
                vis[i][j] = 1;
                while (!dq.empty()) {
                    auto [x, y] = dq.front(); dq.pop_front();
                    sum += a[x][y];
                    for (int dir = 0; dir < 4; ++dir) {
                        int nx = x + dx[dir], ny = y + dy[dir];
                        if (inside(nx, ny) && !vis[nx][ny] && a[nx][ny] > 0) {
                            vis[nx][ny] = 1;
                            dq.emplace_back(nx, ny);
                        }
                    }
                }
                best = max(best, sum);
            }
        }
    }

    cout << best << "\n";
    return 0;
}
