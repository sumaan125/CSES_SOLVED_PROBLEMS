#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
struct node
{
    long long sum, lazy_set, lazy_add;
    node(long long sum = 0, long long lazy_set = 0, long long lazy_add = 0) : sum(sum), lazy_set(lazy_set), lazy_add(lazy_add) {};
};
node segT[4 * N + 10];
node merge(const node &lc, const node &rc)
{
    return {lc.sum + rc.sum};
}

void apply(int id, int l, int r, long long lazy_set, long long lazy_add)
{
    if (lazy_set != 0)
    {
        segT[id].sum = lazy_set * (r - l + 1);
        segT[id].lazy_set = lazy_set;
        segT[id].lazy_add = 0;
    }
    if (lazy_add != 0)
    {
        segT[id].sum += lazy_add * (r - l + 1);
        segT[id].lazy_add += lazy_add;
    }
}

void push(int id, int l, int r)
{
    long long &lazy_set = segT[id].lazy_set, &lazy_add = segT[id].lazy_add;
    if ((lazy_add == 0 && lazy_set == 0) || (l == r))
        return;
    int mid = (l + r) >> 1;
    apply(id << 1, l, mid, lazy_set, lazy_add);
    apply(id << 1 | 1, mid + 1, r, lazy_set, lazy_add);
    lazy_set = lazy_add = 0;
}
void build(int id, int l, int r, auto &A)
{
    if (l == r)
    {
        segT[id] = A[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(id << 1, l, mid, A);
    build(id << 1 | 1, mid + 1, r, A);
    segT[id] = merge(segT[id << 1], segT[id << 1 | 1]);
}

void update(int id, int l, int r, int ql, int qr, int x, int type)
{
    if (ql > r || qr < l)
        return;
    if (ql <= l && r <= qr)
    {
        if (type == 1)
            apply(id, l, r, 0, x);
        else
            apply(id, l, r, x, 0);
        return;
    }
    push(id, l, r);
    int mid = (l + r) >> 1;
    update(id << 1, l, mid, ql, qr, x, type);
    update(id << 1 | 1, mid + 1, r, ql, qr, x, type);
    segT[id] = merge(segT[id << 1], segT[id << 1 | 1]);
}

long long query(int id, int l, int r, int ql, int qr)
{
    if (qr < l || ql > r)
        return 0;
    if (ql <= l && r <= qr)
        return segT[id].sum;
    push(id, l, r);
    int mid = (l + r) >> 1;
    return query(id << 1, l, mid, ql, qr) + query(id << 1 | 1, mid + 1, r, ql, qr);
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q, a, b, x;
    cin >> n >> q;
    vector<long long> A(n);
    for (auto &t : A)
        cin >> t;
    build(1, 0, n - 1, A);
    while (q--)
    {
        int ch;
        cin >> ch >> a >> b;
        if (ch == 3)
        {
            cout << query(1, 0, n - 1, a - 1, b - 1) << '\n';
        }
        else
        {
            cin >> x;
            update(1, 0, n - 1, a - 1, b - 1, x, ch);
        }
    }
    return 0;
}