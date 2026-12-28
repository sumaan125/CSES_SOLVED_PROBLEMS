#include <bits/stdc++.h>
using namespace std;
const int X = 1e5;
long long dp[X + 1];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, x;
    cin >> n >> x;
    vector<int> p(n), cnt(n);
    for (int i = 0; i < n; i++)
        cin >> p[i];
    for (int i = 0; i < n; i++)
        cin >> cnt[i];
    memset(dp, 0LL, (x + 1) * sizeof(long long));
    for (int i = 1; i <= n; i++)
    {
        for (int j = x; j >= p[i - 1]; j--)
        {
            dp[j] = max(dp[j], dp[j - p[i - 1]] + cnt[i - 1]);
        }
    }
    cout << dp[x];
    return 0;
}