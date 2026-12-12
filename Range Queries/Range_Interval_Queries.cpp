#include <bits/stdc++.h>
using namespace std;

void update(vector<int> &FT, int n, int i, int val)
{
    for (; i <= n; i += (-i & i))
    {
        FT[i] += val;
    }
}

int query(vector<int> &FT, int i)
{
    int ans = 0;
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
    int n, q, a, b, c, d;
    cin >> n >> q;
    vector<pair<int, int>> A(n);
    vector<tuple<int, int, int, int>> queries(2 * q);
    for (int i = 0; i < n; i++)
    {
        cin >> A[i].first;
        A[i].second = i + 1;
    }
    for (int i = 0; i < q; i++)
    {
        cin >> a >> b >> c >> d;
        queries[i] = {d, a, b, i + 1};
        queries[i + q] = {c - 1, a, b, -(i + 1)};
    }
    sort(A.begin(), A.end());
    sort(queries.begin(), queries.end());
    vector<int> ans(q + 1);
    vector<int> FT(n + 1, 0);
    int ptr = 0;
    for (auto &[k, a, b, id] : queries)
    {
        while (ptr < n && A[ptr].first <= k)
        {
            update(FT, n, A[ptr].second, 1);
            ptr++;
        }
        int cnt = query(FT, b) - query(FT, a - 1);
        if (id > 0)
            ans[id] += cnt;
        else
            ans[-id] -= cnt;
    }
    for (int i = 1; i <= q; i++)
        cout << ans[i] << '\n';
}