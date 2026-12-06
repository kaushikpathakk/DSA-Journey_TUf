#include <unordered_map>
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Node {
  public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = NULL;
        right = NULL;
    }
};

class solution {
  public:
    void TrackParent(Node* root, int target, unordered_map<Node*, Node*>& t, Node*& temp) {
        queue<Node*> q;
        q.push(root);
        if (root->data == target) temp = root;

        while (!q.empty()) {
            Node* curr = q.front();
            q.pop();

            if (curr->left) {
                if (curr->left->data == target) temp = curr->left;
                t[curr->left] = curr;
                q.push(curr->left);
            }
            if (curr->right) {
                if (curr->right->data == target) temp = curr->right;
                t[curr->right] = curr;
                q.push(curr->right);
            }
        }
    }

    int BurningTime(Node* root, int target) {
        if (!root) return 0;

        unordered_map<Node*, Node*> t;
        Node* temp = NULL;
        TrackParent(root, target, t, temp);

        unordered_map<Node*, bool> visited;
        queue<Node*> q;
        q.push(temp);
        visited[temp] = true;

        int time = 0;

        while (!q.empty()) {
            int size = q.size();
            bool burned = false;

            for (int i = 0; i < size; i++) {
                Node* curr = q.front();
                q.pop();

                if (curr->left && !visited[curr->left]) {
                    visited[curr->left] = true;
                    q.push(curr->left);
                    burned = true;
                }
                if (curr->right && !visited[curr->right]) {
                    visited[curr->right] = true;
                    q.push(curr->right);
                    burned = true;
                }
                if (t[curr] && !visited[t[curr]]) {
                    visited[t[curr]] = true;
                    q.push(t[curr]);
                    burned = true;
                }
            }

            if (burned) time++;
        }

        return time;
    }
};

int main() {
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);
    root->right->right = new Node(6);
    root->left->right->left = new Node(7);
    root->left->right->right = new Node(8);
    root->right->right->right = new Node(9);
    root->right->right->right->right = new Node(10);

    int target = 8;

    solution sol;
    cout << sol.BurningTime(root, target) << "\n";

    return 0;
}