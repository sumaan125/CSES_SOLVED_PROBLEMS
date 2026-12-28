#include <bits/stdc++.h>
using namespace std;
const int N = 1e6;
int dp[N + 1];
int solve(int n)
{
    if (n == 0)
        return dp[n] = 0;
    int &ans = dp[n];
    if (ans != -1)
        return ans;
    ans = 1e9;
    string s = to_string(n);
    for (auto &c : s)
    {
        int d = c - '0';
        if (d == 0)
            continue;
        ans = min(ans, 1 + solve(n - d));
    }
    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    memset(dp + 1, -1, n * sizeof(int));
    cout << solve(n);
    return 0;
}