#include <stdio.h>
#include <limits.h>

#define V 5
#define E 10

struct Edge
{
  int u, v, w;
};

int main()
{
  struct Edge e[E] = {{0, 1, 4},
                      {0, 2, 3},
                      {1, 2, 1},
                      {1, 3, 2},
                      {2, 3, 4},
                      {3, 4, 2},
                      {4, 5, 6},
                      {2, 5, 5},
                      {1, 5, 7},
                      {0, 5, 8}};

  int dist[V];
  for (int i = 0; i < V; i++)
  {
    dist[i] = INT_MAX;
  }
  int source = 0;
  dist[source] = 0;

  printf("Initially: \n");
  printf("Vertex\tDistance from source\n");
  for (int k = 0; k < V; k++)
  {
    if (dist[k] == INT_MAX)
    {
      printf("%d\tINF\n", k);
    }
    else
    {
      printf("%d\t%d\n", k, dist[k]);
    }
  }

  for (int i = 0; i < V - 1; i++)
  {
    printf("Iteration: %d\n", i);
    for (int j = 0; j < E; j++)
    {
      int from = e[j].u;
      int to = e[j].v;
      int cost = e[j].w;
      if (dist[i] != INT_MAX && dist[to] > dist[from] + cost)
      {
        dist[to] = dist[from] + cost;
      }
    }
    printf("Vertex\tDistance from source\n");
    for (int k = 0; k < V; k++)
    {
      if (dist[k] == INT_MAX)
      {
        printf("%d\tINF\n", k);
      }
      else
      {
        printf("%d\t%d\n", k, dist[k]);
      }
    }
  }
  for (int j = 0; j < E; j++)
  {
    int u = e[j].u;
    int v = e[j].v;
    int w = e[j].w;

    if (dist[u] != INT_MAX && dist[u] + w < dist[v])
    {
      printf("\nGraph contains a negative weight cycle!\n");
      return 0;
    }
  }
}