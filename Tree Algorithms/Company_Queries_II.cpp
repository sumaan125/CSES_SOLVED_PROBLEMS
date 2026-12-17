#include <bits/stdc++.h>
using namespace std;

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

int query(auto &up, auto &depth, int LOG, int n, int a, int b)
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
        {
            u = up[i][u];
        }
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

int get_depth(int u, auto &depth, auto &par)
{
    if (depth[u] != -1)
        return depth[u];
    return get_depth(par[u], depth, par) + 1;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> par(n + 1, 0), depth(n + 1, -1);
    for (int i = 2; i <= n; i++)
        cin >> par[i];
    depth[1] = 0;
    for (int i = 2; i <= n; i++)
    {
        depth[i] = get_depth(i, depth, par);
    }
    int LOG = 32 - __builtin_clz(n);
    vector<vector<int>> up(LOG, vector<int>(n + 1));
    build(up, par, LOG, n);
    while (q--)
    {
        int a, b;
        cin >> a >> b;
        cout << query(up, depth, LOG, n, a, b) << '\n';
    }
    return 0;
}