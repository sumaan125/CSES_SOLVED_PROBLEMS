#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
vector<int> adj[N + 1];
int dp[N + 1][2];
void dfs(int curr, int par)
{
    for (auto &c : adj[curr])
    {
        if (c == par)
            continue;
        dfs(c, curr);
        dp[curr][0] += max(dp[c][0], dp[c][1]);
    }
    for (auto &c : adj[curr])
    {
        if (c == par)
            continue;
        dp[curr][1] = max(dp[curr][1], 1 + dp[c][0] + dp[curr][0] - max(dp[c][0], dp[c][1]));
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++)
        adj[i].clear();
    for (int i = 2; i <= n; i++)
    {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    memset(dp, 0, (n + 1) * sizeof(dp[0]));
    dfs(1, 0);
    cout << max(dp[1][0], dp[1][1]);
    return 0;
}