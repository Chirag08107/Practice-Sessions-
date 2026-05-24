#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node
{
  char name[50];
  int regNo;
  int age;
  char phone[15];
  struct Node *next;
};

struct Node *head = NULL;

int countAge(int age)
{
  struct Node *temp = head;
  int count = 0;
  while (temp != NULL)
  {
    if (temp->age == age)
    {
      count++;
    }
    temp = temp->next;
  }
  return count;
}

void insert(char name[], int regNo, int age, char phone[])
{
  if (countAge(age) >= 5)
  {
    printf("Cannot insert! Already 5 students of age %d are registered.\n", age);
    return;
  }

  struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
  strcpy(newNode->name, name);
  newNode->regNo = regNo;
  newNode->age = age;
  strcpy(newNode->phone, phone);
  newNode->next = NULL;

  if (head == NULL)
  {
    head = newNode;
  }
  else
  {
    struct Node *temp = head;
    while (temp->next != NULL)
    {
      temp = temp->next;
    }
    temp->next = newNode;
  }

  printf("Student inserted successfully!\n");
}

void deleteByRegNo(int regNo)
{
  struct Node *temp = head;
  struct Node *prev = NULL;

  while (temp != NULL && temp->regNo != regNo)
  {
    prev = temp;
    temp = temp->next;
  }

  if (temp == NULL)
  {
    printf("Student with Register No. %d not found!\n", regNo);
    return;
  }

  if (prev == NULL)
  {
    head = temp->next;
  }
  else
  {
    prev->next = temp->next;
  }

  free(temp);
  printf("Student with Register No. %d deleted successfully\n", regNo);
}

void display()
{
  if (head == NULL)
  {
    printf("No students enrolled\n");
    return;
  }

  struct Node *temp = head;
  printf("\nStudent List:\n");
  while (temp != NULL)
  {
    printf("Name: %s | RegNo: %d | Age: %d | Phone: %s\n",
           temp->name, temp->regNo, temp->age, temp->phone);
    temp = temp->next;
  }
}

int main()
{
  int choice, regNo, age;
  char name[50], phone[15];

  while (1)
  {
    printf("\n---- Gaming Event Enrollment System ----\n");
    printf("1. Insert Student\n");
    printf("2. Delete Student (by Register No.)\n");
    printf("3. Display Students\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
    scanf(" %d", &choice);

    switch (choice)
    {
    case 1:
      printf("Enter Name: ");
      getchar();
      fgets(name, sizeof(name), stdin);
      name[strcspn(name, "\n")] = '\0';

      printf("Enter Register No.: ");
      scanf(" %d", &regNo);

      printf("Enter Age: ");
      scanf(" %d", &age);

      printf("Enter Phone Number: ");
      getchar();
      fgets(phone, sizeof(phone), stdin);
      phone[strcspn(phone, "\n")] = '\0';

      insert(name, regNo, age, phone);
      break;

    case 2:
      printf("Enter Register No. to delete: ");
      scanf(" %d", &regNo);
      deleteByRegNo(regNo);
      break;

    case 3:
      display();
      break;

    case 4:
      exit(0);

    default:
      printf("Invalid choice\n");
    }
  }
}
