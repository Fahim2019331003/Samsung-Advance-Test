#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <vector>
#include <iostream>
#include <map>
#define ll long long
using namespace std;

ll M[30][30];

void init()
{
    for (int i = 0; i < 30; i++)
    {
        for (int j = 0; j < 30; j++)
            M[i][j] = 1e9;
    }
}

void test()
{
    ll n, k = 0;
    cin >> n;
    init();
    map<pair<ll, ll>, ll> mp;
    map<ll, pair<ll, ll>> mpr;
    ll sx, sy, tx, ty;
    cin >> sx >> sy >> tx >> ty;

    mp[{sx, sy}] = ++k;
    mpr[k] = {sx, sy};
    mp[{tx, ty}] = ++k;
    mpr[k] = {tx, ty};
    for (int i = 0; i < n; i++)
    {
        ll x1, y1, x2, y2, w;
        cin >> x1 >> y1 >> x2 >> y2 >> w;

        if (mp[{x1, y1}] == 0)
            mp[{x1, y1}] = ++k;
        if (mp[{x2, y2}] == 0)
            mp[{x2, y2}] = ++k;
        mpr[mp[{x1, y1}]] = {x1, y1};
        mpr[mp[{x2, y2}]] = {x2, y2};

        M[mp[{x1, y1}]][mp[{x2, y2}]] = min(M[mp[{x1, y1}]][mp[{x2, y2}]], w);
        M[mp[{x2, y2}]][mp[{x1, y1}]] = min(M[mp[{x2, y2}]][mp[{x1, y1}]], w);
    }
    if (sx == tx && sy == ty)
    {
        cout << 0 << endl;
        return;
    }
    for (int i = 1; i <= k; i++)
    {
        for (int j = 1; j <= k; j++)
        {
            if (i == j)
                M[i][j] = 0;
            else
                M[i][j] = min(M[i][j], abs(mpr[i].first - mpr[j].first) + abs(mpr[i].second - mpr[j].second));
        }
    }

    for (int l = 1; l <= k; l++)
    {
        for (int i = 1; i <= k; i++)
        {
            if (i == l)
                continue;
            for (int j = 1; j <= k; j++)
            {
                if (j == l)
                    continue;
                M[i][j] = min(M[i][j], M[i][l] + M[l][j]);
            }
        }
    }

    cout << M[1][2] << endl;
}

int main()
{

    ll t;
    cin >> t;
    while (t--)
        test();
    return 0;
}