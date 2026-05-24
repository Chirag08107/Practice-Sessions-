#include <stdio.h>
#include <limits.h>

#define N 4

int minCost = INT_MAX;
int path[N];
int bestPath[N];
int visited[N];

int cost[N][N] = {
    {0, 10, 15, 20},
    {6, 13, 0, 12},
    {8, 8, 9, 0},
    {5, 0, 9, 10}};

void tsp(int count, int city, int currCost)
{
  path[count - 1] = city;

  if (count == N && cost[city][0] > 0)
  {
    int totalCost = cost[city][0] + currCost;
    if (totalCost < minCost)
    {
      minCost = totalCost;
      for (int i = 0; i < N; i++)
        bestPath[i] = path[i];
    }
    return;
  }

  for (int i = 0; i < N; i++)
  {
    if (!visited[i] && cost[city][i] > 0)
    {
      visited[i] = 1;
      tsp(count + 1, i, currCost + cost[city][i]);
      visited[i] = 0;
    }
  }
}

int main()
{
  for (int i = 0; i < N; i++)
  {
    visited[i] = 0;
  }
  visited[0] = 1;
  tsp(1, 0, 0);
  printf("Minimum cost is %d\n", minCost);

  printf("Path: ");
  for (int i = 0; i < N; i++)
  {
    printf("%d ", bestPath[i]);
  }
  printf("0\n");
}