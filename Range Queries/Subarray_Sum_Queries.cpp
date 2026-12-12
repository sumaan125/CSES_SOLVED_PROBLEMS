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

void update(int id, int l, int r, int pos, int val)
{
    if (pos < l || pos > r)
        return;
    if (l == r)
    {
        segT[id] = {val, val, val, val};
        return;
    }
    int mid = (l + r) >> 1;
    update(id << 1, l, mid, pos, val);
    update(id << 1 | 1, mid + 1, r, pos, val);
    segT[id] = merge(segT[id << 1], segT[id << 1 | 1]);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k, x;
    cin >> n >> m;
    vector<int> A(n);
    for (auto &x : A)
        cin >> x;
    build(1, 0, n - 1, A);
    for (int i = 0; i < m; i++)
    {
        cin >> k >> x;
        update(1, 0, n - 1, k - 1, x);
        cout << max(segT[1].mxSub, 0LL) << '\n';
    }
    return 0;
}
