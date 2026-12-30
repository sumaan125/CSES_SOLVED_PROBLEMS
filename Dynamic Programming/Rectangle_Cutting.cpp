#include <bits/stdc++.h>
using namespace std;
const int N = 500;
int dp[N + 1][N + 1];
int solve(int i, int j)
{
    if (i == j)
        return dp[i][j] = 0;
    if (i < j)
        swap(i, j);
    int &ans = dp[i][j];
    if (ans != INT_MAX)
        return ans;
    for (int k = 1; k <= i / 2; k++)
    {
        ans = min(ans, 1 + solve(k, j) + solve(i - k, j));
    }
    for (int k = 1; k <= j / 2; k++)
    {
        ans = min(ans, 1 + solve(i, k) + solve(i, j - k));
    }
    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int a, b;
    cin >> a >> b;
    if (a < b)
        swap(a, b);
    for (int i = 1; i <= a; i++)
    {
        fill(dp[i] + 1, dp[i] + i + 1, INT_MAX);
    }
    cout << solve(a, b);
    return 0;
}