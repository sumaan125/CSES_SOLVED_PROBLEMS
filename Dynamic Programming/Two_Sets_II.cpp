#include <bits/stdc++.h>
using namespace std;
const int N = 500, MOD = 1e9 + 7;
long long dp[N + 1][N * (N + 1) / 4 + 1];
int solve(int total, int n)
{
    if (total & 1)
        return 0;
    total >>= 1;
    memset(dp[0], 0LL, (total + 1) * sizeof(long long));
    dp[0][0] = 1;
    for (int i = 1; i < n; i++)
    {
        dp[i][0] = 1;
        for (int j = 1; j <= total; j++)
        {
            dp[i][j] = (dp[i - 1][j] + (j >= i ? dp[i - 1][j - i] : 0)) % MOD;
        }
    }
    return dp[n - 1][total];
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    int total = n * (n + 1) / 2;
    cout << solve(total, n);
    return 0;
}