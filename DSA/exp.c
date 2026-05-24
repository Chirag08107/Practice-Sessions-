#include <stdio.h>
#include <string.h>
int top = -1;
int push(char stack[], int n, char key)
{
  if (top == n - 1)
  {
    return 0;
  }
  top++;
  stack[top] = key;
  return 1;
}

char pop(char stack[], int n)
{
  if (top == -1)
  {
    return '\0';
  }
  char x = stack[top--];
  return x;
}

int isEmpty()
{
  if (top == -1)
  {
    return 1;
  }
  return 0;
}

char stackTop(char stack[])
{
  if (top == -1)
  {
    return '\0';
  }
  else
  {
    return stack[top];
  }
}
int pre(char x)
{
  if (x == '+' || x == '-')
  {
    return 1;
  }
  else if (x == '*' || x == '/')
  {
    return 2;
  }
  return 0;
}
int isOperand(char x)
{
  if (x == '+' || x == '-' || x == '*' || x == '/')
  {
    return 0;
  }
  return 1;
}
char *convert(char infix[])
{
  static char postfix[100];
  char stack[100];
  int n = 100;
  int top = -1;
  int i = 0, j = 0;
  while (infix[i] != '\0')
  {
    if (isOperand(infix[i]))
    {
      postfix[j++] = infix[i++];
    }
    else
    {
      if (pre(infix[i]) > pre(stackTop(stack)))
      {
        push(stack, n, infix[i++]);
      }
      else
      {
        postfix[j++] = pop(stack, n);
      }
    }
  }
  while (!isEmpty())
  {
    postfix[j++] = pop(stack, n);
  }
  postfix[j] = '\0';
  return postfix;
}
int main()
{
  char infix[100];
  scanf("%s", infix);
  printf("Postfix Expression: %s", convert(infix));
}