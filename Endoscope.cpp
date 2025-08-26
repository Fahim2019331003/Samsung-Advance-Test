#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <queue>
#include <set>
#define ll long long

using namespace std;

ll n, m, vx, vy, L;
ll M[1002][1002];
ll chk[1002][1002];

ll xx[8][4] = {
    {0, 0, 0, 0},
    {0, 0, 1, -1},
    {1, -1, 0, 0},
    {0, 0, 0, 0},
    {-1, 0, 0, 0},
    {1, 0, 0, 0},
    {1, 0, 0, 0},
    {-1, 0, 0, 0}};

ll yy[8][4] = {
    {0, 0, 0, 0},
    {1, -1, 0, 0},
    {0, 0, 0, 0},
    {1, -1, 0, 0},
    {0, 1, 0, 0},
    {0, 1, 0, 0},
    {0, -1, 0, 0},
    {0, -1, 0, 0}};

ll prop[8][4] = {
    //     L R U D
    {0, 0, 0, 0},
    {1, 1, 1, 1},
    {0, 0, 1, 1},
    {1, 1, 0, 0},
    {0, 1, 1, 0},
    {0, 1, 0, 1},
    {1, 0, 0, 1},
    {1, 0, 1, 0}};

void init()
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
            chk[i][j] = 0;
    }
}

void bfs()
{
    queue<pair<ll, ll>> q;
    q.push({vx, vy});
    chk[vx][vy] = 1;
    ll ans = 0;
    while (!q.empty())
    {
        pair<ll, ll> p = q.front();

        q.pop();
        ll k = M[p.first][p.second];
        if (k == 0)
            continue;
        ans++;
        // cout<<p.first<<" "<<p.second<<endl;
        ll range;
        if (k == 1)
        {
            range = 4;
        }
        else
            range = 2;

        for (int i = 0; i < range; i++)
        {
            ll x = xx[k][i] + p.first;
            ll y = yy[k][i] + p.second;
            ll value;
            if (x == p.first)
            {
                if (yy[k][i] == 1)
                    value = 0;
                else
                    value = 1;
            }
            else
            {
                if (xx[k][i] == 1)
                    value = 2;
                else
                    value = 3;
            }

            if (x < 0 || x >= n || y < 0 || y >= m)
                continue;

            if (chk[x][y] == 0)
            {

                ll vv = chk[p.first][p.second] + 1;
                ll kk = M[x][y];
                if (vv <= L)
                {

                    if (prop[kk][value] == 1)
                    {
                        q.push({x, y});
                        chk[x][y] = vv;
                    }
                }
            }
        }
    }

    cout << ans << endl;
}

void test()
{
    cin >> n >> m >> vx >> vy >> L;
    init();

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> M[i][j];
        }
    }

    bfs();
}

int main()
{
    ll t;
    cin >> t;
    while (t--)
        test();
    return 0;
}