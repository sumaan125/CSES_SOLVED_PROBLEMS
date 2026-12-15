#include <bits/stdc++.h>
using namespace std;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> par(n + 1), deg(n + 1, 0);
    for (int i = 2; i <= n; i++)
    {
        cin >> par[i];
        deg[par[i]]++;
    }
    vector<int> ans(n + 1, 0);
    queue<int> q;
    for (int i = 1; i <= n; i++)
    {
        if (deg[i] == 0)
            q.push(i);
    }
    while (q.size())
    {
        int u = q.front();
        q.pop();
        ans[par[u]] += ans[u] + 1;
        if (--deg[par[u]] == 0)
        {
            q.push(par[u]);
        }
    }
    for (int i = 1; i <= n; i++)
        cout << ans[i] << " ";
    return 0;
}