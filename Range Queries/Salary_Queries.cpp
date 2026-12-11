#include <bits/stdc++.h>
using namespace std;
const int N = 2e5, Q = 2e5;
int FT[N + Q + 1];
void build(int m)
{
    for (int i = 1; i <= m; i++)
    {
        int j = i + (-i & i);
        if (j <= m)
            FT[j] += FT[i];
    }
}
void update(int id, int m, int val)
{
    for (int i = id; i <= m; i += (-i & i))
    {
        FT[i] += val;
    }
}
int query(int id)
{
    int ans = 0;
    for (int i = id; i > 0; i -= (-i & i))
    {
        ans += FT[i];
    }
    return ans;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> A(n), B;
    vector<tuple<char, int, int>> C(q);
    for (auto &p : A)
    {
        cin >> p;
        B.push_back(p);
    }
    for (auto &[ch, u, v] : C)
    {
        cin >> ch >> u >> v;
        if (ch == '!')
        {
            B.push_back(v);
        }
    }
    sort(B.begin(), B.end());
    B.erase(unique(B.begin(), B.end()), B.end());
    int m = B.size();
    memset(FT, 0, (m + 1) * sizeof(int));
    for (auto &p : A)
    {
        int inx = lower_bound(B.begin(), B.end(), p) - B.begin() + 1;
        FT[inx]++;
    }
    build(m);
    for (auto &[ch, u, v] : C)
    {

        if (ch == '!')
        {
            int id1 = lower_bound(B.begin(), B.end(), A[u - 1]) - B.begin() + 1;
            int id2 = lower_bound(B.begin(), B.end(), v) - B.begin() + 1;
            update(id1, m, -1);
            update(id2, m, 1);
            A[u - 1] = v;
        }
        else
        {
            int id1 = lower_bound(B.begin(), B.end(), u) - B.begin();
            int id2 = upper_bound(B.begin(), B.end(), v) - B.begin();
            cout << query(id2) - query(id1) << '\n';
        }
    }
    return 0;
}