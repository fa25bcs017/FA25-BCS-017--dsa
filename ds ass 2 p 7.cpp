#include <iostream>
using namespace std;

class ArrayQueue {
    int a[100], f, r, n;
public:
    ArrayQueue(): f(0), r(0), n(0) {}
    bool empty() const { return n == 0; }
    bool enqueue(int x) {
        if (n == 100) return false;
        a[r] = x; r = (r + 1) % 100; ++n; return true;
    }
    int dequeue() { int x = a[f]; f = (f + 1) % 100; --n; return x; }
};

int main() {
    ArrayQueue q; int a[100], n, x;
    cout << "Number of values (max 100): "; cin >> n;
    if (n < 0 || n > 100) { cout << "Invalid count\n"; return 0; }
    cout << "Enter values: ";
    for (int i = 0; i < n; ++i) { cin >> x; q.enqueue(x); }
    for (int i = 0; i < n; ++i) a[i] = q.dequeue();
    for (int i = 0; i < n - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[minIndex]) minIndex = j;
        int t = a[i]; a[i] = a[minIndex]; a[minIndex] = t;
    }
    for (int i = 0; i < n; ++i) q.enqueue(a[i]);
    cout << "Sorted values: ";
    while (!q.empty()) cout << q.dequeue() << ' ';
    cout << '\n'; return 0;
}


