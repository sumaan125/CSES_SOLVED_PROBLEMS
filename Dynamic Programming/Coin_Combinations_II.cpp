#include <bits/stdc++.h>
using namespace std;
const int X = 1e6, MOD = 1e9 + 7;
long long dp[X + 1];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, x;
    cin >> n >> x;
    vector<int> A(n);
    for (int &c : A)
        cin >> c;
    memset(dp + 1, 0LL, x * sizeof(long long));
    dp[0] = 1;
    for (int i = 1; i <= n; i++)
    {
        for (int j = A[i - 1]; j <= x; j++)
        {
            dp[j] = (dp[j] + dp[j - A[i - 1]]) % MOD;
        }
    }
    cout << dp[x];
}