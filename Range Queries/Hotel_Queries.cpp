#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
int segT[4 * N + 10];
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
    segT[id] = max(segT[id << 1], segT[id << 1 | 1]);
}
int query(int id, int l, int r, int val)
{
    if (val > segT[id])
        return -1;
    if (l == r)
    {
        segT[id] -= val;
        return l;
    }
    int lc = id << 1, rc = id << 1 | 1, mid = (l + r) >> 1, ans = -1;
    if (val <= segT[lc])
        ans = query(lc, l, mid, val);
    else
        ans = query(rc, mid + 1, r, val);
    segT[id] = max(segT[lc], segT[rc]);
    return ans;
}
int main()
{
    int n, m;
    cin >> n >> m;
    vector<int> A(n);
    for (int i = 0; i < n; i++)
    {
        cin >> A[i];
    }
    build(1, 0, n - 1, A);
    for (int i = 0; i < m; i++)
    {
        int val;
        cin >> val;
        cout << query(1, 0, n - 1, val) + 1 << ' ';
    }
    return 0;
}