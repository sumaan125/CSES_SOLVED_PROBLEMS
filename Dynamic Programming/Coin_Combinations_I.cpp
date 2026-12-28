#include <bits/stdc++.h>
using namespace std;
const int X = 1e6, MOD = 1e9 + 7;
long long dp[X + 1];
long long solve(vector<int> &A, int target)
{
    if (target == 0) return dp[0] = 1;
    long long &ans = dp[target];
    if (ans != -1) return ans;
    ans = 0;
    for (auto &c : A)
    {
        if (c > target) break;
        ans = (ans + solve(A, target - c)) % MOD;
    }
    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, x;
    cin >> n >> x;
    vector<int> A(n);
    for (auto &c : A) cin >> c;
    sort(A.begin(), A.end());
    memset(dp + 1, -1LL, x * sizeof(long long));
    cout << solve(A, x);
}
