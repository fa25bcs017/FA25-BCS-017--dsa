#include <iostream>
using namespace std;

const int MAX = 100;  // Maximum size of each stack

// Stack implementation using an array
class Stack {
private:
    int arr[MAX];      // Stores stack elements
    int topIndex;      // Index of the top element

public:
    // Constructor: initially, the stack is empty
    Stack() {
        topIndex = -1;
    }

    // Returns true if the stack is empty
    bool isEmpty() {
        return topIndex == -1;
    }

    // Returns true if the stack is full
    bool isFull() {
        return topIndex == MAX - 1;
    }

    // Adds an element to the top of the stack
    void push(int x) {
        if (isFull()) {
            cout << "Stack is full." << endl;
            return;
        }

        arr[++topIndex] = x;
    }

    // Removes and returns the top element
    int pop() {
        if (isEmpty()) {
            cout << "Stack is empty." << endl;
            return -1;
        }

        return arr[topIndex--];
    }

    // Returns the top element without removing it
    int top() {
        if (isEmpty()) {
            cout << "Stack is empty." << endl;
            return -1;
        }

        return arr[topIndex];
    }

    // Displays elements from bottom to top
    void display() {
        cout << "[ ";

        for (int i = 0; i <= topIndex; i++) {
            cout << arr[i] << " ";
        }

        cout << "]";
    }
};

// Queue implementation using exactly two stacks
class MyQueue {
private:
    Stack s1, s2;

    // Moves elements from s1 to s2.
    // This reverses their order and makes the oldest
    // queue element available at the top of s2.
    void transfer() {
        while (!s1.isEmpty()) {
            s2.push(s1.pop());
        }
    }

public:
    // Adds an element at the rear of the queue
    void enqueue(int x) {
        if (s1.isFull()) {
            cout << "Queue is full." << endl;
            return;
        }

        s1.push(x);
        cout << "Enqueued: " << x << endl;
    }

    // Removes and returns the front element
    int dequeue() {
        // Transfer elements only when s2 is empty
        if (s2.isEmpty()) {
            transfer();
        }

        // If both stacks are empty, the queue is empty
        if (s2.isEmpty()) {
            cout << "Queue is empty." << endl;
            return -1;
        }

        return s2.pop();
    }

    // Returns the front element without removing it
    int front() {
        if (s2.isEmpty()) {
            transfer();
        }

        if (s2.isEmpty()) {
            cout << "Queue is empty." << endl;
            return -1;
        }

        return s2.top();
    }

    // The queue is empty only when both stacks are empty
    bool isEmpty() {
        return s1.isEmpty() && s2.isEmpty();
    }

    // Displays the internal state of both stacks
    void displayState() {
        cout << "s1 (bottom to top): ";
        s1.display();

        cout << "\ns2 (bottom to top): ";
        s2.display();

        cout << "\n\n";
    }
};

int main() {
    MyQueue q;  // Create a queue object

    // Perform the operations required in the question
    q.enqueue(15);
    q.displayState();

    q.enqueue(25);
    q.displayState();

    q.enqueue(35);
    q.displayState();

    cout << "Dequeued: " << q.dequeue() << endl;
    q.displayState();

    q.enqueue(45);
    q.displayState();

    cout << "Front: " << q.front() << endl;
    q.displayState();

    cout << "Dequeued: " << q.dequeue() << endl;
    q.displayState();

    return 0;
