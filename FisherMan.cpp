#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <cstring>
#define ll long long
using namespace std;

ll spot[3];
vector<ll> v;
ll n, m;
ll dp[16][16];
ll ans = 1e9;

ll f(ll i, ll j)
{
    if (i >= n)
    {
        if (j == m)
            return 0;
        else
            return 1e9;
    }
    if (j == m)
        return 0;
    ll &R = dp[i][j];

    if (R != -1)
        return R;

    ll ans = 1e9;

    ans = min(ans, f(i + 1, j));
    ans = min(ans, f(i + 1, j + 1) + abs(v[j] - i - 1) + 1);

    return R = ans;
}

void test()
{

    cin >> n;
    for (int i = 0; i < 3; i++)
        cin >> spot[i];
    for (int i = 0; i < 3; i++)
    {
        ll x;
        cin >> x;
        for (int j = 0; j < x; j++)
        {
            v.push_back(spot[i]);
        }
    }
    m = v.size();
    memset(dp, -1, sizeof dp);

    cout << f(0, 0) << endl;
}

int main()
{
    test();
    return 0;
}