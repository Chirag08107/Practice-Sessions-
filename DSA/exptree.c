#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

struct Node
{
  char data;
  struct Node *lchild;
  struct Node *rchild;
};

struct Stack
{
  struct Node *arr[100];
  int top;
};

struct Node *createNode(char data)
{
  struct Node *new = (struct Node *)malloc(sizeof(struct Node));
  new->data = data;
  new->lchild = new->rchild = NULL;
  return new;
}

void initStack(struct Stack *s)
{
  s->top = -1;
}

void push(struct Stack *s, struct Node *node)
{
  s->arr[++(s->top)] = node;
}

struct Node *pop(struct Stack *s)
{
  return s->arr[(s->top)--];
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
      opNode->lchild = left;
      opNode->rchild = right;
      push(&s, opNode);
    }
  }
  return pop(&s);
}

void inorder(struct Node *node)
{
  if (node != NULL)
  {
    if (node->lchild || node->rchild)
    {
      printf("(");
    }
    inorder(node->lchild);
    printf("%c", node->data);
    inorder(node->rchild);
    if (node->lchild || node->rchild)
    {
      printf(")");
    }
  }
}
int main()
{
  char postfix[100];
  printf("Enter postfix expression: ");
  scanf("%s", postfix);
  struct Node *root = constructTree(postfix);
  printf("\nExpression Tree traversal : ");
  inorder(root);
}