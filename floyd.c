#include <stdio.h>
#include <limits.h>

#define V 4
#define INF 99999

void printMatrix(int dist[V][V])
{
  for (int i = 0; i < V; i++)
  {
    for (int j = 0; j < V; j++)
    {
      if (dist[i][j] == INF)
      {
        printf("INF ");
      }
      else
      {
        printf("%d ", dist[i][j]);
      }
    }
    printf("\n");
  }
}

int main()
{
  int graph[V][V] = {
      {0, 3, INF, 7},
      {8, 0, 2, INF},
      {5, INF, 0, 1},
      {2, INF, INF, 0}};

  int dist[V][V];
  for (int i = 0; i < V; i++)
  {
    for (int j = 0; j < V; j++)
    {
      dist[i][j] = graph[i][j];
    }
  }

  for (int k = 0; k < V; k++)
  {
    printf("Iteration %d (taking vertex %d as intermediate)\n", k, k + 1);
    for (int i = 0; i < V; i++)
    {
      for (int j = 0; j < V; j++)
      {
        if (dist[i][k] != INF && dist[k][j] != INF && dist[i][j] > dist[i][k] + dist[k][j])
        {
          dist[i][j] = dist[i][k] + dist[k][j];
        }
      }
    }
    printMatrix(dist);
  }

  printf("\nThe final shortest distance to each vertex is:\n");
  printMatrix(dist);
}