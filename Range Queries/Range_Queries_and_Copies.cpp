#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
struct node
{
    long long sum;
    int lc, rc;
    node(long long sum = 0, int lc = -1, int rc = -1) : sum(sum), lc(lc), rc(rc) {};
};

node treeNode[25 * N];
int ptr = 0;

int merge(const int &lc, const int &rc)
{
    treeNode[ptr] = {treeNode[lc].sum + treeNode[rc].sum, lc, rc};
    return ptr++;
}

int build(int l, int r, auto &A)
{
    if (l == r)
    {
        treeNode[ptr] = {A[l], -1, -1};
        return ptr++;
    }
    int m = (l + r) >> 1;
    int lc = build(l, m, A);
    int rc = build(m + 1, r, A);
    return merge(lc, rc);
}

int update(int prev, int l, int r, int pos, int x)
{
    if (pos < l || pos > r)
        return prev;
    if (l == r)
    {
        treeNode[ptr] = {x, -1, -1};
        return ptr++;
    }
    int m = (l + r) >> 1;
    int lc = update(treeNode[prev].lc, l, m, pos, x);
    int rc = update(treeNode[prev].rc, m + 1, r, pos, x);
    return merge(lc, rc);
}

long long query(int curr, int l, int r, int ql, int qr)
{
    if (qr < l || ql > r)
        return 0;
    if (ql <= l && r <= qr)
        return treeNode[curr].sum;
    int m = (l + r) >> 1;
    return query(treeNode[curr].lc, l, m, ql, qr) + query(treeNode[curr].rc, m + 1, r, ql, qr);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q, a, b, x, k, choice;
    cin >> n >> q;
    vector<int> A(n);
    for (auto &t : A)
        cin >> t;
    vector<int> root;
    root.push_back(build(0, n - 1, A));
    while (q--)
    {
        cin >> choice >> k;
        if (choice == 1)
        {
            cin >> a >> x;
            root[k - 1] = update(root[k - 1], 0, n - 1, a - 1, x);
        }
        else if (choice == 2)
        {
            cin >> a >> b;
            cout << query(root[k - 1], 0, n - 1, a - 1, b - 1) << '\n';
        }
        else
        {
            root.push_back(root[k - 1]);
        }
    }
    return 0;
}