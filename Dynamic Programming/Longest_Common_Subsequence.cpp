#include <bits/stdc++.h>
using namespace std;
const int M = 1000, N = 1000;
int dp[M + 1][N + 1];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m, n;
    cin >> m >> n;
    vector<int> A(m), B(n);
    for (auto &x : A)
        cin >> x;
    for (auto &x : B)
        cin >> x;
    for (int i = 1; i <= m; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            if (A[i - 1] == B[j - 1])
            {
                dp[i][j] = 1 + dp[i - 1][j - 1];
            }
        }
    }
    cout << dp[m][n] << "\n";
    vector<int> seq;
    for (int i = m, j = n; i > 0 && j > 0;)
    {
        if (A[i - 1] == B[j - 1])
        {
            seq.push_back(A[i - 1]);
            i--;
            j--;
        }
        else if (dp[i - 1][j] > dp[i][j - 1])
        {
            i--;
        }
        else
        {
            j--;
        }
    }
    for (int i = seq.size() - 1; i >= 0; i--)
        cout << seq[i] << " ";
    return 0;
}
