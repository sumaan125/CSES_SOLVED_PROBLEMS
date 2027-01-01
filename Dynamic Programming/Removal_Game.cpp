#include <bits/stdc++.h>
using namespace std;
const int N = 5000;
long long dp[N][N][2];
long long solve(int i, int j, int turn, vector<int> &A, vector<long long> &pre)
{
    if (i == j)
    {
        dp[i][j][turn] = A[i];
        return 0;
    }
    long long &ans = dp[i][j][turn];
    if (ans != -1e15)
        return pre[j + 1] - pre[i] - ans;
    ans = max(ans, A[i] + solve(i + 1, j, 1 - turn, A, pre));
    ans = max(ans, A[j] + solve(i, j - 1, 1 - turn, A, pre));
    return pre[j + 1] - pre[i] - ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> A(n);
    for (auto &x : A)
        cin >> x;
    vector<long long> pre(n + 1, 0);
    for (int i = 1; i <= n; i++)
        pre[i] = pre[i - 1] + A[i - 1];
    for (int i = 0; i < n; i++)
    {
        for (int j = i; j < n; j++)
        {
            dp[i][j][0] = dp[i][j][1] = -1e15;
        }
    }
    solve(0, n - 1, 0, A, pre);
    cout << dp[0][n - 1][0];
    return 0;
}