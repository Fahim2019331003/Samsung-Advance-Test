#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <cstring>
#define ll long long
using namespace std;

ll n;
ll M[15][5];
ll dp[15][5][2];
ll yy[3] = {-1, 0, 1};

ll dfs(ll x, ll y, ll bomb, ll idx)
{
    ll &R = dp[x][y][bomb];

    if (R != -1)
        return R;

    ll ans = 0;
    // bomb 1 -> still there
    // bomb 0 -> detonated

    bool flag = 0;
    if (M[x][y] == 2)
    {
        if (bomb == 0 && abs(x - idx) >= 5)
            return 0;
        if (bomb == 1)
            flag = 1;
    }
    for (int i = 0; i < 3; i++)
    {
        ll new_x = x - 1;
        ll new_y = y + yy[i];

        if (new_x < 0 || new_y < 0 || new_y >= 5)
            continue;

        if (!flag)
            ans = max(ans, dfs(new_x, new_y, bomb, idx));
        if (bomb == 1)
        {
            ans = max(ans, dfs(new_x, new_y, 0, x));
        }
    }
    if (M[x][y] == 1)
    {
        ans++;
        // cout<<x<<" "<<y<<" "<<bomb<<" "<<idx<<endl;
    }

    return R = ans;
}

ll test()
{
    cin >> n;

    for (int i = 0; i < n + 1; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (i != n)
                cin >> M[i][j];
            else
                M[i][j] = 0;
        }
    }
    memset(dp, -1, sizeof dp);

    return dfs(n, 2, 1, -1);
}

int main()
{
    ll t;
    cin >> t;
    for (int i = 1; i <= t; i++)
        cout << "#" << i << " " << test() << endl;
    return 0;
}