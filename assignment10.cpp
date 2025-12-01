#include <iostream>
#include <stdlib.h>
using namespace std;

struct Node
{
  int data;
  Node *next;
  Node *prev;
};
Node *head = NULL;
void insert(int value)
{
  Node *newNode = (Node *)malloc(sizeof(Node));
  newNode->data = value;

  if (head == NULL)
  {
    newNode->next = newNode;
    newNode->prev = newNode;
    head = newNode;
    return;
  }

  Node *last = head->prev;
  newNode->next = head;
  head->prev = newNode;
  newNode->prev = last;
  last->next = newNode;
}

void deleteNode(int value)
{
  if (head == NULL)
  {
    cout << "List is empty\n";
    return;
  }

  Node *current = head;
  Node *prevNode = NULL;

  Node *head = NULL;

  do
  {
    if (current->data == value)
    {
      if (current->next == current && current->prev == current)
      {
        free(current);
        head = NULL;
        return;
      }

      if (current == head)
      {
        head = head->next;
      }

      current->prev->next = current->next;
      current->next->prev = current->prev;

      free(current);
      return;
    }
    current = current->next;
  } while (current != head);

  cout << "Node with value " << value << " not found\n";
}

void display()
{
  if (head == NULL)
  {
    cout << "List is empty\n";
    return;
  }

  Node *temp = head;
  cout << "Circular Doubly Linked List: ";
  do
  {
    cout << temp->data << " ";
    temp = temp->next;
  } while (temp != head);
  cout << endl;
}

int main()
{
  while (1)
  {
    int choice, val;
    cout << "\n-----Circuler Doubly linked list-----";
    cout << "\n1.Insert";
    cout << "\n2.Delete";
    cout << "\n3.Display";
    cout << "\n4.Exit";
    cout << "\nEnter the choice to enter: ";
    cin >> choice;

    switch (choice)
    {
    case 1:
      cout << "Insert the value";
      cin >> val;
      insert(val);
      break;

    case 2:
      cout << "Enter the value to delete";
      cin >> val;
      deleteNode(val);
      break;

    case 3:
      display();
      break;

    case 4:
      exit(0);

    default:
      cout << "invalid value plz try again ";
      break;
    }
  }
  return 0;
}