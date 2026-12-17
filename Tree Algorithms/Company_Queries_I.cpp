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
int query(auto &up, int LOG, int n, int x, int k)
{
    int u = x;
    for (int i = 31; i >= 0; i--)
    {
        if (u == 0)
            break;
        if ((k >> i) & 1)
        {
            u = up[i][u];
        }
    }
    return u ? u : -1;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> par(n + 1, 0);
    for (int i = 2; i <= n; i++)
        cin >> par[i];
    int LOG = 32 - __builtin_clz(n);
    vector<vector<int>> up(LOG, vector<int>(n + 1));
    build(up, par, LOG, n);
    while (q--)
    {
        int x, k;
        cin >> x >> k;
        cout << query(up, LOG, n, x, k) << '\n';
    }
    return 0;
}