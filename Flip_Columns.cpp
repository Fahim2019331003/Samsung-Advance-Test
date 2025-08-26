#include <bits/stdc++.h>
#define ll long long
#define pb push_back
#define mod 1000000007

using namespace std;

void test()
{

    ll n, m, k;
    cin >> n >> m >> k;
    ll M[n][m];
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
            cin >> M[i][j];
    }
    ll ans = 0;
    map<vector<ll>, ll> mp;
    for (int i = 0; i < n; i++)
    {
        vector<ll> v;
        for (int j = 0; j < m; j++)
        {
            if (!M[i][j])
            {
                v.push_back(j);
            }
        }
        mp[v]++;
    }

    for (auto i : mp)
    {
        vector<ll> v = i.first;

        ll nn = v.size();
        if (k >= nn && (k - nn) % 2 == 0)
        {
            ans = max(ans, i.second);
        }
    }
    cout << ans << endl;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    ll t = 1;
    // cin>> t;
    while (t--)
        test();

    return 0;
}
