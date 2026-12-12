#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
struct node
{
    long long total, pre, suf, mxSub;
    node(long long total = 0, long long pre = 0, long long suf = 0, long long mxSub = 0) : total(total), pre(pre), suf(suf), mxSub(mxSub) {};
};
node segT[4 * N + 10];
node merge(const node &lc, const node &rc)
{
    return {lc.total + rc.total, max(lc.pre, lc.total + rc.pre), max(rc.suf, rc.total + lc.suf), max({lc.mxSub, rc.mxSub, lc.suf + rc.pre})};
}
void build(int id, int l, int r, vector<int> &A)
{
    if (l == r)
    {
        segT[id] = {A[l], A[l], A[l], A[l]};
        return;
    }
    int mid = (l + r) >> 1;
    build(id << 1, l, mid, A);
    build(id << 1 | 1, mid + 1, r, A);
    segT[id] = merge(segT[id << 1], segT[id << 1 | 1]);
}

node query(int id, int l, int r, int ql, int qr)
{
    if (qr < l || ql > r)
        return {0, 0, 0, 0};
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
    int n, q, a, b;
    cin >> n >> q;
    vector<int> A(n);
    for (auto &x : A)
        cin >> x;
    build(1, 0, n - 1, A);
    while (q--)
    {
        cin >> a >> b;
        cout << max(query(1, 0, n - 1, a - 1, b - 1).mxSub, 0LL) << '\n';
    }
    return 0;
}