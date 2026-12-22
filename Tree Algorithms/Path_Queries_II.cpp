#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
vector<int> adj[N + 1];
int dpth[N + 1], par[N + 1], sub[N + 1], heavy[N + 1], pos[N + 1], head[N + 1], segT[2 * N], idx = -1;
void dfs(int i, int p)
{
    sub[i] = 1;
    for (auto &c : adj[i])
    {
        if (c == p)
            continue;
        dpth[c] = dpth[i] + 1;
        par[c] = i;
        dfs(c, i);
        sub[i] += sub[c];
        if (sub[heavy[i]] < sub[c])
        {
            heavy[i] = c;
        }
    }
}
void dfsHLD(int i, int p, int h, const int n, const vector<int> &val)
{
    head[i] = h;
    pos[i] = ++idx;
    segT[n + pos[i]] = val[i];
    if (heavy[i] == 0)
        return;
    dfsHLD(heavy[i], i, h, n, val);
    for (auto &c : adj[i])
    {
        if (c == p || c == heavy[i])
            continue;
        dfsHLD(c, i, c, n, val);
    }
}
void build(int n)
{
    for (int i = n - 1; i >= 1; i--)
    {
        segT[i] = max(segT[i << 1], segT[i << 1 | 1]);
    }
}
void update(int s, int x, int n)
{
    int p = n + pos[s];
    segT[p] = x;
    for (p >>= 1; p >= 1; p >>= 1)
    {
        segT[p] = max(segT[p << 1], segT[p << 1 | 1]);
    }
}

int query(int ql, int qr, int n)
{
    int resl = INT_MIN, resr = INT_MIN;
    ql += n;
    qr += n;
    while (ql <= qr)
    {
        if (ql & 1)
            resl = max(resl, segT[ql++]);
        if (!(qr & 1))
            resr = max(resr, segT[qr--]);
        ql >>= 1;
        qr >>= 1;
    }
    return max(resl, resr);
}

int get_ans(int a, int b, int n)
{
    int ans = INT_MIN;
    while (head[a] != head[b])
    {
        if (dpth[head[a]] < dpth[head[b]]) swap(a, b);
        ans = max(ans, query(pos[head[a]], pos[a], n));
        a = par[head[a]];
    }
    if (pos[a] > pos[b])
        swap(a, b);
    ans = max(ans, query(pos[a], pos[b], n));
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
    dfs(1, 0);
    dfsHLD(1, 0, 1, n, val);
    build(n);
    while (q--)
    {
        cin >> type;
        if (type == 1)
        {
            cin >> s >> x;
            update(s, x, n);
        }
        else
        {
            cin >> a >> b;
            cout << get_ans(a, b, n) << " ";
        }
    }
    return 0;
}