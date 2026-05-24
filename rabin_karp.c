#include <stdio.h>
#include <math.h>
#include <string.h>

void rabinKarp(char txt[], char pat[])
{
  int n = strlen(txt);
  int m = strlen(pat);
  int p = 0, t = 0, h = 1, d = 256, q = 101;
  h = (int)pow(d, m - 1) % q;

  for (int i = 0; i < m; i++)
  {
    p = (d * p + pat[i]) % q;
    t = (d * t + txt[i]) % q;
  }

  for (int i = 0; i <= n - m; i++)
  {
    if (p == t)
    {
      int j;
      for (j = 0; j < m; j++)
      {
        if (txt[i + j] != pat[j])
          break;
      }
      if (j == m)
      {
        printf("Pattern found at index %d\n", i);
      }
    }
    if (i < n - m)
    {
      t = (d * (t - txt[i] * h) + txt[i + m]) % q;
      if (t < 0)
      {
        t += q;
      }
    }
  }
}

int main()
{
  char txt[] = "GEEKS FOR GEEKS";
  char pat[] = "GEEKS";
  rabinKarp(txt, pat);
}