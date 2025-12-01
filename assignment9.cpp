#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
};

Node* head = nullptr;
Node* tail = nullptr;

void insertFront(int val) {
    Node* newNode = new Node{val, nullptr, head};
    if (head != nullptr) {
        head->prev = newNode;
    } else {
        tail = newNode;
    }
    head = newNode;
}

void insertEnd(int val) {
    Node* newNode = new Node{val, tail, nullptr};
    if (tail != nullptr) {
        tail->next = newNode;
    } else {
        head = newNode; 
    }
    tail = newNode;
}

void insertAtPosition(int val, int pos) {
    if (pos <= 0) {
        cout << "Invalid position!" << endl;
        return;
    }
    if (pos == 1) {
        insertFront(val);
        return;
    }
    Node* temp = head;
    for (int i = 1; temp != nullptr && i < pos - 1; i++) {
        temp = temp->next;
    }
    if (temp == nullptr) {
        cout << "Position out of range!" << endl;
        return;
    }
    if (temp->next == nullptr) {
        insertEnd(val);
        return;
    }
    Node* newNode = new Node{val, temp, temp->next};
    temp->next->prev = newNode;
    temp->next = newNode;
}

void deleteFront() {
    if (head == nullptr) {
        cout << "List is empty!" << endl;
        return;
    }
    Node* temp = head;
    head = head->next;
    if (head != nullptr) {
        head->prev = nullptr;
    } else {
        tail = nullptr; 
    }
    delete temp;
}

void deleteEnd() {
    if (tail == nullptr) {
        cout << "List is empty!" << endl;
        return;
    }
    Node* temp = tail;
    tail = tail->prev;
    if (tail != nullptr) {
        tail->next = nullptr;
    } else {
        head = nullptr;
    }
    delete temp;
}

void deleteAtPosition(int pos) {
    if (head == nullptr) {
        cout << "List is empty!" << endl;
        return;
    }
    if (pos <= 0) {
        cout << "Invalid position!" << endl;
        return;
    }
    if (pos == 1) {
        deleteFront();
        return;
    }
    Node* temp = head;
    for (int i = 1; temp != nullptr && i < pos; i++) {
        temp = temp->next;
    }
    if (temp == nullptr) {
        cout << "Position out of range!" << endl;
        return;
    }
    if (temp->next == nullptr) {
        deleteEnd();
        return;
    }
    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;
    delete temp;
}

void findEvenNodes() {
    if (head == nullptr) {
        cout << "List is empty!" << endl;
        return;
    }
    Node* temp = head;
    cout << "Even nodes: ";
    bool found = false;
    while (temp != nullptr) {
        if (temp->data % 2 == 0) {
            cout << temp->data << " ";
            found = true;
        }
        temp = temp->next;
    }
    if (!found) cout << "None";
    cout << endl;
}

void swapFirstAndLast() {
    if (head == nullptr || head == tail) {
        cout << "Swap not possible (list too small)." << endl;
        return;
    }
    int temp = head->data;
    head->data = tail->data;
    tail->data = temp;
}

void display() {
    if (head == nullptr) {
        cout << "List is empty!" << endl;
        return;
    }
    Node* temp = head;
    while (temp != nullptr) {
        cout << temp->data << " <-> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

int main() {
    int choice, val, pos;

    while (true) {
        cout << "\n--- Doubly Linked List Menu ---\n";
        cout << "1. Insert at Front\n";
        cout << "2. Insert at End\n";
        cout << "3. Insert at Position\n";
        cout << "4. Delete from Front\n";
        cout << "5. Delete from End\n";
        cout << "6. Delete from Position\n";
        cout << "7. Find Even Nodes\n";
        cout << "8. Swap First and Last Node\n";
        cout << "9. Display List\n";
        cout << "10. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter val: ";
            cin >> val;
            insertFront(val);
            break;
        case 2:
            cout << "Enter val: ";
            cin >> val;
            insertEnd(val);
            break;
        case 3:
            cout << "Enter val and position: ";
            cin >> val >> pos;
            insertAtPosition(val, pos);
            break;
        case 4:
            deleteFront();
            break;
        case 5:
            deleteEnd();
            break;
        case 6:
            cout << "Enter position: ";
            cin >> pos;
            deleteAtPosition(pos);
            break;
        case 7:
            findEvenNodes();
            break;
        case 8:
            swapFirstAndLast();
            break;
        case 9:
            display();
            break;
        case 10:
            return 0;
        default:
            cout << "Invalid choice!" << endl;
        }
    }
}
