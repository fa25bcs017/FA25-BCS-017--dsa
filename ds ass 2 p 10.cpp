
#include <iostream>
using namespace std;

class LinkedStack {
    struct Node { int data; Node *next; Node(int x, Node *p): data(x), next(p) {} };
    Node *topNode;
public:
    LinkedStack(): topNode(NULL) {}
    ~LinkedStack() { while (!empty()) pop(); }
    bool empty() const { return topNode == NULL; }
    void push(int x) { topNode = new Node(x, topNode); }
    int pop() {
        Node *p = topNode; int x = p->data;
        topNode = p->next; delete p; return x;
    }
};

int main() {
    LinkedStack s; int a[100], n, x;
    cout << "Number of values (max 100): "; cin >> n;
    if (n < 0 || n > 100) { cout << "Invalid count\n"; return 0; }
    cout << "Enter values: ";
    for (int i = 0; i < n; ++i) { cin >> x; s.push(x); }
    for (int i = n - 1; i >= 0; --i) a[i] = s.pop();
    for (int i = 1; i < n; ++i) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) { a[j + 1] = a[j]; --j; }
        a[j + 1] = key;
    }
    for (int i = n - 1; i >= 0; --i) s.push(a[i]);
    cout << "Sorted values: ";
    while (!s.empty()) cout << s.pop() << ' ';
    cout << '\n'; return 0;
}


