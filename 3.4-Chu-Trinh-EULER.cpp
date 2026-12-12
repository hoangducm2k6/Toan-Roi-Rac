#include <bits/stdc++.h>
#define boost ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);

using namespace std;

int n, t, u;

void dfs(int s, vector<vector<int>>& g, vector<bool>& vis) {
    stack<int> st;
    st.push(s);
    vis[s] = true;

    while (!st.empty()) {
        int v = st.top();
        st.pop();

        for (int i = 1; i <= n; i++) {
            if (g[v][i] && !vis[i]) {
                vis[i] = true;
                st.push(i);
            }
        }
    }
}

int main() {
    freopen("CT.INP", "r", stdin);
    freopen("CT.OUT", "w", stdout);

    boost;

    cin >> t >> n;

    if (t == 2) cin >> u;

    vector<vector<int>> adj(n + 1, vector<int>(n + 1));
    vector<int> indeg(n + 1, 0), outdeg(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {

            int x;
            cin >> x;

            adj[i][j] = x;

            if (x) {
                outdeg[i]++;
                indeg[j]++;
            }
        }
    }

    
    if (t == 1) {

        int plus1 = 0;
        int minus1 = 0;

        bool bad = false;

        for (int i = 1; i <= n; i++) {

            int d = outdeg[i] - indeg[i];

            if (d == 1) plus1++;
            else if (d == -1) minus1++;
            else if (d != 0) bad = true;
        }

        vector<int> nonzero;

        for (int i = 1; i <= n; i++) {
            if (indeg[i] + outdeg[i] > 0)
                nonzero.push_back(i);
        }

        bool ok = true;

        
        vector<vector<int>> undirected(n + 1, vector<int>(n + 1));

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {

                if (adj[i][j] || adj[j][i]) {
                    undirected[i][j] = 1;
                    undirected[j][i] = 1;
                }
            }
        }

        if (!nonzero.empty()) {

            vector<bool> vis(n + 1, false);

            dfs(nonzero[0], undirected, vis);

            for (int v : nonzero) {
                if (!vis[v]) {
                    ok = false;
                    break;
                }
            }
        }

        if (bad) ok = false;

        if (!ok) {
            cout << 0;
        }
        else if (plus1 == 0 && minus1 == 0) {
            cout << 1;
        }
        else if (plus1 == 1 && minus1 == 1) {
            cout << 2;
        }
        else {
            cout << 0;
        }
    }

    
    else {

        vector<vector<int>> g = adj;

        vector<int> st, ans;

        st.push_back(u);

        while (!st.empty()) {

            int v = st.back();

            int nxt = -1;

            for (int i = 1; i <= n; i++) {
                if (g[v][i]) {
                    nxt = i;
                    break;
                }
            }

            if (nxt != -1) {

                st.push_back(nxt);
                g[v][nxt]--;
            }
            else {

                ans.push_back(v);
                st.pop_back();
            }
        }

        reverse(ans.begin(), ans.end());

        for (int x : ans)
            cout << x << ' ';
    }

    return 0;
}
