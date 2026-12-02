#include <iostream>
#include <vector>
using namespace std;

class Node {
  public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

class Solution {
  public:
    Node* Lca(Node* root, int n1, int n2) {
        if (root == nullptr || root->data == n1 || root->data == n2) {
            return root;
        }

        Node* left = Lca(root->left, n1, n2);
        Node* right = Lca(root->right, n1, n2);

        if (left == nullptr) return right;
        else if (right == nullptr) return left;
        else return root;
    }
};

int main() {
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);

    Solution sol;
    Node* ans = sol.Lca(root, 4, 5);
    if (ans) cout << ans->data << "\n";

    return 0;
}