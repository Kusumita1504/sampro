/*
first we supply
n m
n numbers, x co ordinates store it as ax[]
n numbers, y co ordinates store it as ay[]

m numbers, x coordinates store it as bx[]
m numbers, y coordinates store it as by[]

ax and ay array represents points in a 2d grid

consequent elements in bx and by represents two points that are connected to each other
It is sure that the points connects either vertically or horizontally

so the whole bx and by array if plotted in a 2d space would form a continuous line

 now our task was to find the number of points represented by ax and ay that lies on that
 continuous line represented by the bx and by arrays


 N < 10^6, M < 10^5 and 0 <= Axi,Ayi,Bxi,Byi <=10^9.

 Testcase 1:

 Input:

5 6
5 7 9 1 3
3 1 5 5 6
1 1 7 7 5 5
7 1 1 7 7 3

Output: 3

Testcase 2:

Input:

7 4
2 5 5 7 1 2 3
8 6 3 9 1 1 1
1 5 5 1
5 5 1 1

Output: 4

*/

#include<iostream>
#include<bits/stdc++.h>
using namespace std;
#define MAXN (1000*1000)

int ax[MAXN], ay[MAXN], bx[MAXN], by[MAXN];

int solve(int n, int m)
{
  set<pair<int, int>> x2y, y2x;
  for(int i = 0; i < n; i++)
  {
    x2y.insert({ax[i], ay[i]});
    y2x.insert({ay[i], ax[i]});
  }

  // x2y:
  // 5 7 9 1 3
  // 3 1 5 5 6

  // (1, 5) <- it1
  // (3, 6) <- it2
  // (5, 3)
  // (7, 1)
  // (9, 5)

// (1, 1) (1, 7)
  // y2x:
  //
  // (1, 7) <- it1
  // (3, 5)
  // (5, 1)
  // (5, 9
  // (6, 3)
  int count = 0;

  for(int i = 1; i < m; i++)
  {
    if(bx[i - 1] == bx[i])  // Horizontal line
    {
      int ty1 = min(by[i], by[i - 1]);
      int ty2 = max(by[i], by[i - 1]);

      auto it1 = x2y.lower_bound({bx[i], ty1});
      auto it2 = x2y.upper_bound({bx[i], ty2});

      auto it = it1;
      while(it != it2)
      {
        auto it3 = y2x.lower_bound({it -> second, it -> first});
        y2x.erase(it3);
        count++;
        it++;
      }
    }

    else // Vertical line
    {
      int tx1 = min(bx[i], bx[i - 1]);
      int tx2 = max(bx[i], bx[i - 1]);

      auto it1 = y2x.lower_bound({by[i], tx1});
      auto it2 = y2x.upper_bound({by[i], tx2});

      auto it = it1;

      while(it != it2)
      {
        auto it3 = x2y.lower_bound({it -> second, it -> first});
        x2y.erase(it3);
        it++;
        count++;
      }
    }
  }
  return count;
}

int main()
{
  cin.tie(NULL);
  cout.tie(NULL);
  int n, m;

  cin >> n >> m;

  for(int i = 0; i < n; i++)
    cin >> ax[i];

  for(int j = 0; j < n; j++)
    cin >> ay[j];

  for(int i = 0; i < m; i++)
    cin >> bx[i];

  for(int j = 0; j < m; j++)
    cin >> by[j];

    cout << solve(n, m) << " ";
    return 0;
}
