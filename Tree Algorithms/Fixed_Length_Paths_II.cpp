#include <bits/stdc++.h>
using namespace std;
int n, k1, k2;
const int N = 2e5;
vector<int> adj[N + 1];
vector<int> cntNode[N + 1];
long long ans = 0;

int getCnt(vector<int> &A, int d, int a)
{
    int idx = a - 1 - d;
    if (idx < 0)
        return 0;
    if (idx >= a)
        return A[a - 1];
    return A[idx];
}

void dfs(int i, int p)
{
    vector<int> &A = cntNode[i];
    A.push_back(1);
    for (auto &c : adj[i])
    {
        if (c == p)
            continue;
        dfs(c, i);
        vector<int> &B = cntNode[c];
        B.push_back(B.back());
        if (A.size() < B.size())
            swap(A, B);
        int a = A.size(), b = B.size();
        for (int d = 0; d < b; d++)
        {
            int cnt = B[b - d - 1] - (b - d - 2 >= 0 ? B[b - d - 2] : 0);
            ans += 1LL * cnt * (getCnt(A, k1 - d, a) - getCnt(A, k2 - d + 1, a));
        }
        for (int d = 0; d < b; d++)
        {
            A[a - 1 - d] += B[b - 1 - d];
        }
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k1 >> k2;
    int a, b;
    for (int i = 1; i < n; i++)
    {
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    dfs(1, 0);
    cout << ans;
}