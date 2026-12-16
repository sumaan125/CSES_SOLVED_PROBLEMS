#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
vector<int> adj[N + 1];
int ans = 0;
int dfs(int root, int par)
{
    int maxD = 0;
    for (auto &c : adj[root])
    {
        if (c == par) continue;
        int d = dfs(c, root) + 1;
        ans = max(ans, maxD + d);
        maxD = max(maxD, d);
    }
    return maxD;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 2; i <= n; i++)
    {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs(1, 0);
    cout << ans;
    return 0;
}