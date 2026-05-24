#include <stdio.h>
#include <limits.h>

int mcm(int n, int d[n])
{
  int M[n][n];
  for (int i = 0; i < n; i++)
  {
    M[i][i] = 0;
  }
  for (int diff = 1; diff < n; diff++)
  {
    for (int i = 1; i <= n - diff; i++)
    {
      int j = i + diff;
      M[i][j] = INT_MAX;
      for (int k = i; k < j; k++)
      {
        int cost = M[i][k] + M[k + 1][j] + (d[i - 1] * d[k] * d[j]);
        if (cost < M[i][j])
        {
          M[i][j] = cost;
        }
      }
    }
  }
  return M[1][n - 1];
}
