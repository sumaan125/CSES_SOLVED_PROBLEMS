#include <bits/stdc++.h>
using namespace std;

const int N = 2e5;
int segT[4 * N + 10];
void build(int id, int l, int r, vector<int> &pre)
{
    if (l == r)
    {
        segT[id] = pre[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(id << 1, l, mid, pre);
    build(id << 1 | 1, mid + 1, r, pre);
    segT[id] = max(segT[id << 1], segT[id << 1 | 1]);
}

void update(int id, int l, int r, int pos, int val)
{
    if (pos < l || pos > r)
        return;
    if (l == r)
    {
        segT[id] = val;
        return;
    }
    int mid = (l + r) >> 1;
    update(id << 1, l, mid, pos, val);
    update(id << 1 | 1, mid + 1, r, pos, val);
    segT[id] = max(segT[id << 1], segT[id << 1 | 1]);
}

int query(int id, int l, int r, int ql, int qr)
{
    if (qr < l || ql > r)
        return -1;
    if (ql <= l && r <= qr)
        return segT[id];
    int mid = (l + r) >> 1;
    return max(query(id << 1, l, mid, ql, qr), query(id << 1 | 1, mid + 1, r, ql, qr));
}

void modify(int k, int u, int n, map<int, set<int>> &pos, vector<int> &A)
{
    if (A[k - 1] == u)
        return;
    auto &oldS = pos[A[k - 1]];
    auto it1 = oldS.find(k - 1);
    int prevPos1 = it1 != oldS.begin() ? *prev(it1) : -1;
    auto nxt1 = next(it1);
    if (nxt1 != oldS.end())
        update(1, 0, n - 1, *nxt1, prevPos1);
    oldS.erase(it1);
    if (oldS.empty())
        pos.erase(A[k - 1]);

    auto &newS = pos[u];
    auto it2 = newS.lower_bound(k - 1);
    int prevPos2 = it2 != newS.begin() ? *prev(it2) : -1;
    update(1, 0, n - 1, k - 1, prevPos2);
    if (it2 != newS.end())
        update(1, 0, n - 1, *it2, k - 1);
    newS.insert(k - 1);
    A[k - 1] = u;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q, a, b, k, u;
    cin >> n >> q;
    vector<int> A(n), pre(n, -1);
    map<int, set<int>> pos;
    for (int i = 0; i < n; i++)
    {
        cin >> A[i];
        auto &old = pos[A[i]];
        if (!old.empty())
        {
            pre[i] = *old.rbegin();
        }
        old.insert(i);
    }
    build(1, 0, n - 1, pre);
    while (q--)
    {
        int ch;
        cin >> ch;
        if (ch == 1)
        {
            cin >> k >> u;
            modify(k, u, n, pos, A);
        }
        else
        {
            cin >> a >> b;
            if (query(1, 0, n - 1, a - 1, b - 1) < a - 1)
            {
                cout << "YES" << '\n';
            }
            else
            {
                cout << "NO" << '\n';
            }
        }
    }
    return 0;
}