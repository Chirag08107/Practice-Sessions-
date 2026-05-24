#include <stdio.h>

int swap(int *a, int *b)
{
  int temp = *a;
  *a = *b;
  *b = temp;
}

void sort(int n, int obj[2][n], int m)
{
  for (int i = 0; i < n; i++)
  {
    for (int j = 0; j < n - i - 1; j++)
    {
      double r1 = (double)obj[0][j] / obj[1][j];
      double r2 = (double)obj[0][j + 1] / obj[1][j + 1];

      if (r1 < r2)
      {
        swap(&obj[0][j], &obj[0][j + 1]);
        swap(&obj[1][j], &obj[1][j + 1]);
      }
    }
  }
}

double fknapsack(int n, int obj[2][n], int m)
{
  sort(n, obj, m);
  double profit = 0;
  for (int i = 0; i < n; i++)
  {
    if (obj[1][i] <= m)
    {
      profit += obj[0][i];
      m -= obj[1][i];
    }
    else
    {
      profit += ((double)obj[0][i] * m) / obj[1][i];
      break;
    }
  }
  return profit;
}

int main()
{
  int n;
  int m;
  scanf("%d", &n);
  scanf("%d", &m);
  int obj[2][n];
  for (int i = 0; i < 2; i++)
  {
    for (int j = 0; j < n; j++)
    {
      scanf("%d", &obj[i][j]);
    }
  }
  printf("Maximum profit is %.2lf", fknapsack(n, obj, m));
}
