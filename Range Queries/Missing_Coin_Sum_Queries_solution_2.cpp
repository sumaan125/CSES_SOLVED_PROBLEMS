#include <bits/stdc++.h>
using namespace std;
const int B = 30;
struct node
{
    long long sum[B];
    int mn[B];
    node(int x = 0)
    {
        memset(sum, 0, sizeof(sum));
        fill(mn, mn + B, INT_MAX);
        if (x)
        {
            int lg = 31 - __builtin_clz(x);
            sum[lg] = mn[lg] = x;
        }
    }
};
node merge(const node &lc, const auto &rc)
{
    node p;
    for (int i = 0; i < B; i++)
    {
        p.sum[i] = lc.sum[i] + rc.sum[i];
        p.mn[i] = min(lc.mn[i], rc.mn[i]);
    }
    return p;
}

void build(vector<node> &segT, vector<int> &coins, int n)
{
    for (int i = 0; i < n; i++)
    {
        segT[i + n] = node(coins[i]);
    }
    for (int i = n - 1; i > 0; i--)
    {
        segT[i] = merge(segT[2 * i], segT[2 * i + 1]);
    }
}

node query(vector<node> &segT, int ql, int qr, int n)
{
    node resl, resr;
    for (ql += n, qr += n; ql <= qr; ql >>= 1, qr >>= 1)
    {
        if (ql & 1)
            resl = merge(resl, segT[ql++]);
        if (!(qr & 1))
            resr = merge(segT[qr--], resr);
    }
    return merge(resl, resr);
}

long long get_ans(vector<node> &segT, int ql, int qr, int n)
{
    node val = query(segT, ql, qr, n);
    long long pre = 0;
    for (int i = 0; i < B; i++)
    {
        if (val.mn[i] == INT_MAX)
            continue;
        if (pre + 1 < val.mn[i])
            break;
        pre += val.sum[i];
    }
    return pre + 1;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> coins(n);
    for (auto &x : coins)
        cin >> x;
    vector<node> segT(2 * n);
    build(segT, coins, n);
    while (q--)
    {
        int a, b;
        cin >> a >> b;
        cout << get_ans(segT, a - 1, b - 1, n) << '\n';
    }
    return 0;
}