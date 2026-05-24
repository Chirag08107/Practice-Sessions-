#include <stdio.h>
#include <stdlib.h>
struct Node
{
  int data;
  struct Node *lchild;
  struct Node *rchild;
};

struct Node *createNode(int data)
{
  struct Node *new = (struct Node *)malloc(sizeof(struct Node));
  new->data = data;
  new->lchild = new->rchild = NULL;
  return new;
}

struct Node *insertNode(struct Node *root, int key)
{
  if (root == NULL)
  {
    return createNode(key);
  }

  if (key < root->data)
  {
    root->lchild = insertNode(root->lchild, key);
  }
  else if (key > root->data)
  {
    root->rchild = insertNode(root->rchild, key);
  }
  return root;
}

void inorder(struct Node *root)
{
  if (root != NULL)
  {
    inorder(root->lchild);
    printf("%d", root->data);
    inorder(root->rchild);
  }
}

struct Node *searchNode(struct Node *root, int key)
{
  if (root == NULL || root->data == key)
  {
    return root;
  }

  if (key < root->data)
  {
    return searchNode(root->lchild, key);
  }
  else if (key > root->data)
  {
    return searchNode(root->rchild, key);
  }
}

struct Node *findMin(struct Node *root)
{
  while (root && root->lchild != NULL)
  {
    root = root->lchild;
  }
  return root;
}

struct Node *findMax(struct Node *root)
{
  while (root && root->rchild != NULL)
  {
    root = root->rchild;
  }
  return root;
}

struct Node *deleteNode(struct Node *root, int key)
{
  if (root == NULL)
  {
    return root;
  }
  if (key < root->data)
  {
    root->lchild = deleteNode(root->lchild, key);
  }
  else if (key > root->data)
  {
    root->rchild = deleteNode(root->rchild, key);
  }
  else
  {
    if (root->lchild == NULL)
    {
      struct Node *temp = root->rchild;
      free(root);
      return temp;
    }
    else if (root->rchild == NULL)
    {
      struct Node *temp = root->lchild;
      free(root);
      return temp;
    }
    struct Node *temp = findMin(root->rchild);
    root->data = temp->data;
    root->rchild = deleteNode(root->rchild, key);
  }
  return root;
}

int count(struct Node *root)
{
  int x, y;
  if (root != NULL)
  {
    x = count(root->lchild);
    y = count(root->rchild);
    return x + y + 1;
  }
}

void kthMin(struct Node *root, int *k, int *ans)
{
  if (root == NULL)
    return;
  kthMin(root->lchild, k, ans);
  (*k)--;
  if (*k == 0)
  {
    *ans = root->data;
    return;
  }
  kthMin(root->rchild, k, ans);
}

void levelOrder(struct Node *root)
{
  if (root == NULL)
    return;
  struct Node *q[100];
  int front = 0, rear = 0;
  q[rear++] = root;
  while (front < rear)
  {
    struct Node *current = q[front++];
    printf("%d", current->data);
    if (current->lchild != NULL)
    {
      q[rear++] = current->lchild;
    }
    if (current->rchild != NULL)
    {
      q[rear++] = current->rchild;
    }
  }
}

int main()
{
  struct Node *root = NULL;
  int choice, key, k, ans;

  while (1)
  {
    printf("\n\n--- Binary Search Tree Operations ---\n");
    printf("1. Insert Node\n");
    printf("2. Delete Node\n");
    printf("3. Search Node\n");
    printf("4. Display Inorder\n");
    printf("5. Find Minimum Element\n");
    printf("6. Find Maximum Element\n");
    printf("7. Find Kth Minimum Element\n");
    printf("8. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
      printf("Enter value to insert: ");
      scanf("%d", &key);
      root = insertNode(root, key);
      printf("%d inserted successfully.\n", key);
      break;

    case 2:
      printf("Enter value to delete: ");
      scanf("%d", &key);
      root = deleteNode(root, key);
      printf("%d deleted (if it existed).\n", key);
      break;

    case 3:
      printf("Enter value to search: ");
      scanf("%d", &key);
      if (searchNode(root, key))
        printf("%d found in the BST.\n", key);
      else
        printf("%d not found.\n", key);
      break;

    case 4:
      printf("Inorder Traversal: ");
      inorder(root);
      printf("\n");
      break;

    case 5:
      if (root == NULL)
        printf("Tree is empty.\n");
      else
        printf("Minimum element: %d\n", findMin(root)->data);
      break;

    case 6:
      if (root == NULL)
        printf("Tree is empty.\n");
      else
        printf("Maximum element: %d\n", findMax(root)->data);
      break;

    case 7:
      if (root == NULL)
      {
        printf("Tree is empty.\n");
        break;
      }
      printf("Enter k for kth minimum: ");
      scanf("%d", &k);
      ans = -1;
      kthMin(root, &k, &ans);
      if (ans != -1)
        printf("Kth minimum element = %d\n", ans);
      else
        printf("Tree has fewer nodes than k.\n");
      break;

    case 8:
      printf("Exiting program...\n");
      exit(0);

    default:
      printf("Invalid choice! Please try again.\n");
    }
  }
}