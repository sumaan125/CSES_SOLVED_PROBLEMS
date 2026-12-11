#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
struct node
{
    long long total, pre;
    node(long long total = 0, long long pre = 0) : total(total), pre(pre) {}
};
node segT[4 * N + 10];
node merge(const node &lc, const node &rc)
{
    return {lc.total + rc.total, max(lc.total + rc.pre, lc.pre)};
}
void build(int id, int l, int r, vector<int> &A)
{
    if (l == r)
    {
        segT[id] = {A[l], max(A[l], 0)};
        return;
    }
    int mid = (l + r) >> 1;
    build(id << 1, l, mid, A);
    build(id << 1 | 1, mid + 1, r, A);
    segT[id] = merge(segT[id << 1], segT[id << 1 | 1]);
}
void update(int id, int l, int r, int pos, int val)
{
    if (pos < l || pos > r)
        return;
    if (l == r)
    {
        segT[id] = {val, max(val, 0)};
        return;
    }
    int mid = (l + r) >> 1;
    update(id << 1, l, mid, pos, val);
    update(id << 1 | 1, mid + 1, r, pos, val);
    segT[id] = merge(segT[id << 1], segT[id << 1 | 1]);
}
node query(int id, int l, int r, int ql, int qr)
{
    if (qr < l || ql > r)
        return {0, 0};
    if (ql <= l && r <= qr)
        return segT[id];
    int mid = (l + r) >> 1;
    node lc = query(id << 1, l, mid, ql, qr);
    node rc = query(id << 1 | 1, mid + 1, r, ql, qr);
    return merge(lc, rc);
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q, k, u, a, b;
    cin >> n >> q;
    vector<int> A(n);
    for (auto &x : A)
        cin >> x;
    build(1, 0, n - 1, A);
    for (int i = 0; i < q; i++)
    {
        int ch;
        cin >> ch;
        if (ch == 1)
        {
            cin >> k >> u;
            update(1, 0, n - 1, k - 1, u);
        }
        else
        {
            cin >> a >> b;
            cout << query(1, 0, n - 1, a - 1, b - 1).pre << '\n';
        }
    }
    return 0;
}