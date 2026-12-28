#include <bits/stdc++.h>
using namespace std;
const int MOD = 1e9 + 7, N = 1e6;
long long dp[N + 1];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    dp[0] = 1;
    for (int i = 1; i <= n; i++)
    {
        dp[i] = 0;
        for (int v = 1; v <= 6; v++)
        {
            if (v <= i)
                dp[i] = (dp[i] + dp[i - v]) % MOD;
            else
                break;
        }
    }
    cout << dp[n];
    return 0;
}