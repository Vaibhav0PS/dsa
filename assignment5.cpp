#include <iostream>
#include <cstdlib>
using namespace std;

#define SIZE 5

// ================== ARRAY IMPLEMENTATION ==================
int arr[SIZE];
int frontArr = -1, rearArr = -1;

void enqueueArray(int value) {
    if (rearArr == SIZE - 1) {
        cout << "Queue Overflow (Array)!" << endl;
    } else {
        if (frontArr == -1) frontArr = 0;
        arr[++rearArr] = value;
        cout << value << " inserted into Array Queue." << endl;
    }
}

void dequeueArray() {
    if (frontArr == -1 || frontArr > rearArr) {
        cout << "Queue Underflow (Array)! Queue is empty." << endl;
    } else {
        cout << arr[frontArr] << " deleted from Array Queue." << endl;
        frontArr++;
    }
}

void displayArray() {
    if (frontArr == -1 || frontArr > rearArr) {
        cout << "Array Queue is empty." << endl;
    } else {
        cout << "Array Queue elements: ";
        for (int i = frontArr; i <= rearArr; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
}

void peekArray() {
    if (frontArr == -1 || frontArr > rearArr) {
        cout << "Array Queue is empty, no front element." << endl;
    } else {
        cout << "Front element (Array Queue): " << arr[frontArr] << endl;
    }
}

// ================== LINKED LIST IMPLEMENTATION ==================
struct Node {
    int data;
    Node* next;
};

Node* frontLL = NULL;
Node* rearLL = NULL;

void enqueueLL(int value) {
    Node* newNode = new Node();
    newNode->data = value;
    newNode->next = NULL;

    if (rearLL == NULL) {
        frontLL = rearLL = newNode;
    } else {
        rearLL->next = newNode;
        rearLL = newNode;
    }
    cout << value << " inserted into Linked List Queue." << endl;
}

void dequeueLL() {
    if (frontLL == NULL) {
        cout << "Queue Underflow (Linked List)! Queue is empty." << endl;
        return;
    }
    Node* temp = frontLL;
    cout << frontLL->data << " deleted from Linked List Queue." << endl;
    frontLL = frontLL->next;
    if (frontLL == NULL) rearLL = NULL;
    delete temp;
}

void displayLL() {
    if (frontLL == NULL) {
        cout << "Linked List Queue is empty." << endl;
        return;
    }
    cout << "Linked List Queue elements: ";
    Node* temp = frontLL;
    while (temp != NULL) {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

void peekLL() {
    if (frontLL == NULL) {
        cout << "Linked List Queue is empty, no front element." << endl;
    } else {
        cout << "Front element (Linked List Queue): " << frontLL->data << endl;
    }
}

// ================== MAIN MENU ==================
int main() {
    int mainChoice, subChoice, value;

    while (true) {
        cout << "\n===== Main Menu =====" << endl;
        cout << "1. Queue using Array" << endl;
        cout << "2. Queue using Linked List" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> mainChoice;

        switch (mainChoice) {
            case 1: // Array Queue Menu
                while (true) {
                    cout << "\n--- Array Queue Menu ---" << endl;
                    cout << "1. Enqueue" << endl;
                    cout << "2. Dequeue" << endl;
                    cout << "3. Display" << endl;
                    cout << "4. Peek" << endl;
                    cout << "5. Back to Main Menu" << endl;
                    cout << "Enter choice: ";
                    cin >> subChoice;

                    switch (subChoice) {
                        case 1:
                            cout << "Enter value: ";
                            cin >> value;
                            enqueueArray(value);
                            break;
                        case 2:
                            dequeueArray();
                            break;
                        case 3:
                            displayArray();
                            break;
                        case 4:
                            peekArray();
                            break;
                        case 5:
                            goto END_ARRAY; // break inner loop
                        default:
                            cout << "Invalid choice!" << endl;
                    }
                }
                END_ARRAY:
                break;

            case 2: // Linked List Queue Menu
                while (true) {
                    cout << "\n--- Linked List Queue Menu ---" << endl;
                    cout << "1. Enqueue" << endl;
                    cout << "2. Dequeue" << endl;
                    cout << "3. Display" << endl;
                    cout << "4. Peek" << endl;
                    cout << "5. Back to Main Menu" << endl;
                    cout << "Enter choice: ";
                    cin >> subChoice;

                    switch (subChoice) {
                        case 1:
                            cout << "Enter value: ";
                            cin >> value;
                            enqueueLL(value);
                            break;
                        case 2:
                            dequeueLL();
                            break;
                        case 3:
                            displayLL();
                            break;
                        case 4:
                            peekLL();
                            break;
                        case 5:
                            goto END_LL; // break inner loop
                        default:
                            cout << "Invalid choice!" << endl;
                    }
                }
                END_LL:
                break;

            case 3:
                cout << "Exiting program..." << endl;
                exit(0);

            default:
                cout << "Invalid choice! Try again." << endl;
        }
    }
    return 0;
}
