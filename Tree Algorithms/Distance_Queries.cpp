#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
vector<int> adj[N + 1];
void dfs(int i, int p, auto &par, auto &depth)
{
    for (auto &c : adj[i])
    {
        if (c == p)
            continue;
        depth[c] = depth[i] + 1;
        dfs(c, i, par, depth);
        par[c] = i;
    }
}

void build(auto &up, auto &par, int LOG, int n)
{
    up[0] = par;
    for (int i = 1; i < LOG; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            up[i][j] = up[i - 1][up[i - 1][j]];
        }
    }
}
int LCA_query(auto &up, auto &depth, int LOG, int n, int a, int b)
{
    int u = a, v = b;
    if (depth[u] < depth[v])
        swap(u, v);
    int k = depth[u] - depth[v];
    for (int i = 31; i >= 0; i--)
    {
        if (u == 0)
            break;
        if ((k >> i) & 1)
            u = up[i][u];
    }
    if (u == v)
        return u;
    for (int i = LOG - 1; i >= 0; i--)
    {
        if (u == 0 || v == 0)
            break;
        if (up[i][u] != up[i][v])
        {
            u = up[i][u];
            v = up[i][v];
        }
    }
    return up[0][u];
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q, a, b;
    cin >> n >> q;
    for (int i = 1; i < n; i++)
    {
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> par(n + 1, 0), depth(n + 1, 0);
    dfs(1, 0, par, depth);
    int LOG = 32 - __builtin_clz(n);
    vector<vector<int>> up(LOG, vector<int>(n + 1));
    build(up, par, LOG, n);
    while (q--)
    {
        cin >> a >> b;
        int LCA = LCA_query(up, depth, LOG, n, a, b);
        cout << depth[a] + depth[b] - 2 * depth[LCA] << '\n';
    }
    return 0;
}