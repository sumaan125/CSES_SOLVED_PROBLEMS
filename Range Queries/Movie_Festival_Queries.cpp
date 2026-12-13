#include <bits/stdc++.h>
using namespace std;

const int MxEndT = 1e6;
int A[MxEndT + 1];

void build(auto &up, auto &best, int LOG, int mxEnd)
{
    up[0] = best;
    for (int i = 1; i < LOG; i++)
    {
        for (int j = 0; j <= mxEnd; j++)
        {
            up[i][j] = up[i - 1][up[i - 1][j]];
        }
    }
}

int query(int ql, int qr, auto &up, int LOG, int mxEnd)
{
    int ans = 0;
    int u = min(qr, mxEnd);
    for (int i = LOG - 1; i >= 0; i--)
    {
        if (up[i][u] >= ql)
        {
            u = up[i][u];
            ans |= (1 << i);
        }
    }
    return ans;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q, a, b;
    cin >> n >> q;
    memset(A, 0, sizeof(A));
    int mxEnd = 0;
    for (int i = 0; i < n; i++)
    {
        cin >> a >> b;
        A[b] = max(a, A[b]);
        mxEnd = max(mxEnd, b);
    }
    vector<int> best(mxEnd + 1, 0);
    for (int i = 1; i <= mxEnd; i++)
    {
        best[i] = max(A[i], best[i - 1]);
    }
    int LOG = 32 - __builtin_clz(mxEnd + 1);
    vector<vector<int>> up(LOG, vector<int>(mxEnd + 1, 0));
    build(up, best, LOG, mxEnd);
    while (q--)
    {
        cin >> a >> b;
        cout << query(a, b, up, LOG, mxEnd) << '\n';
    }
    return 0;
}