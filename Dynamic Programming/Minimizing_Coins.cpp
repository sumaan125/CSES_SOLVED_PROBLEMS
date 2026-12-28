#include <bits/stdc++.h>
using namespace std;
const int X = 1e6;
int dp[X + 1];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, x;
    cin >> n >> x;
    vector<int> A(n);
    for (int i = 0; i < n; i++)
        cin >> A[i];
    fill(dp + 1, dp + x + 1, 1e9);
    dp[0] = 0;
    for (int i = 1; i <= n; i++)
    {
        for (int j = A[i - 1]; j <= x; j++)
        {

            dp[j] = min(dp[j - A[i - 1]] + 1, dp[j]);
        }
    }
    if (dp[x] != 1e9)
        cout << dp[x];
    else
        cout << -1;
    return 0;
}