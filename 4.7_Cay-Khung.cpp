#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, w;
};

const int MAXN = 105;

int parent[MAXN], sz[MAXN];

int find_set(int v) {
    if (v == parent[v]) return v;
    return parent[v] = find_set(parent[v]);
}

bool union_set(int a, int b) {
    a = find_set(a);
    b = find_set(b);
    if (a == b) return false;

    if (sz[a] < sz[b]) swap(a, b);
    parent[b] = a;
    sz[a] += sz[b];
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("CK.INP", "r", stdin);
    freopen("CK.OUT", "w", stdout);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<Edge> e(m);

    for (int i = 0; i < m; i++) {
        cin >> e[i].u >> e[i].v >> e[i].w;
    }

    sort(e.begin(), e.end(), [](const Edge &a, const Edge &b) {
        if (a.w != b.w) return a.w < b.w;
        if (a.u != b.u) return a.u < b.u;
        return a.v < b.v;
    });

    for (int i = 1; i <= n; i++) {
        parent[i] = i;
        sz[i] = 1;
    }

    vector<Edge> mst;
    long long total = 0;

    for (auto &ed : e) {
        if (union_set(ed.u, ed.v)) {
            mst.push_back(ed);
            total += ed.w;
            if ((int)mst.size() == n - 1) break;
        }
    }

    if ((int)mst.size() != n - 1) {
        cout << 0;
        return 0;
    }

    cout << total << "\n";
    for (auto &ed : mst) {
        cout << ed.u << " " << ed.v << " " << ed.w << "\n";
    }

    return 0;
}
