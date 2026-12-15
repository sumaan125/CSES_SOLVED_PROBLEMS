#include <bits/stdc++.h>
using namespace std;

void update(auto &FT, int n, int i, long long delta)
{
    for (; i <= n; i += (-i & i))
    {
        FT[i] += delta;
    }
}
long long query(auto &FT, int i)
{
    long long ans = 0;
    for (; i > 0; i -= (-i & i))
    {
        ans += FT[i];
    }
    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q, a, b, choice;
    cin >> n >> q;
    vector<long long> A(n + 1, 0);
    for (int i = 1; i <= n; i++)
    {
        cin >> A[i];
        A[i] += A[i - 1];
    }
    vector<long long> FT0(n + 1, 0); // prefixSum of the coefficient of i^0
    vector<long long> FT1(n + 1, 0); // prefixsum of the coefficient of i
    vector<long long> FT2(n + 1, 0); // prefixsum of the coeeficient of i^2
    while (q--)
    {
        cin >> choice >> a >> b;
        if (choice == 1)
        {
            long long L = (b - a + 1), c2 = 1, c1 = 3 - 1LL * 2 * a, c0 = 1LL * (a - 1) * (a - 2);
            update(FT2, n, a, c2);
            update(FT2, n, b + 1, -c2);
            update(FT1, n, a, c1);
            update(FT1, n, b + 1, -c1);
            update(FT0, n, a, c0);
            update(FT0, n, b + 1, L * (L + 1) - c0);
        }
        else
        {
            long long pre2 = A[b] + (query(FT2, b) * b * b + query(FT1, b) * b + query(FT0, b)) / 2;
            a--;
            long long pre1 = A[a] + (query(FT2, a) * a * a + query(FT1, a) * a + query(FT0, a)) / 2;
            cout << pre2 - pre1 << '\n';
        }
    }
    return 0;
}