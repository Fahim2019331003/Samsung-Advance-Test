#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#define ll long long
using namespace std;

ll l;

class Node
{
public:
    ll value;
    Node *left, *right;
    Node(ll val)
    {
        value = val;
        left = NULL;
        right = NULL;
    }
};

Node *getTree(string &s, ll &i)
{
    ll n = s.size();
    if (i >= n || s[i] != '(')
        return NULL;
    i++;
    if (s[i] == ')')
    {
        i++;
        return NULL;
    }

    ll val = 0;
    while (s[i] >= '0' && s[i] <= '9')
    {
        val *= 10;
        val += s[i] - '0';
        i++;
    }

    Node *node = new Node(val);

    node->left = getTree(s, i);
    node->right = getTree(s, i);
    i++;

    return node;
}

void printTree(Node *root)
{
    if (root == NULL)
        return;

    cout << root->value << endl;

    printTree(root->left);
    printTree(root->right);
}

void dfs(Node *cur, ll depth, ll &sum)
{
    if (cur == NULL)
        return;

    if (depth == l)
        sum += cur->value;

    if (cur->left != NULL)
        dfs(cur->left, depth + 1, sum);
    if (cur->right != NULL)
        dfs(cur->right, depth + 1, sum);
}

void test()
{

    cin >> l;
    string s;
    cin >> s;
    ll indx = 0;
    Node *root = getTree(s, indx);

    // printTree(root);
    ll sum = 0;
    dfs(root, 0, sum);

    cout << sum << endl;
}

int main()
{
    test();
    return 0;
}
