#include <stdio.h>
#include <stdlib.h>

#define SIZE 5

int deque[SIZE];
int front = -1, rear = -1;

int isFullDeque() {
    return (front == 0 && rear == SIZE - 1) || (front == rear + 1);
}

int isEmptyDeque() {
    return front == -1;
}

void insertFront(int val) {
    if(isFullDeque()) {
        printf("Deque is full\n");
        return;
    }
    if(front == -1) front = rear = 0;
    else if(front == 0) front = SIZE - 1;
    else front--;
    deque[front] = val;
}

void insertRear(int val) {
    if(isFullDeque()) {
        printf("Deque is full\n");
        return;
    }
    if(front == -1) front = rear = 0;
    else if(rear == SIZE - 1) rear = 0;
    else rear++;
    deque[rear] = val;
}

void deleteFront() {
    if(isEmptyDeque()) {
        printf("Deque is empty\n");
        return;
    }
    printf("Deleted element: %d\n", deque[front]);
    if(front == rear) front = rear = -1;
    else if(front == SIZE - 1) front = 0;
    else front++;
}

void deleteRear() {
    if(isEmptyDeque()) {
        printf("Deque is empty\n");
        return;
    }
    printf("Deleted element: %d\n", deque[rear]);
    if(front == rear) front = rear = -1;
    else if(rear == 0) rear = SIZE - 1;
    else rear--;
}

void displayDeque() {
    if(isEmptyDeque()) {
        printf("Deque is empty\n");
        return;
    }
    printf("Deque elements: ");
    int i = front;
    while(1) {
        printf("%d ", deque[i]);
        if(i == rear) break;
        i = (i + 1) % SIZE;
    }
    printf("\n");
}

int pq[SIZE];
int pqSize = 0;

void insertPQ(int val) {
    if(pqSize == SIZE) {
        printf("Priority Queue is full\n");
        return;
    }
    pq[pqSize++] = val;
}

void deletePQ() {
    if(pqSize == 0) {
        printf("Priority Queue is empty\n");
        return;
    }

    int maxIndex = 0;
    for(int i=1;i<pqSize;i++)
        if(pq[i] > pq[maxIndex]) maxIndex = i;
    printf("Deleted element: %d\n", pq[maxIndex]);

    for(int i=maxIndex;i<pqSize-1;i++)
        pq[i] = pq[i+1];
    pqSize--;
}

void displayPQ() {
    if(pqSize == 0) {
        printf("Priority Queue is empty\n");
        return;
    }
    printf("Priority Queue elements: ");
    for(int i=0;i<pqSize;i++) printf("%d ", pq[i]);
    printf("\n");
}


int main() {
    int mainChoice, choice, val;

    do {
        printf("\nChoose Data Structure:\n");
        printf("1. Deque\n2. Priority Queue\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &mainChoice);

        switch(mainChoice) {
            case 1:
                do {
                    printf("\nDeque Menu:\n");
                    printf("1. Insert Front\n2. Insert Rear\n3. Delete Front\n4. Delete Rear\n5. Display\n6. Back\n");
                    printf("Enter your choice: ");
                    scanf("%d", &choice);

                    switch(choice) {
                        case 1: printf("Enter value: "); scanf("%d", &val); insertFront(val); break;
                        case 2: printf("Enter value: "); scanf("%d", &val); insertRear(val); break;
                        case 3: deleteFront(); break;
                        case 4: deleteRear(); break;
                        case 5: displayDeque(); break;
                        case 6: break;
                        default: printf("Invalid choice\n");
                    }
                } while(choice != 6);
                break;

            case 2:
                do {
                    printf("\nPriority Queue Menu:\n");
                    printf("1. Insertion\n2. Deletion\n3. Display\n4. Back\n");
                    printf("Enter your choice: ");
                    scanf("%d", &choice);

                    switch(choice) {
                        case 1: printf("Enter value: "); scanf("%d", &val); insertPQ(val); break;
                        case 2: deletePQ(); break;
                        case 3: displayPQ(); break;
                        case 4: break;
                        default: printf("Invalid choice\n");
                    }
                } while(choice != 4);
                break;

            case 3:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice\n");
        }

    } while(mainChoice != 3);

    return 0;
}
