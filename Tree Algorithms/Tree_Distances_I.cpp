#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
vector<int> adj[N + 1];
int inMx1[N + 1], inMx2[N + 1], inBest[N + 1];
int outMx[N + 1];
void dfs_down(int i, int p)
{
    for (auto &c : adj[i])
    {
        if (p == c)
            continue;
        dfs_down(c, i);
        int d = 1 + inMx1[c];
        if (d > inMx1[i])
        {
            inMx2[i] = inMx1[i];
            inMx1[i] = d;
            inBest[i] = c;
        }
        else
        {
            inMx2[i] = max(inMx2[i], d);
        }
    }
}

void dfs_up(int i, int p)
{
    for (auto &c : adj[i])
    {
        if (c == p)
            continue;
        int use = inBest[i] == c ? inMx2[i] : inMx1[i];
        outMx[c] = 1 + max(outMx[i], use);
        dfs_up(c, i);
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
    memset(inMx1, 0, (n + 1) * sizeof(int));
    memset(inMx2, 0, (n + 1) * sizeof(int));
    memset(inBest, 0, (n + 1) * sizeof(int));
    memset(outMx, 0, (n + 1) * sizeof(int));
    dfs_down(1, 0);
    dfs_up(1, 0);
    for (int i = 1; i <= n; i++)
    {
        cout << max(inMx1[i], outMx[i]) << " ";
    }
    return 0;
}