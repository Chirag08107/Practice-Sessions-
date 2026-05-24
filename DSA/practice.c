#include <stdio.h>
#include <stdlib.h>
struct Employee
{
  char name[50];
  int age;
  int exp;
};

void display(struct Employee e[], int n)
{
  int i;
  printf("\nName\tAge\tExperience\n");
  for (i = 0; i < n; i++)
  {
    printf("%s\t%d\t%d\n", e[i].name, e[i].age, e[i].exp);
  }
}
/*
void selectionSort(struct Employee e[], int n)
{
  int i = 0;
  int k, j;
  struct Employee temp;
  for (i = 0; i < n - 1; i++)
  {
    for (j = k = i; j < n; j++)
    {
      if (e[j].exp < e[k].exp)
      {
        k = j;
      }
    }
    temp = e[i];
    e[i] = e[k];
    e[k] = temp;
  }
}

void insertionSort(struct Employee e[], int n)
{
  int j;
  struct Employee x;
  for (int i = 0; i < n; i++)
  {
    j = i - 1;
    x = e[i];
    while (j >= 0 && e[j].exp > x.exp)
    {
      e[j + 1] = e[j];
      j--;
    }
    e[j + 1] = x;
  }
}
*/
void countSort(struct Employee e[], int n)
{
  int i, max = e[0].exp;
  for (i = 0; i < n; i++)
  {
    if (e[i].exp > max)
    {
      max = e[i].exp;
    }
  }

  int *count = (int *)calloc(max + 1, sizeof(int));
  struct Employee *output = (struct Employee *)malloc(n * sizeof(struct Employee));

  for (i = 0; i <= max; i++)
  {
    count[i] = 0;
  }

  for (i = 0; i < n; i++)
  {
    count[e[i].exp]++;
  }

  for (i = 1; i <= max; i++)
  {
    count[i] += count[i - 1];
  }

  for (i = n - 1; i >= 0; i--)
  {
    output[count[e[i].exp] - 1] = e[i];
    count[e[i].exp]--;
  }

  for (i = 0; i < n; i++)
  {
    e[i] = output[i];
  }

  free(count);
  free(output);
}

int partition(struct Employee e[], int low, int high)
{
  int pivot = e[low].exp;
  int i = low + 1, j = high;
  while (1)
  {
    while (i <= high && e[i].exp <= pivot)
    {
      i++;
    }
    while (j >= low && e[j].exp > pivot)
    {
      j--;
    }
    if (i >= j)
    {
      break;
    }
    struct Employee temp = e[i];
    e[i] = e[j];
    e[j] = temp;
  }
  struct Employee temp = e[low];
  e[low] = e[j];
  e[j] = temp;
  return j;
}
int quickSort(struct Employee e[], int low, int high)
{
  if (low < high)
  {
    int pi = partition(e, low, high);
    quickSort(e, low, pi - 1);
    quickSort(e, pi + 1, high);
  }
}

int main()
{
  int n;
  printf("Enter number of employees: ");
  scanf("%d", &n);
  struct Employee emp[n];
  int i, choice;
  for (i = 0; i < n; i++)
  {
    printf("\nEnter details for employee %d:\n", i + 1);
    printf("Name: ");
    scanf("%s", emp[i].name);
    printf("Age: ");
    scanf("%d", &emp[i].age);
    printf("Experience: ");
    scanf("%d", &emp[i].exp);
  }

  quickSort(emp, 0, n - 1);
  display(emp, n);
}