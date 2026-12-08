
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

// Pre Order Traversal (NRL)
// Node -> Right -> Left
void preOrderNRL(Node* root) {
    if (root == nullptr)
        return;

    cout << root->data << " ";
    preOrderNRL(root->right);
    preOrderNRL(root->left);
}

// Post Order Traversal (RLN)
// Right -> Left -> Node
void postOrderRLN(Node* root) {
    if (root == nullptr)
        return;

    postOrderRLN(root->right);
    postOrderRLN(root->left);
    cout << root->data << " ";
}

// In Order Traversal (RNL)
// Right -> Node -> Left
void inOrderRNL(Node* root) {
    if (root == nullptr)
        return;

    inOrderRNL(root->right);
    cout << root->data << " ";
    inOrderRNL(root->left);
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

    cout << "\nPre Order (NRL): ";
    preOrderNRL(root);

    cout << "\nPost Order (RLN): ";
    postOrderRLN(root);

    cout << "\nIn Order (RNL): ";
    inOrderRNL(root);

    return 0;
}

