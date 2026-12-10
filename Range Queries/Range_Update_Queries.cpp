#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
struct node
{
    long long sum, lazy;
    node()
    {
        sum = 0;
        lazy = 0;
    }
};
node segT[4 * N + 8];
void merge(int p, int lc, int rc)
{
    segT[p].sum = segT[lc].sum + segT[rc].sum;
}
void apply(int id, int l, int r, long long val)
{
    segT[id].sum += val * (r - l + 1);
    segT[id].lazy += val;
}
void push(int id, int l, int r)
{
    if (segT[id].lazy == 0 || l == r)
        return;
    int mid = (l + r) >> 1;
    apply(id << 1, l, mid, segT[id].lazy);
    apply(id << 1 | 1, mid + 1, r, segT[id].lazy);
    segT[id].lazy = 0;
}
void build(int id, int l, int r, vector<int> &A)
{
    if (l == r)
    {
        segT[id].sum = A[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(id << 1, l, mid, A);
    build(id << 1 | 1, mid + 1, r, A);
    merge(id, id << 1, id << 1 | 1);
}

void update(int id, int l, int r, int ql, int qr, int val)
{
    if (qr < l || ql > r)
        return;
    if (ql <= l && r <= qr)
    {
        apply(id, l, r, val);
        return;
    }
    push(id, l, r);
    int mid = (l + r) >> 1;
    update(id << 1, l, mid, ql, qr, val);
    update(id << 1 | 1, mid + 1, r, ql, qr, val);
    merge(id, id << 1, id << 1 | 1);
}

long long query(int id, int l, int r, int pos)
{
    if (pos < l || pos > r)
        return 0;
    if (l == r)
        return segT[id].sum;
    push(id, l, r);
    int mid = (l + r) >> 1;
    return query(id << 1, l, mid, pos) + query(id << 1 | 1, mid + 1, r, pos);
}

int main()
{
    int n, q, a, b, k, u;
    cin >> n >> q;
    vector<int> A(n);
    for (int i = 0; i < n; i++)
        cin >> A[i];
    build(1, 0, n - 1, A);
    for (int i = 0; i < q; i++)
    {
        int ch;
        cin >> ch;
        if (ch == 1)
        {
            cin >> a >> b >> u;
            update(1, 0, n - 1, a - 1, b - 1, u);
        }
        else
        {
            cin >> k;
            cout << query(1, 0, n - 1, k - 1) << '\n';
        }
    }
    return 0;
}
