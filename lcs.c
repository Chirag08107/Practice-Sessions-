#include <stdio.h>
#include <string.h>

int max(int a, int b)
{
  return a > b ? a : b;
}

int lcs(int n, int m, char A[n], char B[m])
{
  int L[n + 1][m + 1];
  for (int i = 0; i < n; i++)
  {
    L[i][0] = 0;
  }
  for (int j = 0; j < m; j++)
  {
    L[0][j] = 0;
  }
  for (int i = 1; i <= n; i++)
  {
    for (int j = 1; j <= m; j++)
    {
      if (A[i - 1] == B[j - 1])
      {
        L[i][j] = L[i - 1][j - 1] + 1;
      }
      else
      {
        L[i][j] = max(L[i - 1][j], L[i][j - 1]);
      }
    }
  }
  return L[n][m];
}

int main()
{
  char A[] = "ace";
  char B[] = "abcde";
  printf("Longest Common Subsequence is %d", lcs(strlen(A), strlen(B), A, B));
}