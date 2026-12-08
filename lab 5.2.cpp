#include <iostream>
#include <stack>
#include <string>
#include <cctype>
using namespace std;

int precedence(char op) {
    switch (op) {
        case '^': return 3;
        case '*':
        case '/': return 2;
        case '+':
        case '-': return 1;
        default: return 0;
    }
}

bool isOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' ||
           ch == '/' || ch == '^';
}

string infixToPostfix(const string& infix) {
    stack<char> operators;
    string postfix;

    for (char ch : infix) {
        if (isspace(static_cast<unsigned char>(ch))) {
            continue;
        }

        if (isalnum(static_cast<unsigned char>(ch))) {
            postfix += ch;
        } else if (ch == '(') {
            operators.push(ch);
        } else if (ch == ')') {
            while (!operators.empty() && operators.top() != '(') {
                postfix += operators.top();
                operators.pop();
            }

            if (operators.empty()) {
                return "Error: mismatched parentheses";
            }
            operators.pop(); // Remove '('
        } else if (isOperator(ch)) {
            while (!operators.empty() &&
                   operators.top() != '(' &&
                   (precedence(operators.top()) > precedence(ch) ||
                    (precedence(operators.top()) == precedence(ch) &&
                     ch != '^'))) {
                postfix += operators.top();
                operators.pop();
            }
            operators.push(ch);
        } else {
            return "Error: invalid character in expression";
        }
    }

    while (!operators.empty()) {
        if (operators.top() == '(') {
            return "Error: mismatched parentheses";
        }
        postfix += operators.top();
        operators.pop();
    }

    return postfix;
}

int main() {
    string infix;

    cout << "Enter an infix expression (e.g. A+B*C): ";
    getline(cin, infix);

    cout << "Postfix expression: " << infixToPostfix(infix) << '\n';

    return 0;
}
