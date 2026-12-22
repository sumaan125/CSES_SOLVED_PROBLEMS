#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
vector<int> adj[N + 1];
int in[N + 1], out[N + 1], FT[N + 1];
int Time = 0;

void update(int id, int delta, int n)
{
    for (int i = id; i <= n; i += (-i & i))
    {
        FT[i] += delta;
    }
}
int query(int id)
{
    int ans = 0;
    for (int i = id; i > 0; i -= (-i & i))
    {
        ans += FT[i];
    }
    return ans;
}

void dfs(int i, int p)
{
    in[i] = ++Time;
    for (auto &c : adj[i])
    {
        if (c == p)
            continue;
        dfs(c, i);
    }
    out[i] = Time;
}
void dfs_query(int i, int p, int n, auto &last, auto &val, auto &ans)
{
    auto it = last.find(val[i]);
    if (it != last.end())
    {
        update(in[it->second], -1, n);
    }
    last[val[i]] = i;
    update(in[i], 1, n);
    for (auto &c : adj[i])
    {
        if (c == p)
            continue;
        dfs_query(c, i, n, last, val, ans);
    }
    ans[i] = query(out[i]) - query(in[i] - 1);
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, a, b;
    cin >> n;
    vector<int> val(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> val[i];
    for (int i = 1; i < n; i++)
    {
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs(1, 0);
    map<int, int> last;
    vector<int> ans(n + 1);
    dfs_query(1, 0, n, last, val, ans);
    for (int i = 1; i <= n; i++)
    {
        cout << ans[i] << " ";
    }
    return 0;
}