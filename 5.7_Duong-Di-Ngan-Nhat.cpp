#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
const int MAXN = 105;

struct Edge {
    int u, v, w;
};

int n, s, t;
int dista[MAXN], pre[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("BN.INP", "r", stdin);
    freopen("BN.OUT", "w", stdout);

    cin >> n >> s >> t;

    vector<Edge> edges;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            int x;
            cin >> x;

            if (i != j && x != 10000) {
                edges.push_back({i, j, x});
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        dista[i] = INF;
        pre[i] = -1;
    }

    dista[s] = 0;

    // Bellman-Ford
    for (int i = 1; i <= n - 1; i++) {
        for (auto &e : edges) {
            if (dista[e.u] != INF &&
                dista[e.v] > dista[e.u] + e.w) {
                dista[e.v] = dista[e.u] + e.w;
                pre[e.v] = e.u;
            }
        }
    }

    // Check negative cycle reachable
    for (auto &e : edges) {
        if (dista[e.u] != INF &&
            dista[e.v] > dista[e.u] + e.w) {
            cout << -1;
            return 0;
        }
    }

    // No path
    if (dista[t] == INF) {
        cout << 0;
        return 0;
    }

    // Output distance
    cout << dista[t] << "\n";

    // Reconstruct path
    vector<int> path;
    for (int v = t; v != -1; v = pre[v]) {
        path.push_back(v);
    }

    reverse(path.begin(), path.end());

    for (int x : path) cout << x << " ";

    return 0;
}
