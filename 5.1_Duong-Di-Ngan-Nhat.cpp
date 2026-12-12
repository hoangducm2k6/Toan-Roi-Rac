#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
const int MAXN = 105;

int n, s, t;
int c[MAXN][MAXN];
int dista[MAXN];
int pre[MAXN];
bool visited[MAXN];

void dijkstra() {
    for (int i = 1; i <= n; i++) {
        dista[i] = INF;
        visited[i] = false;
        pre[i] = -1;
    }

    dista[s] = 0;

    for (int i = 1; i <= n; i++) {
        int u = -1, best = INF;

        for (int j = 1; j <= n; j++) {
            if (!visited[j] && dista[j] < best) {
                best = dista[j];
                u = j;
            }
        }

        if (u == -1) break;

        visited[u] = true;

        for (int v = 1; v <= n; v++) {
            if (!visited[v] && c[u][v] < INF) {
                if (dista[v] > dista[u] + c[u][v]) {
                    dista[v] = dista[u] + c[u][v];
                    pre[v] = u;
                }
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("DN.INP", "r", stdin);
    freopen("DN.OUT", "w", stdout);

    if (!(cin >> n >> s >> t)) return 0;  // FIX RE quan tr?ng

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> c[i][j];
            if (c[i][j] == 10000) c[i][j] = INF;
        }
    }

    dijkstra();

    if (dista[t] == INF) {
        cout << 0;
        return 0;
    }

    cout << dista[t] << "\n";

    vector<int> path;
    for (int v = t; v != -1; v = pre[v]) {
        path.push_back(v);
    }

    reverse(path.begin(), path.end());

    for (int x : path) cout << x << " ";

    return 0;
}
