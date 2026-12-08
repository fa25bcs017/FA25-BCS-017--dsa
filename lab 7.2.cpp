
#include <iostream>
using namespace std;

// Structure of a tree node
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = nullptr;
        right = nullptr;
    }
};

// Insert a node into BST
Node* insert(Node* root, int value) {
    if (root == nullptr) {
        return new Node(value);
    }

    if (value < root->data) {
        root->left = insert(root->left, value);
    }
    else {
        root->right = insert(root->right, value);
    }

    return root;
}

// Print leaf nodes
void printLeafNodes(Node* root) {
    if (root == nullptr)
        return;

    // Check if node has no children
    if (root->left == nullptr &&
        root->right == nullptr) {
        cout << root->data << " ";
        return;
    }

    printLeafNodes(root->left);
    printLeafNodes(root->right);
}

// Count leaf nodes
int countLeafNodes(Node* root) {
    if (root == nullptr)
        return 0;

    // If node is a leaf
    if (root->left == nullptr &&
        root->right == nullptr) {
        return 1;
    }

    return countLeafNodes(root->left) +
           countLeafNodes(root->right);
}

int main() {
    Node* root = nullptr;
    int n, value;

    cout << "Enter number of nodes: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Enter value: ";
        cin >> value;
        root = insert(root, value);
    }

    cout << "\nLeaf Nodes: ";
    printLeafNodes(root);

    cout << "\nTotal Leaf Nodes: "
         << countLeafNodes(root);

    return 0;
}

