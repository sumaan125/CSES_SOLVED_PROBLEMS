#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
vector<int> adj[N + 1];

void dfs1(int i, int p, auto &par, auto &depth)
{
    for (auto &c : adj[i])
    {
        if (c == p)
            continue;
        depth[c] = depth[i] + 1;
        dfs1(c, i, par, depth);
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

void dfs2(int i, int p, auto &diff)
{
    for (auto &c : adj[i])
    {
        if (c == p)
            continue;
        dfs2(c, i, diff);
        diff[i] += diff[c];
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, a, b;
    cin >> n >> m;
    for (int i = 1; i < n; i++)
    {
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> par(n + 1, 0), depth(n + 1, 0);
    dfs1(1, 0, par, depth);
    int LOG = 32 - __builtin_clz(n);
    vector<vector<int>> up(LOG, vector<int>(n + 1));
    build(up, par, LOG, n);
    vector<int> diff(n + 1, 0);
    while (m--)
    {
        cin >> a >> b;
        int lca = LCA_query(up, depth, LOG, n, a, b);
        diff[a]++;
        diff[b]++;
        diff[lca]--;
        diff[par[lca]]--;
    }
    dfs2(1, 0, diff);
    for (int i = 1; i <= n; i++)
        cout << diff[i] << " ";
    return 0;
}