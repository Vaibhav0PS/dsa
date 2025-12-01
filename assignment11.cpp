#include <iostream>
#include <stack>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
};

// Create new node
Node* newNode(int value) {
    Node* node = new Node;
    node->data = value;
    node->left = node->right = NULL;
    return node;
}

// ---------------- Recursive Traversals ----------------
void inorderRecursive(Node* root) {
    if (root == NULL) return;
    inorderRecursive(root->left);
    cout << root->data << " ";
    inorderRecursive(root->right);
}

void preorderRecursive(Node* root) {
    if (root == NULL) return;
    cout << root->data << " ";
    preorderRecursive(root->left);
    preorderRecursive(root->right);
}

void postorderRecursive(Node* root) {
    if (root == NULL) return;
    postorderRecursive(root->left);
    postorderRecursive(root->right);
    cout << root->data << " ";
}

// ---------------- Tree Functions ----------------
int countNodes(Node* root) {
    if (root == NULL) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

void mirror(Node* root) {
    if (root == NULL) return;
    swap(root->left, root->right);
    mirror(root->left);
    mirror(root->right);
}

// ---------------- Non-Recursive Traversals ----------------
void inorderNonRecursive(Node* root) {
    stack<Node*> st;
    Node* curr = root;
    while (curr != NULL || !st.empty()) {
        while (curr != NULL) {
            st.push(curr);
            curr = curr->left;
        }
        curr = st.top(); st.pop();
        cout << curr->data << " ";
        curr = curr->right;
    }
}

void preorderNonRecursive(Node* root) {
    if (root == NULL) return;
    stack<Node*> st;
    st.push(root);
    while (!st.empty()) {
        Node* node = st.top(); st.pop();
        cout << node->data << " ";
        if (node->right) st.push(node->right);
        if (node->left) st.push(node->left);
    }
}

void postorderNonRecursive(Node* root) {
    if (root == NULL) return;
    stack<Node*> s1, s2;
    s1.push(root);
    while (!s1.empty()) {
        Node* node = s1.top(); s1.pop();
        s2.push(node);
        if (node->left) s1.push(node->left);
        if (node->right) s1.push(node->right);
    }
    while (!s2.empty()) {
        cout << s2.top()->data << " ";
        s2.pop();
    }
}

// ---------------- MAIN ----------------
int main() {
    /*
           1
          / \
         2   3
        / \   \
       4   5   6
    */
    Node* root = newNode(1);
    root->left = newNode(2);
    root->right = newNode(3);
    root->left->left = newNode(4);
    root->left->right = newNode(5);
    root->right->right = newNode(6);

    cout << "Recursive Inorder: ";
    inorderRecursive(root); cout << endl;

    cout << "Recursive Preorder: ";
    preorderRecursive(root); cout << endl;

    cout << "Recursive Postorder: ";
    postorderRecursive(root); cout << endl;

    cout << "Node Count: " << countNodes(root) << endl;

    cout << "Non-Recursive Inorder: ";
    inorderNonRecursive(root); cout << endl;

    cout << "Non-Recursive Preorder: ";
    preorderNonRecursive(root); cout << endl;

    cout << "Non-Recursive Postorder: ";
    postorderNonRecursive(root); cout << endl;

    cout << "Mirror Image Inorder: ";
    mirror(root);
    inorderRecursive(root); cout << endl;

    return 0;
}
