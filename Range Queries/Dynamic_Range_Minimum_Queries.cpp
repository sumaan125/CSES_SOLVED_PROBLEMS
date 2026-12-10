#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
int segT[4 * N + 8];
void build(int id, int l, int r, vector<int> &A)
{
    if (l == r)
    {
        segT[id] = A[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(id << 1, l, mid, A);
    build(id << 1 | 1, mid + 1, r, A);
    segT[id] = min(segT[id << 1], segT[id << 1 | 1]);
}
void update(int id, int l, int r, int k, int u)
{
    if (k < l || k > r)
        return;
    if (l == r)
    {
        segT[id] = u;
        return;
    }
    int mid = (l + r) >> 1;
    update(id << 1, l, mid, k, u);
    update(id << 1 | 1, mid + 1, r, k, u);
    segT[id] = min(segT[id << 1], segT[id << 1 | 1]);
}
int query(int id, int l, int r, int a, int b)
{
    if (b < l || a > r)
        return INT_MAX;
    if (a <= l && r <= b)
        return segT[id];
    int mid = (l + r) >> 1;
    return min(query(id << 1, l, mid, a, b), query(id << 1 | 1, mid + 1, r, a, b));
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q, a, b, k, u;
    cin >> n >> q;
    vector<int> A(n);
    for (int i = 0; i < n; i++)
    {
        cin >> A[i];
    }
    build(1, 0, n - 1, A);
    for (int i = 0; i < q; i++)
    {
        int ch;
        cin >> ch;
        if (ch == 1)
        {
            cin >> k >> u;
            k--;
            update(1, 0, n - 1, k, u);
        }
        else
        {
            cin >> a >> b;
            a--;
            b--;
            cout << query(1, 0, n - 1, a, b) << '\n';
        }
    }
    return 0;
}