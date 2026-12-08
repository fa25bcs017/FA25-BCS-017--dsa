#include <iostream>
using namespace std;

class LinkedQueue {
    struct Node { int data; Node *next; Node(int x): data(x), next(NULL) {} };
    Node *f, *r; int n;
public:
    LinkedQueue(): f(NULL), r(NULL), n(0) {}
    ~LinkedQueue() { while (!empty()) dequeue(); }
    bool empty() const { return f == NULL; }
    int size() const { return n; }
    void enqueue(int x) {
        Node *p = new Node(x);
        if (r) r->next = p; else f = p;
        r = p; ++n;
    }
    int dequeue() {
        Node *p = f; int x = p->data; f = f->next;
        if (!f) r = NULL; delete p; --n; return x;
    }
};

int main() {
    LinkedQueue q; int a[100], n, x;
    cout << "Number of values (max 100): "; cin >> n;
    if (n < 0 || n > 100) { cout << "Invalid count\n"; return 0; }
    cout << "Enter values: ";
    for (int i = 0; i < n; ++i) { cin >> x; q.enqueue(x); }
    for (int i = 0; i < n; ++i) a[i] = q.dequeue();
    for (int i = 0; i < n - 1; ++i)
        for (int j = 0; j < n - i - 1; ++j)
            if (a[j] > a[j + 1]) { int t = a[j]; a[j] = a[j + 1]; a[j + 1] = t; }
    for (int i = 0; i < n; ++i) q.enqueue(a[i]);
    cout << "Sorted values: ";
    while (!q.empty()) cout << q.dequeue() << ' ';
    cout << '\n'; return 0;
}

