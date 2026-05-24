#include <stdio.h>
#include <limits.h>

int start = 0, end = 0, tempstart = 0;

int max(int a, int b, int c)
{
  if (a > b && a > c)
    return a;
  else if (b > a && b > c)
    return b;
  else
    return c;
}

int crossSum(int l, int mid, int h, int n, int arr[n])
{
  int leftMax = INT_MIN;
  int leftIndex = mid;
  int sum = 0;
  for (int i = mid; i >= l; i--)
  {
    sum += arr[i];
    if (sum > leftMax)
    {
      leftMax = sum;
      leftIndex = i;
    }
  }
  int rightMax = INT_MIN;
  int rightIndex = mid + 1;
  sum = 0;
  for (int i = mid + 1; i <= h; i++)
  {
    sum += arr[i];
    if (sum > rightMax)
    {
      rightMax = sum;
      rightIndex = i;
    }
  }
  tempstart = leftIndex;
  end = rightIndex;
  return leftMax + rightMax;
}

int mss(int l, int h, int n, int arr[n])
{
  if (l == h)
  {
    if (arr[l] > 0)
    {
      start = end = l;
    }
    return arr[l];
  }
  int mid = (l + h) / 2;
  int left = mss(l, mid, n, arr);
  int right = mss(mid + 1, h, n, arr);
  int cross = crossSum(l, mid, h, n, arr);
  int result = max(left, right, cross);
  if (result == cross)
  {
    start = tempstart;
  }
  return result;
}

int main()
{
  int n = 10;
  int arr[] = {3, -7, 10, -2, -1, 7, -11, -5, 9, 3};
  printf("Maximum Subarray sum is %d\n", mss(0, n - 1, n, arr));
  printf("Subarray: ");
  for (int i = start; i <= end; i++)
  {
    printf("%d ", arr[i]);
  }
}