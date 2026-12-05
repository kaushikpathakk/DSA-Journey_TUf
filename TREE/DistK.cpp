#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <algorithm>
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
    void markParent(Node* root, unordered_map<Node*, Node*>& track, int target, Node*& star) {
        queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            Node* current = q.front();
            q.pop();
            if (current->data == target) star = current;
            if (current->left) {
                track[current->left] = current;
                q.push(current->left);
            }
            if (current->right) {
                track[current->right] = current;
                q.push(current->right);
            }
        }
    }

  public:
    vector<int> kDistanceNodes(Node* root, int target, int k) {
        unordered_map<Node*, Node*> track;
        Node* star = nullptr;
        markParent(root, track, target, star);

        unordered_map<Node*, bool> visited;
        queue<Node*> q;
        int cur_level = 0;
        q.push(star);
        visited[star] = true;

        while (!q.empty()) {
            int size = q.size();
            if (cur_level++ == k) break;
            for (int i = 0; i < size; i++) {
                Node* current = q.front();
                q.pop();
                if (current->left && !visited[current->left]) {
                    q.push(current->left);
                    visited[current->left] = true;
                }
                if (current->right && !visited[current->right]) {
                    q.push(current->right);
                    visited[current->right] = true;
                }
                if (track[current] && !visited[track[current]]) {
                    q.push(track[current]);
                    visited[track[current]] = true;
                }
            }
        }

        vector<int> ans;
        while (!q.empty()) {
            Node* cur = q.front();
            q.pop();
            ans.push_back(cur->data);
        }
        sort(ans.begin(), ans.end());
        return ans;
    }
};

int main() {
    Node* root = new Node(20);
    root->left = new Node(8);
    root->right = new Node(22);
    root->left->left = new Node(4);
    root->left->right = new Node(12);
    root->left->right->left = new Node(10);
    root->left->right->right = new Node(14);

    int target = 8;
    int k = 2;

    Solution sol;
    vector<int> res = sol.kDistanceNodes(root, target, k);

    for (int x : res) {
        cout << x << " ";
    }
    cout << "\n";

    return 0;
}