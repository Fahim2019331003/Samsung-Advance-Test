#include <bits/stdc++.h>
using namespace std;

int dp[303][303]; // dp[left][right] stores max score between left and right (exclusive)
vector<int> nums;

int solve(int left, int right)
{
    if (right - left <= 1)
        return 0; // No balloon to burst in between

    if (dp[left][right] != -1)
        return dp[left][right];

    int ans = 0;

    for (int i = left + 1; i < right; ++i)
    {
        // Try bursting balloon i last in the interval (left, right)

        int gain;
        int nn = nums.size();
        if (left == 0 && right == nn - 1)
        {
            // Last balloon in full range
            gain = nums[left] * nums[i] * nums[right];
        }
        else if (left == 0)
        {
            gain = nums[right];
        }
        else if (right == nn - 1)
        {
            gain = nums[left];
        }
        else
        {
            gain = nums[left] * nums[right];
        }

        int total = solve(left, i) + solve(i, right) + gain;
        ans = max(ans, total);
    }

    return dp[left][right] = ans;
}

int main()
{
    int n;
    cin >> n;
    vector<int> input(n);
    for (int &x : input)
        cin >> x;

    // Remove zeroes and pad with 1s
    nums.push_back(1);
    for (int x : input)
    {
        if (x > 0)
            nums.push_back(x);
    }
    nums.push_back(1);

    memset(dp, -1, sizeof(dp));

    cout << solve(0, nums.size() - 1) << endl;
    return 0;
}