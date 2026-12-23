#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
vector<int> adj[N + 1];
int sub[N + 1], cnt[N + 1];
bool removed[N + 1];
int n, k;
long long res = 0;
int getSubTreeSz(int i, int p)
{
    int sz = 1;
    for (auto &c : adj[i])
    {
        if (c == p || removed[c])
            continue;
        sz += getSubTreeSz(c, i);
    }
    return sz;
}
int getCentroid(int i, int p, int sz)
{
    sub[i] = 1;
    for (auto &c : adj[i])
    {
        if (c == p || removed[c])
            continue;
        int ans = getCentroid(c, i, sz);
        if (ans != -1)
            return ans;
        sub[i] += sub[c];
    }
    return sz - sub[i] <= sz / 2 ? i : -1;
}

void query(int i, int p, int d)
{
    if (d > k)
        return;
    res += cnt[k - d];
    for (auto &c : adj[i])
    {
        if (c == p || removed[c])
            continue;
        query(c, i, d + 1);
    }
}

void update(int i, int p, int d, int &mxDis)
{
    if (d >= k)
        return;
    cnt[d]++;
    mxDis = max(mxDis, d);
    for (auto &c : adj[i])
    {
        if (c == p || removed[c])
            continue;
        update(c, i, d + 1, mxDis);
    }
}
void decompose(int i, int p)
{
    int sz = getSubTreeSz(i, p);
    if (sz <= k)
        return;
    int c = getCentroid(i, p, sz);
    int mxDis = 0;
    cnt[0] = 1;
    for (auto &ni : adj[c])
    {
        if (removed[ni])
            continue;
        query(ni, c, 1);
        update(ni, c, 1, mxDis);
    }
    memset(cnt, 0, (mxDis + 1) * sizeof(int));
    removed[c] = true;
    for (auto &ni : adj[c])
    {
        if (removed[ni])
            continue;
        decompose(ni, c);
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k;
    int a, b;
    for (int i = 1; i < n; i++)
    {
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    decompose(1, 0);
    cout << res;
    return 0;
}