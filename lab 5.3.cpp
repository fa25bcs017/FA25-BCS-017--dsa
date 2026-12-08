#include <iostream>
#include <stack>
#include <map>
#include <string>
#include <cmath>
#include <cctype>
using namespace std;

bool isOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' ||
           ch == '/' || ch == '^';
}

bool evaluatePostfix(const string& postfix, double& result) {
    stack<double> values;
    map<char, double> variables;

    for (char ch : postfix) {
        if (isspace(static_cast<unsigned char>(ch))) {
            continue;
        }

        if (isdigit(static_cast<unsigned char>(ch))) {
            values.push(ch - '0');
        } else if (isalpha(static_cast<unsigned char>(ch))) {
            if (variables.find(ch) == variables.end()) {
                cout << "Enter the value of " << ch << ": ";
                cin >> variables[ch];
            }
            values.push(variables[ch]);
        } else if (isOperator(ch)) {
            if (values.size() < 2) {
                return false;
            }

            double right = values.top();
            values.pop();
            double left = values.top();
            values.pop();

            double answer;
            switch (ch) {
                case '+': answer = left + right; break;
                case '-': answer = left - right; break;
                case '*': answer = left * right; break;
                case '/':
                    if (right == 0) {
                        cout << "Error: division by zero.\n";
                        return false;
                    }
                    answer = left / right;
                    break;
                case '^': answer = pow(left, right); break;
                default: return false;
            }

            values.push(answer);
        } else {
            cout << "Error: invalid character in expression.\n";
            return false;
        }
    }

    if (values.size() != 1) {
        return false;
    }

    result = values.top();
    return true;
}

int main() {
    string postfix;
    double result;

    cout << "Enter a postfix expression (e.g. AB+C*): ";
    getline(cin, postfix);

    if (evaluatePostfix(postfix, result)) {
        cout << "Result: " << result << '\n';
    } else {
        cout << "Invalid postfix expression.\n";
    }

    return 0;
}
