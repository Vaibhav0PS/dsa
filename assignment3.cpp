#include <bits/stdc++.h>
using namespace std;


struct Stack {
    char arr[100][100]; 
    int top;
};

void initStack(Stack &s) {
    s.top = -1;
}

void push(Stack &s, const char *val) {
    strcpy(s.arr[++s.top], val);
}

char* pop(Stack &s) {
    return s.arr[s.top--];
}

char* peek(Stack &s) {
    return s.arr[s.top];
}

bool isEmpty(Stack &s) {
    return s.top == -1;
}


int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

bool isOperator(char c) {
    return (c=='+' || c=='-' || c=='*' || c=='/' || c=='^');
}

void infixToPostfix(char infix[], char postfix[]) {
    Stack st;
    initStack(st);
    int j = 0;

    for (int i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];

        if (isalnum(c)) {
            postfix[j++] = c;
        }
        else if (c == '(') {
            char temp[2] = {c, '\0'};
            push(st, temp);
        }
        else if (c == ')') {
            while (!isEmpty(st) && peek(st)[0] != '(') {
                postfix[j++] = pop(st)[0];
            }
            pop(st); 
        }
        else if (isOperator(c)) {
            while (!isEmpty(st) && precedence(peek(st)[0]) >= precedence(c)) {
                postfix[j++] = pop(st)[0];
            }
            char temp[2] = {c, '\0'};
            push(st, temp);
        }
    }
    while (!isEmpty(st)) {
        postfix[j++] = pop(st)[0];
    }
    postfix[j] = '\0';
}


void postfixToInfix(char postfix[], char infix[]) {
    Stack st;
    initStack(st);
    char op1[100], op2[100], expr[100];

    for (int i = 0; postfix[i] != '\0'; i++) {
        char c = postfix[i];
        if (isalnum(c)) {
            char temp[2] = {c, '\0'};
            push(st, temp);
        }
        else if (isOperator(c)) {
            strcpy(op2, pop(st));
            strcpy(op1, pop(st));
            sprintf(expr, "(%s%c%s)", op1, c, op2);
            push(st, expr);
        }
    }
    strcpy(infix, pop(st));
}


int evaluatePostfix(char postfix[]) {
    int st[100], top = -1;

    for (int i = 0; postfix[i] != '\0'; i++) {
        char c = postfix[i];
        if (isdigit(c)) {
            st[++top] = c - '0';
        }
        else if (isOperator(c)) {
            int val2 = st[top--];
            int val1 = st[top--];
            switch (c) {
                case '+': st[++top] = val1 + val2; break;
                case '-': st[++top] = val1 - val2; break;
                case '*': st[++top] = val1 * val2; break;
                case '/': st[++top] = val1 / val2; break;
                case '^': st[++top] = pow(val1, val2); break;
            }
        }
    }
    return st[top];
}

// Main Menu
int main() {
    int choice;
    char expr[100], result[100];

    do {
        cout << "\n===== MENU =====\n";
        cout << "1. Infix to Postfix\n";
        cout << "2. Postfix to Infix\n";
        cout << "3. Evaluate Postfix\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Infix Expression: ";
                cin >> expr;
                infixToPostfix(expr, result);
                cout << "Postfix: " << result << endl;
                break;

            case 2:
                cout << "Enter Postfix Expression: ";
                cin >> expr;
                postfixToInfix(expr, result);
                cout << "Infix: " << result << endl;
                break;

            case 3:
                cout << "Enter Postfix Expression (single-digit numbers): ";
                cin >> expr;
                cout << "Result: " << evaluatePostfix(expr) << endl;
                break;

            case 4:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}


