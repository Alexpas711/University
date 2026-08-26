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

int Level(Node* root, int current, int n) {
    if (root == nullptr) return 0;
    if (current == n) {
        bool isBranch = (root->left != nullptr || root->right != nullptr);
        if (isBranch) {
            cout << "Key: " << root->key << endl;
            return 1;
        }
        return 0;
    }
    return Level(root->left, current + 1, n)
        + Level(root->right, current + 1, n);
}

int main() {
    setlocale(LC_CTYPE, "Russian");
    Node* root = nullptr;
    root = insert(root, 5);
    root = insert(root, 2);
    root = insert(root, 8);
    root = insert(root, 1);
    root = insert(root, 3);
    root = insert(root, 9);
    root = insert(root, 10);

    int level;
    cout << "Введите уровень n: ";
    cin >> level;
    cout << endl;

    cout << "Ветви на уровне " << level << " " << endl;
    int count = Level(root, 1, level);
    cout << "\nКоличество ветвей: " << count << endl;

    return 0;
}