#include <bits/stdc++.h>
using namespace std;
const int N = 100, X = 1000;
bool dp[N + 1][N * X + 1];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> A(n);
    for (int &x : A)
        cin >> x;
    int total = accumulate(A.begin(), A.end(), 0);
    memset(dp[0], false, (total + 1) * sizeof(bool));
    dp[0][0] = true;
    for (int i = 1; i <= n; i++)
    {
        dp[i][0] = true;
        for (int j = 1; j <= total; j++)
        {
            dp[i][j] = dp[i - 1][j];
            if (j >= A[i - 1])
                dp[i][j] = dp[i][j] || dp[i - 1][j - A[i - 1]];
        }
    }
    int cnt = 0;
    vector<int> ans;
    for (int sum = 1; sum <= total; sum++)
    {
        if (dp[n][sum])
        {
            cnt++;
            ans.push_back(sum);
        }
    }
    cout << cnt << '\n';
    for (auto &sum : ans)
        cout << sum << " ";
    return 0;
}