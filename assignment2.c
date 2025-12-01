#include <stdio.h>
#include <stdlib.h>

// ---------------- STACK USING ARRAY ----------------
#define SIZE 5
int arrayStack[SIZE];
int topArray = -1;

void pushArray() {
    int value;
    if (topArray == SIZE - 1)
        printf("Stack Overflow! Cannot push more elements.\n");
    else {
        printf("Enter value to push: ");
        scanf("%d", &value);
        arrayStack[++topArray] = value;
        printf("%d pushed onto array stack.\n", value);
    }
}

void popArray() {
    if (topArray == -1)
        printf("Stack Underflow! Stack is empty.\n");
    else
        printf("Popped from array stack: %d\n", arrayStack[topArray--]);
}

void displayArray() {
    if (topArray == -1)
        printf("Array stack is empty.\n");
    else {
        printf("Array Stack elements:\n");
        for (int i = topArray; i >= 0; i--)
            printf("%d\n", arrayStack[i]);
    }
}

void peekArray() {
    if (topArray == -1)
        printf("Array stack is empty.\n");
    else
        printf("Top of array stack: %d\n", arrayStack[topArray]);
}

// ---------------- STACK USING LINKED LIST ----------------
struct node {
    int data;
    struct node* next;
};

struct node* topList = NULL;

void pushList(int value) {
    struct node* newNode = (struct node*)malloc(sizeof(struct node));
    newNode->data = value;
    newNode->next = topList;
    topList = newNode;
    printf("%d pushed onto linked list stack.\n", value);
}

void popList() {
    if (topList == NULL)
        printf("Linked list stack underflow.\n");
    else {
        struct node* temp = topList;
        printf("Popped from linked list stack: %d\n", temp->data);
        topList = topList->next;
        free(temp);
    }
}

void displayList() {
    if (topList == NULL)
        printf("Linked list stack is empty.\n");
    else {
        struct node* temp = topList;
        printf("Linked List Stack elements:\n");
        while (temp) {
            printf("%d\n", temp->data);
            temp = temp->next;
        }
    }
}

void peekList() {
    if (topList == NULL)
        printf("Linked list stack is empty.\n");
    else
        printf("Top of linked list stack: %d\n", topList->data);
}

// ---------------- MAIN FUNCTION ----------------
int main() {
    int stackChoice, opChoice, value;

    while (1) {
        printf("\nChoose Stack Type:\n");
        printf("1. Array Stack\n2. Linked List Stack\n3. Exit\nEnter choice: ");
        scanf("%d", &stackChoice);

        switch (stackChoice) {
            case 1:
                while (1) {
                    printf("\n--- Array Stack Menu ---\n");
                    printf("1. Push\n2. Pop\n3. Display\n4. Peek\n5. Back\nEnter choice: ");
                    scanf("%d", &opChoice);

                    switch (opChoice) {
                        case 1: pushArray(); break;
                        case 2: popArray(); break;
                        case 3: displayArray(); break;
                        case 4: peekArray(); break;
                        case 5: goto back_to_main;
                        default: printf("Invalid option.\n");
                    }
                }

            case 2:
                while (1) {
                    printf("\n--- Linked List Stack Menu ---\n");
                    printf("1. Push\n2. Pop\n3. Display\n4. Peek\n5. Back\nEnter choice: ");
                    scanf("%d", &opChoice);

                    switch (opChoice) {
                        case 1:
                            printf("Enter value to push: ");
                            scanf("%d", &value);
                            pushList(value);
                            break;
                        case 2: popList(); break;
                        case 3: displayList(); break;
                        case 4: peekList(); break;
                        case 5: goto back_to_main;
                        default: printf("Invalid option.\n");
                    }
                }

            case 3:
                printf("Exiting program...\n");
                exit(0);

            default:
                printf("Invalid choice. Try again.\n");
        }

        back_to_main: ;
    }

    return 0;
}
