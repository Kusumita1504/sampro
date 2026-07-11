/*
The qn was given A and S find count of numbers from 1 to A with digit sum S
A<10^100 and S<=1000
*/
#include<iostream>
#include<bits/stdc++.h>
using namespace std;

int memo[102][1001][2];

int solve(string &limit, int len, int sum, bool tight)
{
  if(len == 0) return sum == 0;

  if(memo[len][sum][tight] == -1)
  {
    int ub = tight ? limit[limit.length() - len] - '0' : 9;
    int ans = 0;

    for(int i = 0; i <= ub; i++)
    {
        ans += solve(limit, len - 1, sum - i, tight & (ub == i));
    }
    memo[len][sum][tight] = ans;
  }
  return memo[len][sum][tight];
}

int main()
{
  string limit;
  int sum;

  cin >> limit;
  cin >> sum;

  memset(memo, -1, sizeof(memo));
  cout << solve(limit, limit.length(), sum, true) << " ";
  return 0;
}
