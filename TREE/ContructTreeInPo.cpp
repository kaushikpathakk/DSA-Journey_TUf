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
  private:
    Node* buildTree(vector<int>& inorder, int inStart, int inEnd,
                    vector<int>& postorder, int poStart, int poEnd,
                    unordered_map<int, int>& Inmap) {
        if (inStart > inEnd || poStart > poEnd) return nullptr;

        Node* root = new Node(postorder[poEnd]);
        int inroot = Inmap[root->data];
        int numsleft = inroot - inStart;

        root->left = buildTree(inorder, inStart, inroot - 1,
                               postorder, poStart, poStart + numsleft - 1, Inmap);

        root->right = buildTree(inorder, inroot + 1, inEnd,
                                postorder, poStart + numsleft, poEnd - 1, Inmap);

        return root;
    }

  public:
    Node* buildTree(vector<int>& inorder, vector<int>& postorder) {
        if (inorder.size() != postorder.size()) return nullptr;

        unordered_map<int, int> Inmap;
        for (int i = 0; i < inorder.size(); i++) {
            Inmap[inorder[i]] = i;
        }

        Node* root = buildTree(inorder, 0, inorder.size() - 1,
                               postorder, 0, postorder.size() - 1, Inmap);
        return root;
    }
};

void printPreorder(Node* root) {
    if (!root) return;
    cout << root->data << " ";
    printPreorder(root->left);
    printPreorder(root->right);
}

int main() {
    vector<int> inorder   = {40, 20, 50, 10, 60, 30};
    vector<int> postorder = {40, 50, 20, 60, 30, 10};

    Solution sol;
    Node* root = sol.buildTree(inorder, postorder);

    cout << "Preorder: ";
    printPreorder(root); // Output: 10 20 40 50 30 60
    cout << "\n";

    return 0;
}