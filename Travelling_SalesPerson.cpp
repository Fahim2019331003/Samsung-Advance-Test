#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <bits/stdc++.h>
#define ll long long

using namespace std;

ll M[13][13];
ll dp[(1 << 13)][13];
ll n;

void init(int n)
{
    memset(dp, -1, sizeof dp);
}

ll f(ll mask, ll node)
{

    if (mask == (1 << n) - 1)
    {
        return M[node][0];
    }

    ll &R = dp[mask][node];

    if (R != -1)
        return R;

    ll ans = LLONG_MAX;

    for (int i = 0; i < n; i++)
    {
        if (mask & (1 << i) || i == node)
            continue;
        ans = min(ans, f(mask | (1 << i), i) + M[node][i]);
    }

    return R = ans;
}

void test()
{

    cin >> n;
    init(n);
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> M[i][j];
        }
    }

    ll ans = f(1 << 0, 0);

    cout << ans << endl;
}

int main()
{
    ll t;
    cin >> t;
    while (t--)
    {
        test();
    }

    return 0;
}