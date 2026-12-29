#include <bits/stdc++.h>
using namespace std;
const int MOD = 1e9 + 7;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> A(n);
    for (auto &x : A)
        cin >> x;
    vector<long long> pre(m + 2, 0LL), curr(m + 2, 0LL);
    if (A[0] == 0)
    {
        fill(pre.begin() + 1, pre.begin() + m + 1, 1LL);
    }
    else
    {
        pre[A[0]] = 1;
    }
    for (int i = 1; i < n; i++)
    {
        fill(curr.begin(), curr.end(), 0LL);
        if (A[i] != 0)
        {
            curr[A[i]] = ((pre[A[i] - 1] + pre[A[i]]) % MOD + pre[A[i] + 1]) % MOD;
        }
        else
        {
            for (int val = 1; val <= m; val++)
            {
                curr[val] = ((pre[val - 1] + pre[val]) % MOD + pre[val + 1]) % MOD;
            }
        }
        swap(pre, curr);
    }
    long long ans = 0;
    for (int i = 1; i <= m; i++)
        ans = (ans + pre[i]) % MOD;
    cout << ans;
    return 0;
}