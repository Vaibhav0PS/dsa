#include <iostream>
#include <queue>
#include <stack>
using namespace std;

// -------------------- Circular Queue using Linked List --------------------
struct Node {
    int data;
    Node* next;
};

Node* frontC = NULL;
Node* rearC = NULL;

void enqueueC(int value) {
    Node* temp = new Node();
    temp->data = value;
    if (frontC == NULL) {
        frontC = rearC = temp;
        rearC->next = frontC;  // circular connection
    } else {
        rearC->next = temp;
        rearC = temp;
        rearC->next = frontC;
    }
    cout << value << " inserted into circular queue\n";
}

void dequeueC() {
    if (frontC == NULL) {
        cout << "Queue is empty\n";
        return;
    }
    if (frontC == rearC) { // only one element
        cout << "Deleted: " << frontC->data << endl;
        delete frontC;
        frontC = rearC = NULL;
    } else {
        Node* temp = frontC;
        cout << "Deleted: " << frontC->data << endl;
        frontC = frontC->next;
        rearC->next = frontC;
        delete temp;
    }
}

void displayC() {
    if (frontC == NULL) {
        cout << "Queue is empty\n";
        return;
    }
    Node* temp = frontC;
    cout << "Circular Queue elements: ";
    do {
        cout << temp->data << " ";
        temp = temp->next;
    } while (temp != frontC);
    cout << endl;
}

int peekC() {
    if (frontC == NULL) {
        cout << "Queue is empty\n";
        return -1;
    }
    return frontC->data;
}

// -------------------- Reverse Stack using Queue --------------------
void reverseStack(stack<int> &s) {
    queue<int> q;

    // Move all elements from stack to queue
    while (!s.empty()) {
        q.push(s.top());
        s.pop();
    }

    // Move back from queue to stack (reverses order)
    while (!q.empty()) {
        s.push(q.front());
        q.pop();
    }
}

void reverseStackMenu() {
    stack<int> s;
    int n, val;

    cout << "Enter number of elements in stack: ";
    cin >> n;

    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++) {
        cin >> val;
        s.push(val);
    }

    cout << "\nOriginal Stack (top to bottom): ";
    stack<int> temp = s;
    while (!temp.empty()) {
        cout << temp.top() << " ";
        temp.pop();
    }
    cout << endl;

    reverseStack(s);

    cout << "Reversed Stack (top to bottom): ";
    temp = s;
    while (!temp.empty()) {
        cout << temp.top() << " ";
        temp.pop();
    }
    cout << endl;
}

// -------------------- Main Menu --------------------
int main() {
    int mainChoice, choice, value;
    while (true) {
        cout << "\n=== Main Menu ===\n";
        cout << "1. Circular Queue (Linked List)\n";
        cout << "2. Reverse a Stack using Queue\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> mainChoice;

        switch (mainChoice) {
            case 1:
                while (true) {
                    cout << "\n--- Circular Queue Menu ---\n";
                    cout << "1. Enqueue\n2. Dequeue\n3. Display\n4. Peek\n5. Back to Main Menu\n";
                    cout << "Enter choice: ";
                    cin >> choice;
                    switch (choice) {
                        case 1:
                            cout << "Enter value: ";
                            cin >> value;
                            enqueueC(value);
                            break;
                        case 2:
                            dequeueC();
                            break;
                        case 3:
                            displayC();
                            break;
                        case 4:
                            cout << "Front element: " << peekC() << endl;
                            break;
                        case 5:
                            goto endQueueMenu;
                        default:
                            cout << "Invalid choice\n";
                    }
                }
                endQueueMenu:
                break;

            case 2:
                reverseStackMenu();
                break;

            case 3:
                return 0;

            default:
                cout << "Invalid choice\n";
        }
    }
}
