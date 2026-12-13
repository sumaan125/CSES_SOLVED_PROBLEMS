#include <bits/stdc++.h>
using namespace std;

void nextGreater(vector<int> &A, vector<int> &nxt, int n)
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

void build(auto &up, auto &cost, auto &nxt, auto &A, int LOG, int n)
{
    for (int j = 0; j < n; j++)
    {
        up[0][j] = nxt[j];
        cost[0][j] = 1LL * A[j] * (nxt[j] - j);
    }
    for (int i = 1; i < LOG; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (up[i - 1][j] != n)
            {
                up[i][j] = up[i - 1][up[i - 1][j]];
                cost[i][j] = cost[i - 1][j] + cost[i - 1][up[i - 1][j]];
            }
            else
            {
                up[i][j] = n;
                cost[i][j] = cost[i - 1][j];
            }
        }
    }
}

long long query(auto &cost, auto &up, auto &A, int LOG, int n, int ql, int qr)
{
    long long ans = 0;
    int u = ql;
    for (int i = LOG - 1; i >= 0; i--)
    {
        if (u < n && up[i][u] <= qr)
        {
            ans += cost[i][u];
            u = up[i][u];
        }
    }
    if (u <= qr)
        ans += 1LL * A[u] * (qr + 1 - u);
    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q, a, b;
    cin >> n >> q;
    vector<int> A(n), nxt(n, n);
    for (auto &x : A)
        cin >> x;
    nextGreater(A, nxt, n);
    int LOG = 32 - __builtin_clz(n);
    vector<vector<int>> up(LOG, vector<int>(n));
    vector<vector<long long>> cost(LOG, vector<long long>(n));
    build(up, cost, nxt, A, LOG, n);
    vector<long long> preSum(n + 1, 0);
    for (int i = 1; i <= n; i++)
    {
        preSum[i] = preSum[i - 1] + A[i - 1];
    }
    while (q--)
    {
        cin >> a >> b;
        cout << query(cost, up, A, LOG, n, a - 1, b - 1) - preSum[b] + preSum[a - 1] << '\n';
    }
    return 0;
}