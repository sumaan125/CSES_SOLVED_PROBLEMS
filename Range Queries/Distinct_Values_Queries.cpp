#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
struct node
{
    int f, lc, rc;
    node(int f = 0, int lc = 0, int rc = 0) : f(f), lc(lc), rc(rc) {};
};
/* Maximum pool node: 
[2*N+Q*A*(logN+1)] with build, where A is numper of position in each update
[1+Q*A*(logN+1)] without build, where A is number of position in each update
*/
node treeNode[37 * N + 10]; 
int ptr = 1;
int root[N + 1];
int merge(int lc, int rc)
{
    treeNode[ptr] = {treeNode[lc].f + treeNode[rc].f, lc, rc};
    return ptr++;
}
int build(int l, int r)
{
    if (l == r)
    {
        treeNode[ptr] = node(0, -1, -1);
        return ptr++;
    }
    int mid = (l + r) >> 1;
    int lc = build(l, mid);
    int rc = build(mid + 1, r);
    return merge(lc, rc);
}

int update(int prev, int l, int r, int pos1, int pos2)
{
    if ((pos1 < l || pos1 > r) && (pos2 < l || pos2 > r))
        return prev;
    if (l == r)
    {
        treeNode[ptr] = {(l == pos1 ? 0 : 1), 0, 0};
        return ptr++;
    }
    int mid = (l + r) >> 1;
    int lc = update(treeNode[prev].lc, l, mid, pos1, pos2);
    int rc = update(treeNode[prev].rc, mid + 1, r, pos1, pos2);
    return merge(lc, rc);
}

int query(int curr, int l, int r, int ql, int qr)
{
    if (curr == 0 || qr < l || ql > r)
        return 0;
    if (ql <= l && r <= qr)
        return treeNode[curr].f;
    int mid = (l + r) >> 1;
    return query(treeNode[curr].lc, l, mid, ql, qr) + query(treeNode[curr].rc, mid + 1, r, ql, qr);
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
    root[0] = 0;
    unordered_map<int, int> last;
    last.reserve(n);
    for (int i = 1; i <= n; i++)
    {
        auto it = last.find(A[i - 1]);
        int lastPos = it == last.end() ? -1 : it->second;
        root[i] = update(root[i - 1], 0, n - 1, lastPos, i - 1);
        last[A[i - 1]] = i - 1;
    }
    while (q--)
    {
        cin >> a >> b;
        cout << query(root[b], 0, n - 1, a - 1, b - 1) << '\n';
    }
    return 0;
}