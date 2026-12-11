#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

class Node {
  public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};

class Solution {
  public:
    Node* buildTree(vector<int>& inorder, vector<int>& preorder) {
        unordered_map<int, int> Inmap;
        for (int i = 0; i < inorder.size(); i++) {
            Inmap[inorder[i]] = i; // Fixed: inorder[i], not preorder[i]
        }
        Node* root = buildTree(inorder, 0, inorder.size() - 1, preorder, 0, preorder.size() - 1, Inmap);
        return root;
    }

    Node* buildTree(vector<int>& inorder, int inStart, int inEnd, vector<int>& preorder, int preStart, int preEnd, unordered_map<int, int>& Inmap) {
        if (preStart > preEnd || inStart > inEnd) return NULL;

        Node* root = new Node(preorder[preStart]);
        int inroot = Inmap[root->data];
        int numsleft = inroot - inStart;

        root->left = buildTree(inorder, inStart, inroot - 1, preorder, preStart + 1, preStart + numsleft, Inmap);
        root->right = buildTree(inorder, inroot + 1, inEnd, preorder, preStart + numsleft + 1, preEnd, Inmap);

        return root;
    }
};

void printPostorder(Node* root) {
    if (!root) return;
    printPostorder(root->left);
    printPostorder(root->right);
    cout << root->data << " ";
}

int main() {
    vector<int> inorder  = {40, 20, 50, 10, 60, 30};
    vector<int> preorder = {10, 20, 40, 50, 30, 60};

    Solution sol;
    Node* root = sol.buildTree(inorder, preorder);

    cout << "Postorder of constructed tree: ";
    printPostorder(root);
    cout << "\n";

    return 0;
}