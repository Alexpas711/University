#include <iostream>
using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    Node(int k) : key(k), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int key) {
    if (!root) return new Node(key);
    if (key < root->key)
        root->left = insert(root->left, key);
    else
        root->right = insert(root->right, key);
    return root;
}

int sumLeaves(Node* p1) {
    if (p1 == nullptr) return 0;
    if (p1->left == nullptr && p1->right == nullptr) return p1->key;
    return sumLeaves(p1->left) + sumLeaves(p1->right);
}

int main() {
    Node* p1 = nullptr;
    p1 = insert(p1, 5);
    p1 = insert(p1, 2);
    p1 = insert(p1, 8);
    p1 = insert(p1, 1);
    p1 = insert(p1, 3);
    p1 = insert(p1, 9);
    p1 = insert(p1, 10);

    cout << "Сумма листьев: " << sumLeaves(p1) << endl;

    return 0;
}