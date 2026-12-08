#include <iostream>
using namespace std;

class ArrayStack {
    int a[100], topIndex;
public:
    ArrayStack(): topIndex(-1) {}
    bool empty() const { return topIndex == -1; }
    bool push(int x) {
        if (topIndex == 99) return false;
        a[++topIndex] = x; return true;
    }
    int pop() { return a[topIndex--]; }
};

int main() {
    ArrayStack s; int a[100], n, x;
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


