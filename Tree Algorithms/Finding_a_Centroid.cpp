#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
vector<int> adj[N + 1];
int sub[N + 1];
int dfs(int i, int p, int n)
{
    sub[i] = 1;
    for (auto &c : adj[i])
    {
        if (c == p)
            continue;
        int ans = dfs(c, i, n);
        if (ans != -1)
            return ans;
        sub[i] += sub[c];
    }
    return (n - sub[i]) <= n / 2 ? i : -1;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, a, b;
    cin >> n;
    for (int i = 1; i < n; i++)
    {
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    cout << dfs(1, 0, n);
}