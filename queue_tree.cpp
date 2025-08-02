#include <iostream>
#include <queue>
#include <stack>

using namespace std;

// Definition for a binary tree node.
struct TreeNode {
    int value;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int x) : value(x), left(nullptr), right(nullptr) {}
};

// Function to build a binary tree from level order input
TreeNode* buildTree(const vector<int>& levelOrder) {
    if (levelOrder.empty() || levelOrder[0] == -1) {
        return nullptr;
    }

    TreeNode* root = new TreeNode(levelOrder[0]);
    queue<TreeNode*> q;
    q.push(root);
    int i = 1;

    while (i < levelOrder.size()) {
        TreeNode* current = q.front();
        q.pop();

        if (levelOrder[i] != -1) {
            current->left = new TreeNode(levelOrder[i]);
            q.push(current->left);
        }
        i++;

        if (i < levelOrder.size() && levelOrder[i] != -1) {
            current->right = new TreeNode(levelOrder[i]);
            q.push(current->right);
        }
        i++;
    }

    return root;
}

// Function to print the left boundary of the tree
void printLeftBoundary(TreeNode* root, queue<int>& q) {
    while (root) {
        q.push(root->value); // Add to the queue
        // Move to the left child if possible, otherwise move to the right child
        root = (root->left) ? root->left : root->right;
    }
}

// Function to print the right boundary of the tree (in reverse order)
void printRightBoundary(TreeNode* root, queue<int>& q) {
    stack<int> s;
    while (root) {
        s.push(root->value); // Push to stack
        // Move to the right child if possible, otherwise move to the left child
        root = (root->right) ? root->right : root->left;
    }

    // Pop elements from the stack and add to the queue
    while (!s.empty()) {
        q.push(s.top());
        s.pop();
    }
}

// Function to print all the leaf nodes of the tree
void printLeaves(TreeNode* root, queue<int>& q) {
    if (!root) return;

    // If it's a leaf node, add it to the queue
    if (!root->left && !root->right) {
        q.push(root->value);
    }

    printLeaves(root->left, q);
    printLeaves(root->right, q);
}

// Function to print the outer boundary of the binary tree
void printOuterBoundary(TreeNode* root) {
    if (!root) return;

    queue<int> q;

    // First, print the root node if it's not a leaf
    if (root->left || root->right) {
        q.push(root->value);
    }

    // Print the left boundary (excluding root and leaves)
    printLeftBoundary(root->left, q);

    // Print all leaf nodes
    printLeaves(root, q);

    // Print the right boundary (excluding root and leaves)
    printRightBoundary(root->right, q);

    // Print all nodes in the queue
    while (!q.empty()) {
        cout << q.front() << " ";
        q.pop();
    }
}

int main() {
    // Sample Input: level order representation of the binary tree
    vector<int> levelOrder = {10, 20, 30, 40, 70, -1, 50, 90, 110, -1, -1, 80, 60, -1, -1, -1, -1, 100, -1, -1, -1, -1, -1};

    // Build the tree
    TreeNode* root = buildTree(levelOrder);

    // Print the outer boundary
    printOuterBoundary(root);

    cout << endl;

    return 0;
}
