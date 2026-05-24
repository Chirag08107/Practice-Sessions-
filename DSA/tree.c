#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

struct Node
{
  char data;
  struct Node *left, *right;
};

struct Node *createNode(char data)
{
  struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
  newNode->data = data;
  newNode->left = newNode->right = NULL;
  return newNode;
}

struct Stack
{
  struct Node *arr[100];
  int top;
};

void initStack(struct Stack *s)
{
  s->top = -1;
}

void push(struct Stack *s, struct Node *node)
{
  s->arr[++s->top] = node;
}

struct Node *pop(struct Stack *s)
{
  return s->arr[s->top--];
}

struct Node *constructTree(char postfix[])
{
  struct Stack s;
  initStack(&s);

  for (int i = 0; i < strlen(postfix); i++)
  {
    char ch = postfix[i];

    if (isalnum(ch))
    {
      push(&s, createNode(ch));
    }
    else
    {
      struct Node *right = pop(&s);
      struct Node *left = pop(&s);

      struct Node *opNode = createNode(ch);
      opNode->left = left;
      opNode->right = right;

      push(&s, opNode);
    }
  }
  return pop(&s);
}

void inorder(struct Node *root)
{
  if (root != NULL)
  {
    if (root->left || root->right)
      printf("(");
    inorder(root->left);
    printf("%c", root->data);
    inorder(root->right);
    if (root->left || root->right)
      printf(")");
  }
}

void preorder(struct Node *root)
{
  if (root != NULL)
  {
    printf("%c", root->data);
    preorder(root->left);
    preorder(root->right);
  }
}

void postorder(struct Node *root)
{
  if (root != NULL)
  {
    postorder(root->left);
    postorder(root->right);
    printf("%c", root->data);
  }
}

int main()
{
  char postfix[100];
  printf("Enter postfix expression: ");
  scanf("%s", postfix);

  struct Node *root = constructTree(postfix);

  printf("\nInfix Expression   : ");
  inorder(root);
  printf("\nPrefix Expression  : ");
  preorder(root);
  printf("\nPostfix Expression : ");
  postorder(root);
  printf("\n");
}