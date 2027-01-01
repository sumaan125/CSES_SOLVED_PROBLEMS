#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<char>> grid(n, vector<char>(n));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> grid[i][j];
        }
    }
    string ans;
    queue<pii> q;
    vector<pii> curr;
    q.push({0, 0});
    while (!q.empty())
    {
        char mn = 'Z';
        int qsize = q.size();
        for (int i = 0; i < qsize; i++)
        {
            auto [x, y] = q.front();
            q.pop();
            mn = min(mn, grid[x][y]);
            curr.push_back({x, y});
        }
        ans += mn;
        for (auto &[x, y] : curr)
        {
            if (grid[x][y] != mn)
                continue;
            if (y + 1 < n && (q.empty() || q.back().first != x))
                q.push({x, y + 1});
            if (x + 1 < n && (q.empty() || q.back().first != x + 1))
                q.push({x + 1, y});
        }
        curr.clear();
    }
    cout << ans;
    return 0;
}