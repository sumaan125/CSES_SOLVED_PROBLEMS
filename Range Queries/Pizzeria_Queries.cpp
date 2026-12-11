#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
struct node
{
    long long add, diff;
    node(long long add = 0, long long diff = 0) : add(add), diff(diff) {}
};
node segT[4 * N + 10];
node merge(const node &lc, const node &rc)
{
    return {min(lc.add, rc.add), min(lc.diff, rc.diff)};
}
void build(int id, int l, int r, vector<int> &A)
{
    if (l == r)
    {
        segT[id] = {A[l] + l, A[l] - l};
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
        segT[id] = {val + pos, val - pos};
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
        return {LLONG_MAX, LLONG_MAX};
    if (ql <= l && r <= qr)
    {
        return segT[id];
    }
    int mid = (l + r) >> 1;
    node lc = query(id << 1, l, mid, ql, qr);
    node rc = query(id << 1 | 1, mid + 1, r, ql, qr);
    return merge(lc, rc);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q, k, x, ch;
    cin >> n >> q;
    vector<int> A(n);
    for (auto &x : A)
        cin >> x;
    build(1, 0, n - 1, A);
    while (q--)
    {
        cin >> ch;
        if (ch == 1)
        {
            cin >> k >> x;
            update(1, 0, n - 1, k - 1, x);
        }
        else
        {
            cin >> k;
            long long val1 = query(1, 0, n - 1, 0, k - 2).diff + k - 1;
            long long val2 = query(1, 0, n - 1, k - 1, n - 1).add - k + 1;
            cout << min(val1, val2) << '\n';
        }
    }
    return 0;
}