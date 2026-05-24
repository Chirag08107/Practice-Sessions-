#include <stdio.h>

typedef struct
{
  int x, y;
} Point;

Point p0;

void swap(Point *p1, Point *p2)
{
  Point temp = *p1;
  *p1 = *p2;
  *p2 = temp;
}

int orientation(Point p1, Point p2, Point p3)
{
  int value = (p2.y - p1.y) * (p3.x - p2.x) - (p2.x - p1.x) * (p3.y - p2.y);
  if (value == 0)
    return 0;
  return value > 0 ? 1 : 2;
}

int dist(Point p1, Point p2)
{
  return (p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y);
}

void sort(Point points[], int n)
{
  for (int i = 1; i < n - 1; i++)
  {
    for (int j = i + 1; j < n; j++)
    {
      int o = orientation(p0, points[i], points[j]);
      if (o == 1 || (o == 0 && dist(p0, points[i]) > dist(p0, points[j])))
      {
        swap(&points[i], &points[j]);
      }
    }
  }
}

void grahamScan(Point points[], int n)
{
  int min = 0;
  for (int i = 0; i < n; i++)
  {
    if (points[i].y < points[min].y || (points[i].y == points[min].y && points[i].x < points[min].x))
    {
      min = i;
    }
  }
  swap(&points[0], &points[min]);
  p0 = points[0];

  sort(points, n);
  Point stack[100];
  int top = -1;
  stack[++top] = points[0];
  stack[++top] = points[1];
  stack[++top] = points[2];

  for (int i = 3; i < n; i++)
  {
    while (top >= 1 && orientation(stack[top - 1], stack[top], points[i]) != 2)
    {
      top--;
    }
    stack[++top] = points[i];
  }

  printf("Convex Hull:\n");
  for (int i = 0; i <= top; i++)
  {
    printf("(%d, %d)\n", stack[i].x, stack[i].y);
  }
}

int main()
{
  Point points[] = {{0, 2}, {4, 5}, {3, 0}, {7, 7}, {1, -3}, {10, 3}};
  int n = sizeof(points) / sizeof(points[0]);
  grahamScan(points, n);
}