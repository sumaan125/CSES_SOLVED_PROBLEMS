#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
struct node
{
    long long sum[31];
    int mn[31];
    node(int x = 0)
    {
        memset(sum, 0, sizeof(sum));
        fill(mn, mn + 31, INT_MAX);
        if (x)
        {
            int lg = 31 - __builtin_clz(x);
            sum[lg] = x;
            mn[lg] = x;
        }
    }
};
node segT[4 * N + 10];
node merge(const node &lc, const node &rc)
{
    node p;
    for (int i = 0; i < 31; i++)
    {
        p.sum[i] = lc.sum[i] + rc.sum[i];
        p.mn[i] = min(lc.mn[i], rc.mn[i]);
    }
    return p;
}
void build(int id, int l, int r, auto &A)
{
    if (l == r)
    {
        segT[id] = node(A[l]);
        return;
    }
    int m = (l + r) >> 1;
    build(id << 1, l, m, A);
    build(id << 1 | 1, m + 1, r, A);
    segT[id] = merge(segT[id << 1], segT[id << 1 | 1]);
}

node query(int id, int l, int r, int ql, int qr)
{
    if (ql > r || qr < l)
        return node(0);
    if (ql <= l && r <= qr)
        return segT[id];
    int m = (l + r) >> 1;
    return merge(query(id << 1, l, m, ql, qr), query(id << 1 | 1, m + 1, r, ql, qr));
}

long long get_ans(int n, int ql, int qr)
{
    node block = query(1, 0, n - 1, ql, qr);
    long long pre = 0;
    for (int i = 0; i < 31; i++)
    {
        if (block.sum[i] == 0)
            continue;
        if (block.mn[i] > pre + 1)
        {
            return pre + 1;
        }
        else
        {
            pre += block.sum[i];
        }
    }
    return pre + 1;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q, a, b;
    cin >> n >> q;
    vector<int> A(n);
    for (auto &t : A)
        cin >> t;
    build(1, 0, n - 1, A);
    while (q--)
    {
        cin >> a >> b;
        cout << get_ans(n, a - 1, b - 1) << '\n';
    }
    return 0;
}
