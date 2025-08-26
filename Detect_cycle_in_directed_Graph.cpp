#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <climits>
#define ll long long
using namespace std;

ll n, m;
vector<int> adjlst[50];

bool white[50], gray[50], black[50];
ll parent[50];
vector<ll> ans_path;
ll ans_sum = LLONG_MAX;

void store_cycle(ll child, ll par)
{
    ll cur = child;
    vector<ll> path;
    path.push_back(cur);

    while (cur != par)
    {
        cur = parent[cur];
        // cout<<cur<<endl;
        path.push_back(cur);
    }

    vector<ll> ans = path;

    sort(ans.begin(), ans.end());

    ll sum = 0;
    for (auto i : ans)
        sum += i;

    if (sum < ans_sum)
    {
        ans_path = ans;
        ans_sum = sum;
    }
    else if (sum == ans_sum)
    {
        int x = ans_path.size();
        int y = ans.size();
        for (int i = 0; i < min(x, y); i++)
        {
            if (ans_path[i] != ans[i])
            {
                if (ans[i] < ans_path[i])
                    ans_path = ans;
                break;
            }
        }
    }
}

void dfs(ll node)
{
    // white[node]=0;
    gray[node] = 1;

    for (int i = 0; i < (ll)adjlst[node].size(); i++)
    {
        ll child = adjlst[node][i];

        if (gray[child])
        {
            // cout<<"HERE"<<endl;
            store_cycle(node, child);
        }
        else
        {
            parent[child] = node;
            dfs(child);
        }
    }
    gray[node] = 0;
    // black[node]=1;
    return;
}

void detect_cycle()
{

    for (int i = 1; i <= n; i++)
        white[i] = 1;

    for (int i = 1; i <= n; i++)
    {

        parent[i] = 0;
        dfs(i);
    }
}

void test()
{

    cin >> n >> m;
    for (int i = 0; i < m; i++)
    {
        ll x, y;
        cin >> x >> y;
        adjlst[x].push_back(y);
    }

    detect_cycle();
    for (auto i : ans_path)
        cout << i << " ";
    cout << endl;
}

int main()
{
    test();
    return 0;
}