#include <bits/stdc++.h>
using namespace std;
const int N = 1e6, MOD = 1e9 + 7;
long long joined[N + 1], split[N + 1];
void precompute()
{
    joined[1] = split[1] = 1;
    for (int i = 2; i <= N; i++)
    {
        joined[i] = (2 * joined[i - 1] + split[i - 1]) % MOD;
        split[i] = (joined[i - 1] + 4 * split[i - 1]) % MOD;
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    precompute();
    int t, n;
    cin >> t;
    while (t--)
    {
        cin >> n;
        cout << (joined[n] + split[n]) % MOD << '\n';
    }
    return 0;
}