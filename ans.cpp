//Student ID : 1024240094
// ASSIGNMENT 3 SOLUTION
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

class Stack {
    int arr[100];
    int top;

public:
    Stack() {
        top = -1;
    }

    void push(int x) {
        if (top >= 99) {
            cout << "Stack Overflow" << endl;
            return;
        }
        arr[++top] = x;
        cout << "Pushed " << x << endl;
    }

    int pop() {
        if (isEmpty()) {
            cout << "Stack Underflow" << endl;
            return -1;
        }
        int x = arr[top--];
        cout << "Popped " << x << endl;
        return x;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == 99;
    }

    void display() {
        if (isEmpty()) {
            cout << "Stack is empty" << endl;
            return;
        }
        cout << "Stack: ";
        for (int i = 0; i <= top; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }

    int peek() {
        if (isEmpty()) {
            cout << "Stack is empty" << endl;
            return -1;
        }
        return arr[top];
    }
};

class CharStack {
    char arr[100];
    int top;

public:
    CharStack() {
        top = -1;
    }

    void push(char x) {
        if (top >= 99) {
            cout << "Stack Overflow" << endl;
            return;
        }
        arr[++top] = x;
    }

    char pop() {
        if (isEmpty()) {
            return '\0';
        }
        return arr[top--];
    }

    bool isEmpty() {
        return top == -1;
    }

    char peek() {
        if (isEmpty()) {
            return '\0';
        }
        return arr[top];
    }
};

void stackMenu() {
    Stack s;
    int choice, item;

    while (true) {
        cout << "\n1. Push" << endl;
        cout << "2. Pop" << endl;
        cout << "3. Check if empty" << endl;
        cout << "4. Check if full" << endl;
        cout << "5. Display" << endl;
        cout << "6. Peek" << endl;
        cout << "7. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter item: ";
                cin >> item;
                s.push(item);
                break;
            case 2:
                s.pop();
                break;
            case 3:
                if (s.isEmpty())
                    cout << "Stack is empty" << endl;
                else
                    cout << "Stack is not empty" << endl;
                break;
            case 4:
                if (s.isFull())
                    cout << "Stack is full" << endl;
                else
                    cout << "Stack is not full" << endl;
                break;
            case 5:
                s.display();
                break;
            case 6:
                if (!s.isEmpty())
                    cout << "Top element: " << s.peek() << endl;
                break;
            case 7:
                return;
            default:
                cout << "Invalid choice" << endl;
        }
    }
}

void reverseString() {
    string str;
    cout << "Enter string: ";
    cin >> str;

    CharStack s;
    for (int i = 0; i < str.length(); i++) {
        s.push(str[i]);
    }

    string reversed = "";
    while (!s.isEmpty()) {
        reversed += s.pop();
    }

    cout << "Reversed string: " << reversed << endl;
}

void checkBalancedParentheses() {
    string expr;
    cout << "Enter expression: ";
    cin >> expr;

    CharStack s;
    bool balanced = true;

    for (int i = 0; i < expr.length(); i++) {
        char ch = expr[i];

        if (ch == '(' || ch == '{' || ch == '[') {
            s.push(ch);
        }
        else if (ch == ')' || ch == '}' || ch == ']') {
            if (s.isEmpty()) {
                balanced = false;
                break;
            }

            char top = s.pop();
            if ((ch == ')' && top != '(') ||
                (ch == '}' && top != '{') ||
                (ch == ']' && top != '[')) {
                balanced = false;
                break;
            }
        }
    }

    if (!s.isEmpty()) {
        balanced = false;
    }

    if (balanced)
        cout << "Balanced" << endl;
    else
        cout << "Not balanced" << endl;
}

int getPrecedence(char op) {
    if (op == '+' || op == '-')
        return 1;
    if (op == '*' || op == '/')
        return 2;
    if (op == '^')
        return 3;
    return 0;
}

void infixToPostfix() {
    string infix;
    cout << "Enter infix expression: ";
    cin >> infix;

    CharStack s;
    string postfix = "";

    for (int i = 0; i < infix.length(); i++) {
        char ch = infix[i];

        if (isalnum(ch)) {
            postfix += ch;
        }
        else if (ch == '(') {
            s.push(ch);
        }
        else if (ch == ')') {
            while (!s.isEmpty() && s.peek() != '(') {
                postfix += s.pop();
            }
            s.pop();
        }
        else {
            while (!s.isEmpty() && s.peek() != '(' && 
                   getPrecedence(s.peek()) >= getPrecedence(ch)) {
                postfix += s.pop();
            }
            s.push(ch);
        }
    }

    while (!s.isEmpty()) {
        postfix += s.pop();
    }

    cout << "Postfix expression: " << postfix << endl;
}

void evaluatePostfix() {
    string postfix;
    cout << "Enter postfix expression: ";
    cin >> postfix;

    Stack s;

    for (int i = 0; i < postfix.length(); i++) {
        char ch = postfix[i];

        if (isdigit(ch)) {
            s.push(ch - '0');
        }
        else {
            if (s.isEmpty()) {
                cout << "Invalid expression" << endl;
                return;
            }
            int b = s.pop();
            if (s.isEmpty()) {
                cout << "Invalid expression" << endl;
                return;
            }
            int a = s.pop();

            int result;
            switch (ch) {
                case '+':
                    result = a + b;
                    break;
                case '-':
                    result = a - b;
                    break;
                case '*':
                    result = a * b;
                    break;
                case '/':
                    if (b == 0) {
                        cout << "Division by zero" << endl;
                        return;
                    }
                    result = a / b;
                    break;
                default:
                    cout << "Invalid operator" << endl;
                    return;
            }
            s.push(result);
        }
    }

    if (!s.isEmpty()) {
        cout << "Result: " << s.peek() << endl;
    } else {
        cout << "Invalid expression" << endl;
    }
}

int main() {
    int choice;

    while (true) {
        cout << "\nChoose an option:" << endl;
        cout << "1. Stack Menu" << endl;
        cout << "2. Reverse String" << endl;
        cout << "3. Check Balanced Parentheses" << endl;
        cout << "4. Infix to Postfix" << endl;
        cout << "5. Evaluate Postfix" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                stackMenu();
                break;
            case 2:
                reverseString();
                break;
            case 3:
                checkBalancedParentheses();
                break;
            case 4:
                infixToPostfix();
                break;
            case 5:
                evaluatePostfix();
                break;
            case 6:
                cout << "Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid choice" << endl;
        }
    }

    return 0;
}
