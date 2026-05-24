#include <stdio.h>
#include <math.h>

int max(int a, int b)
{
  return a > b ? a : b;
}

int digits(long long n)
{
  if (n == 0)
    return 1;
  int count = 0;
  while (n > 0)
  {
    count++;
    n /= 10;
  }
  return count;
}

long long karastuba(long long x, long long y)
{
  if (x < 10 || y < 10)
  {
    return x * y;
  }
  int n = max(digits(x), digits(y));
  int half = n / 2;
  long long p = (long long)pow(10, half);

  long long a = x / p;
  long long b = x % p;
  long long c = y / p;
  long long d = y % p;

  long long ac = karastuba(a, c);
  long long bd = karastuba(b, d);
  long long ad_bc = karastuba(a + b, c + d) - ac - bd;

  return ac * (long long)pow(10, 2 * half) + (ad_bc * p) + bd;
}

int main()
{
  long long x, y;
  scanf("%lld %lld", &x, &y);
  printf("Result = %lld", karastuba(x, y));
}