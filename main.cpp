
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <queue>
#include <algorithm>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

TreeNode* insertIntoBST(TreeNode* root, int val) {
    if (!root) return new TreeNode(val);
    
    if (val < root->val) {
        root->left = insertIntoBST(root->left, val);
    } else {
        root->right = insertIntoBST(root->right, val);
    }
    
    return root;
}

TreeNode* buildBSTFromLevelOrder(const vector<int>& levelOrder) {
    if (levelOrder.empty()) return nullptr;
    
    TreeNode* root = nullptr;
    for (int val : levelOrder) {
        root = insertIntoBST(root, val);
    }
    
    return root;
}

void reverseInorder(TreeNode* root, int k, int& count, int& result) {
    if (!root || count >= k) return;
    
    // Traverse right subtree first (for reverse inorder)
    reverseInorder(root->right, k, count, result);
    
    count++;
    if (count == k) {
        result = root->val;
        return;
    }
    
    // Traverse left subtree
    reverseInorder(root->left, k, count, result);
}

int findKthLargest(TreeNode* root, int k) {
    int count = 0;
    int result = -1;
    reverseInorder(root, k, count, result);
    return result;
}

void deleteTree(TreeNode* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

vector<int> parseArray(const string& input) {
    vector<int> result;
    string trimmed = input;
    
    // Remove brackets and spaces
    trimmed.erase(remove(trimmed.begin(), trimmed.end(), '['), trimmed.end());
    trimmed.erase(remove(trimmed.begin(), trimmed.end(), ']'), trimmed.end());
    trimmed.erase(remove(trimmed.begin(), trimmed.end(), ' '), trimmed.end());
    
    if (trimmed.empty()) return result;
    
    stringstream ss(trimmed);
    string token;
    
    while (getline(ss, token, ',')) {
        if (!token.empty()) {
            result.push_back(stoi(token));
        }
    }
    
    return result;
}

int main() {
    string line;
    vector<int> rootValues;
    int cnt = 0;
    
    // Read entire input
    string input;
    while (getline(cin, line)) {
        input += line + " ";
    }
    
    // Parse root array
    size_t rootStart = input.find('[');
    size_t rootEnd = input.find(']');
    if (rootStart != string::npos && rootEnd != string::npos) {
        string arrayStr = input.substr(rootStart, rootEnd - rootStart + 1);
        rootValues = parseArray(arrayStr);
    }
    
    // Parse cnt
    size_t cntPos = input.find("cnt");
    if (cntPos != string::npos) {
        size_t equalPos = input.find('=', cntPos);
        if (equalPos != string::npos) {
            size_t valueStart = equalPos + 1;
            // Skip spaces
            while (valueStart < input.length() && input[valueStart] == ' ') {
                valueStart++;
            }
            // Extract the number
            string cntStr;
            while (valueStart < input.length() && isdigit(input[valueStart])) {
                cntStr += input[valueStart];
                valueStart++;
            }
            if (!cntStr.empty()) {
                cnt = stoi(cntStr);
            }
        }
    }
    // Build BST and find k-th largest
    TreeNode* root = buildBSTFromLevelOrder(rootValues);
    int result = findKthLargest(root, cnt);
    
    cout << result << endl;
    
    // Clean up
    deleteTree(root);
    
    return 0;
}
