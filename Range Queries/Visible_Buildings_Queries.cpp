#include <bits/stdc++.h>
using namespace std;

void nextGreater(int n, vector<int> &A, vector<int> &nxt)
{
    vector<int> stk;
    for (int i = 0; i < n; i++)
    {
        while (!stk.empty() && A[i] > A[stk.back()])
        {
            nxt[stk.back()] = i;
            stk.pop_back();
        }
        stk.push_back(i);
    }
}

void build(int LOG, int n, vector<vector<int>> &BL, vector<int> &nxt)
{
    BL[0] = nxt;
    for (int i = 1; i < LOG; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (BL[i - 1][j] != n)
                BL[i][j] = BL[i - 1][BL[i - 1][j]];
        }
    }
}

int query(int LOG, int n, int ql, int qr, vector<vector<int>> &BL)
{
    int ans = 1, u = ql;
    for (int i = LOG - 1; i >= 0; i--)
    {
        if (u < n && BL[i][u] <= qr)
        {
            u = BL[i][u];
            ans += (1 << i);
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
    vector<int> A(n), nxt(n, n);
    for (auto &h : A)
        cin >> h;
    nextGreater(n, A, nxt);
    int LOG = 32 - __builtin_clz(n);
    vector<vector<int>> BL(LOG, vector<int>(n, n));
    build(LOG, n, BL, nxt);
    while (q--)
    {
        cin >> a >> b;
        cout << query(LOG, n, a - 1, b - 1, BL) << '\n';
    }
    return 0;
}