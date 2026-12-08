#include <iostream>
#include <stack>
#include <string>
using namespace std;

bool isMatchingPair(char opening, char closing) {
    return (opening == '(' && closing == ')') ||
           (opening == '[' && closing == ']') ||
           (opening == '{' && closing == '}');
}

bool isBalanced(const string& expression) {
    stack<char> brackets;

    for (char ch : expression) {
        if (ch == '(' || ch == '[' || ch == '{') {
            brackets.push(ch);
        } else if (ch == ')' || ch == ']' || ch == '}') {
            if (brackets.empty() ||
                !isMatchingPair(brackets.top(), ch)) {
                return false;
            }
            brackets.pop();
        }
    }

    return brackets.empty();
}

int main() {
    string expression;

    cout << "Enter a bracket expression: ";
    getline(cin, expression);

    if (isBalanced(expression)) {
        cout << "The brackets are balanced.\n";
    } else {
        cout << "The brackets are not balanced.\n";
    }

    return 0;
}
