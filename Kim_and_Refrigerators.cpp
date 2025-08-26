#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <cstring>
#define ll long long

using namespace std;

ll n;
ll X[20];
ll Y[20];
ll dp[(1 << 15)][15];

ll f(ll mask, ll node)
{
    if (mask == (1 << n) - 1)
    {
        if (node == 1)
        {
            return 0;
        }
        return 1e9;
    }

    ll &R = dp[mask][node];
    if (R != -1)
        return R;

    ll ans = 1e9;

    for (int i = 0; i < n; i++)
    {
        if (mask & (1 << i))
            continue;

        ans = min(ans, f((mask | (1 << i)), i) + abs(X[node] - X[i]) + abs(Y[node] - Y[i]));
    }

    return R = ans;
}

void init()
{
    memset(dp, -1, sizeof dp);
}

ll test()
{
    cin >> n;
    n += 2;
    init();
    for (int i = 0; i < n; i++)
    {
        cin >> X[i] >> Y[i];
    }

    return f((1 << 0), 0);
}

int main()
{

    ll t = 10;
    for (int i = 1; i <= t; i++)
    {
        cout << "# " << i << " " << test() << endl;
    }
    return 0;
}