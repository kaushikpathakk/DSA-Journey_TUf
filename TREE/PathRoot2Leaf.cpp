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
  private:
    void getpaths(Node* root, vector<int>& arr, vector<vector<int>>& ans) {
        if (!root) return;

        arr.push_back(root->data);

        if (root->left == nullptr && root->right == nullptr) {
            ans.push_back(arr);
        } else {
            getpaths(root->left, arr, ans);
            getpaths(root->right, arr, ans);
        }

        arr.pop_back();
    }

  public:
    vector<vector<int>> paths(Node* root) {
        vector<vector<int>> ans;
        vector<int> arr;
        getpaths(root, arr, ans);
        return ans;
    }
};

int main() {
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->right = new Node(4);

    Solution sol;
    vector<vector<int>> res = sol.paths(root);

    for (auto& path : res) {
        for (int val : path) {
            cout << val << " ";
        }
        cout << "\n";
    }

    return 0;
}