#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <cstring>
#define ll long long
using namespace std;

ll M[15][15];
ll n, m;
ll visited[15][15];
ll xx[4] = {-1, 1, 0, 0};
ll yy[4] = {0, 0, -1, 1};

ll bfs(ll x, ll y, ll height)
{
    visited[x][y] = 1;

    if (M[x][y] == 3)
        return 1;

    ll ans = 0;

    for (int i = 0; i < 2; i++)
    {
        for (int j = 1; j <= height; j++)
        {
            ll new_x = x + xx[i] * j;
            ll new_y = y;

            if (new_x < 0 || new_x >= n)
            {
                continue;
            }
            if (visited[new_x][new_y] == 0 && M[new_x][new_y] != 0)
            {
                ans = max(ans, bfs(new_x, new_y, height));
            }
        }
    }

    for (int i = 2; i < 4; i++)
    {
        ll new_x = x + xx[i];
        ll new_y = y + yy[i];

        if (new_x < 0 || new_x >= n || new_y < 0 || new_y >= m)
        {
            continue;
        }
        if (visited[new_x][new_y] == 0 && M[new_x][new_y] != 0)
        {
            ans = max(ans, bfs(new_x, new_y, height));
        }
    }

    return ans;
}

int main()
{

    cin >> n >> m;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> M[i][j];
        }
    }

    for (int i = 0; i <= n; i++)
    {
        memset(visited, 0, sizeof visited);
        if (bfs(n - 1, 0, i))
        {
            cout << i << endl;
            break;
        }
    }

    return 0;
}