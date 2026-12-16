#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
vector<int> adj[N + 1];
long long downDis[N + 1];
long long sub[N + 1];
void dfs_down(int i, int p)
{
    sub[i] = 1;
    for (auto &c : adj[i])
    {
        if (c == p)
            continue;
        dfs_down(c, i);
        downDis[i] += downDis[c] + sub[c];
        sub[i] += sub[c];
    }
}

long long upDis[N + 1];
void dfs_up(int i, int p, int n)
{
    for (auto &c : adj[i])
    {
        if (c == p)
            continue;
        long long use = downDis[i] - downDis[c] - sub[c];
        upDis[c] = upDis[i] + use + (n - sub[c]);
        dfs_up(c, i, n);
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 1; i < n; i++)
    {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs_down(1, 0);
    dfs_up(1, 0, n);
    for (int i = 1; i <= n; i++)
    {
        cout << downDis[i] + upDis[i] << " ";
    }
    return 0;
}