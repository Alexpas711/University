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

void Sum(Node* root, int& sum, int& count) {
    if (root == nullptr) return;
    sum += root->key;
    count++;
    Sum(root->left, sum, count);
    Sum(root->right, sum, count);
}

double average(Node* root) {
    if (root == nullptr) return 0;
    int sum = 0, count = 0;
    Sum(root, sum, count);
    return (double)sum / count;
}

int main() {
    Node* root = nullptr;
    root = insert(root, 5);
    root = insert(root, 2);
    root = insert(root, 8);
    root = insert(root, 1);
    root = insert(root, 3);
    root = insert(root, 9);
    root = insert(root, 10);

    cout << "Среднее арифметическое: " << average(root) << endl;

    return 0;
}