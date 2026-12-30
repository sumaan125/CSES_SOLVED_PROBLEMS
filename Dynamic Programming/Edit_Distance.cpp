#include <bits/stdc++.h>
using namespace std;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s, t;
    cin >> s >> t;
    if (s.length() > t.length())
        swap(s, t);
    int n = s.length(), m = t.length();
    vector<int> pre(n + 1, 0), curr(n + 1);
    for (int j = 1; j <= n; j++)
        pre[j] = j;
    for (int i = 1; i <= m; i++)
    {
        curr[0] = i;
        for (int j = 1; j <= n; j++)
        {
            curr[j] = 1 + min({pre[j], pre[j - 1], curr[j - 1]});
            if (t[i - 1] == s[j - 1])
            {
                curr[j] = min(curr[j], pre[j - 1]);
            }
        }
        swap(pre, curr);
    }
    cout << pre[n];
    return 0;
}