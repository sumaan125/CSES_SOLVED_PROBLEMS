#include <bits/stdc++.h>
using namespace std;

void build(auto &FT, int n, auto &grid)
{
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            FT[i][j] += grid[i - 1][j - 1];
            int pj = j + (-j & j);
            if (pj <= n)
            {
                FT[i][pj] += FT[i][j];
            }
        }
    }
    for (int i = 1; i <= n; i++)
    {
        int pi = i + (-i & i);
        if (pi <= n)
        {
            for (int j = 1; j <= n; j++)
            {
                FT[pi][j] += FT[i][j];
            }
        }
    }
}

void update(auto &FT, int n, auto &grid, int x, int y, int delta)
{
    for (int i = y; i <= n; i += (-i & i))
    {
        for (int j = x; j <= n; j += (-j & j))
        {
            FT[i][j] += delta;
        }
    }
    grid[y - 1][x - 1] += delta;
}

int query(auto &FT, int n, int x, int y)
{
    int ans = 0;
    for (int i = y; i > 0; i -= (-i & i))
    {
        for (int j = x; j > 0; j -= (-j & j))
        {
            ans += FT[i][j];
        }
    }
    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q, y, x, y1, x1, y2, x2;
    char ch;
    cin >> n >> q;
    vector<vector<int>> grid(n, vector<int>(n));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> ch;
            grid[i][j] = ch == '*';
        }
    }

    vector<vector<int>> FT(n + 1, vector<int>(n + 1, 0));
    build(FT, n, grid);

    while (q--)
    {
        int choice;
        cin >> choice;
        if (choice == 1)
        {
            cin >> y >> x;
            int delta = grid[y - 1][x - 1] ? -1 : 1;
            update(FT, n, grid, x, y, delta);
        }
        else
        {
            cin >> y1 >> x1 >> y2 >> x2;
            cout << query(FT, n, x2, y2) - query(FT, n, x1 - 1, y2) - query(FT, n, x2, y1 - 1) + query(FT, n, x1 - 1, y1 - 1) << '\n';
        }
    }
    return 0;
}