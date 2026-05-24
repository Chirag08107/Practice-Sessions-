#include <stdio.h>
#include <stdlib.h>

struct Node
{
  char data;
  int freq;
  struct Node *left, *right;
};

struct Node *heap[100];
int size = 0;

void swap(struct Node **a, struct Node **b)
{
  struct Node *temp = *a;
  *a = *b;
  *b = temp;
}

struct Node *createNode(char data, int freq)
{
  struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
  newNode->data = data;
  newNode->freq = freq;
  newNode->left = newNode->right = NULL;
  return newNode;
}

void insertNode(struct Node *node)
{
  heap[size] = node;
  int i = size;
  size++;
  while (i > 0 && heap[i]->freq < heap[(i - 1) / 2]->freq)
  {
    swap(&heap[i], &heap[(i - 1) / 2]);
    i = (i - 1) / 2;
  }
}

void heapify(int i)
{
  int smallest = i;
  int left = 2 * i + 1;
  int right = 2 * i + 2;
  if (left < size && heap[left]->freq < heap[smallest]->freq)
    smallest = left;
  if (right < size && heap[right]->freq < heap[smallest]->freq)
    smallest = right;
  if (smallest != i)
  {
    swap(&heap[smallest], &heap[i]);
    heapify(smallest);
  }
}

struct Node *extractMin()
{
  struct Node *temp = heap[0];
  heap[0] = heap[size - 1];
  size--;
  heapify(0);
  return temp;
}

void printCodes(struct Node *root, int arr[], int top)
{
  if (root->left)
  {
    arr[top] = 0;
    printCodes(root->left, arr, top + 1);
  }
  if (root->right)
  {
    arr[top] = 1;
    printCodes(root->right, arr, top + 1);
  }
  if (!root->right && !root->left)
  {
  }
}