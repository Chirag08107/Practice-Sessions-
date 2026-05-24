#include <stdio.h>
#include <stdlib.h>

int n;
int x[100];

int valid(int row, int col)
{
  for (int i = 1; i < row; i++)
  {
    if (x[i] == col || abs(i - row) == abs(x[i] - col))
    {
      return 0;
    }
  }
  return 1;
}

int nQueens(int row)
{
  for (int i = 1; i <= n; i++)
  {
    if (valid(row, i))
    {
      x[row] = i;
      if (row == n)
      {
        for (int j = 1; j <= n; j++)
        {
          printf("%d ", x[j]);
        }
        printf("\n");
      }
      else
      {
        nQueens(row + 1);
      }
      x[row] = 0;
    }
  }
}

int main()
{
  scanf("%d", &n);
  nQueens(1);
}