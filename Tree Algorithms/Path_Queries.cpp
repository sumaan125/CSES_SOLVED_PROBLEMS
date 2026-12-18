#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
vector<int> adj[N + 1];
int timer = 0;
int tin[N + 1], tout[N + 1];
long long FT[2 * N + 1];

void dfs(int i, int p, auto &val)
{
    tin[i] = ++timer;
    FT[timer] = val[i];
    for (auto &c : adj[i])
    {
        if (c == p)
            continue;
        dfs(c, i, val);
    }
    tout[i] = ++timer;
    FT[timer] = -val[i];
}

void build(auto &FT, int n)
{
    for (int i = 1; i <= n; i++)
    {
        int j = i + (-i & i);
        if (j <= n)
            FT[j] += FT[i];
    }
}
void update(auto &FT, int n, int pos, int delta)
{
    for (int i = pos; i <= n; i += (-i & i))
    {
        FT[i] += delta;
    }
}
long long query(auto &FT, int pos)
{
    long long ans = 0;
    for (int i = pos; i > 0; i -= (-i & i))
    {
        ans += FT[i];
    }
    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q, a, b, s, x, type;
    cin >> n >> q;
    vector<int> val(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> val[i];
    for (int i = 1; i < n; i++)
    {
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs(1, 0, val);
    build(FT, 2 * n);
    while (q--)
    {
        cin >> type;
        if (type == 1)
        {
            cin >> s >> x;
            int pos1 = tin[s], delta1 = x - val[s];
            update(FT, 2 * n, pos1, delta1);
            int pos2 = tout[s], delta2 = val[s] - x;
            update(FT, 2 * n, pos2, delta2);
            val[s] = x;
        }
        else
        {
            cin >> s;
            cout << query(FT, tin[s]) << '\n';
        }
    }
    return 0;
}