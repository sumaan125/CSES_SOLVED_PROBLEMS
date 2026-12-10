#include <bits/stdc++.h>
using namespace std;
const int N = 2e5;
int segT[4 * N + 10];
void build(int id, int l, int r)
{
    if (l == r)
    {
        segT[id] = 1;
        return;
    }
    int mid = (l + r) >> 1;
    build(id << 1, l, mid);
    build(id << 1 | 1, mid + 1, r);
    segT[id] = segT[id << 1] + segT[id << 1 | 1];
}

int query(int id, int l, int r, int preSum)
{
    if (l == r)
    {
        segT[id]--;
        return l;
    }
    int ans, mid = (l + r) >> 1;
    if (preSum > segT[id << 1])
    {
        ans = query(id << 1 | 1, mid + 1, r, preSum - segT[id << 1]);
    }
    else
        ans = query(id << 1, l, mid, preSum);
    segT[id] = segT[id << 1] + segT[id << 1 | 1];
    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, pos;
    cin >> n;
    vector<int> A(n);
    for (int i = 0; i < n; i++)
    {
        cin >> A[i];
    }
    build(1, 0, n - 1);
    for (int i = 0; i < n; i++)
    {
        cin >> pos;
        cout << A[query(1, 0, n - 1, pos)] << ' ';
    }
    return 0;
}
