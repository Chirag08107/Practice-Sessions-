#include <stdio.h>

int max(int a, int b)
{
  return a > b ? a : b;
}

int knap(int n, int m, int p[n], int w[n])
{
  int T[n + 1][m + 1];

  for (int i = 0; i <= n; i++)
  {
    T[i][0] = 0;
  }
  for (int j = 0; j <= m; j++)
  {
    T[0][j] = 0;
  }
  for (int i = 1; i <= n; i++)
  {
    for (int j = 1; j <= m; j++)
    {
      if (w[i - 1] <= j)
      {
        T[i][j] = max(T[i - 1][j], T[i - 1][j - w[i - 1]] + p[i - 1]);
      }
      else
      {
        T[i][j] = T[i - 1][j];
      }
    }
  }
  return T[n][m];
}

int main()
{
  int n, m;
  scanf("%d", &n);
  scanf("%d", &m);
  int p[n];
  int w[n];
  for (int i = 0; i < n; i++)
  {
    scanf("%d", &p[i]);
  }
  for (int i = 0; i < n; i++)
  {
    scanf("%d", &w[i]);
  }
  printf("Maximum profit is %d\n", knap(n, m, p, w));
}
