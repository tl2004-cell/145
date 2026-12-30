#include <cstddef>
#include <iostream>
#include <new>
#include <queue>
#include <string>

struct TreeNode {
    char data;
    TreeNode* left;
    TreeNode* right;
};

bool buildFromPreorder(const std::string& sequence, std::size_t& position, TreeNode*& tree) {
    if (position >= sequence.size()) {
        return false;
    }

    const char value = sequence[position++];
    if (value == '#') {
        tree = nullptr;
        return true;
    }

    tree = new (std::nothrow) TreeNode;
    if (tree == nullptr) {
        return false;
    }
    tree->data = value;
    tree->left = nullptr;
    tree->right = nullptr;

    if (!buildFromPreorder(sequence, position, tree->left) ||
        !buildFromPreorder(sequence, position, tree->right)) {
        return false;
    }
    return true;
}

bool createTree(const std::string& sequence, TreeNode*& tree) {
    tree = nullptr;
    std::size_t position = 0;
    if (!buildFromPreorder(sequence, position, tree) || position != sequence.size()) {
        return false;
    }
    return true;
}

void preorderTraversal(const TreeNode* tree, std::ostream& output) {
    if (tree == nullptr) {
        return;
    }
    output << tree->data;
    preorderTraversal(tree->left, output);
    preorderTraversal(tree->right, output);
}

void inorderTraversal(const TreeNode* tree, std::ostream& output) {
    if (tree == nullptr) {
        return;
    }
    inorderTraversal(tree->left, output);
    output << tree->data;
    inorderTraversal(tree->right, output);
}

void postorderTraversal(const TreeNode* tree, std::ostream& output) {
    if (tree == nullptr) {
        return;
    }
    postorderTraversal(tree->left, output);
    postorderTraversal(tree->right, output);
    output << tree->data;
}

void levelOrderTraversal(const TreeNode* tree, std::ostream& output) {
    if (tree == nullptr) {
        return;
    }

    std::queue<const TreeNode*> nodes;
    nodes.push(tree);
    bool first = true;
    while (!nodes.empty()) {
        const TreeNode* current = nodes.front();
        nodes.pop();

        if (!first) {
            output << ' ';
        }
        output << current->data;
        first = false;

        if (current->left != nullptr) {
            nodes.push(current->left);
        }
        if (current->right != nullptr) {
            nodes.push(current->right);
        }
    }
}

int countNodes(const TreeNode* tree) {
    if (tree == nullptr) {
        return 0;
    }
    return countNodes(tree->left) + countNodes(tree->right) + 1;
}

int countLeaves(const TreeNode* tree) {
    if (tree == nullptr) {
        return 0;
    }
    if (tree->left == nullptr && tree->right == nullptr) {
        return 1;
    }
    return countLeaves(tree->left) + countLeaves(tree->right);
}

int treeDepth(const TreeNode* tree) {
    if (tree == nullptr) {
        return 0;
    }
    const int leftDepth = treeDepth(tree->left);
    const int rightDepth = treeDepth(tree->right);
    return (leftDepth > rightDepth ? leftDepth : rightDepth) + 1;
}

void destroyTree(TreeNode* tree) {
    if (tree == nullptr) {
        return;
    }
    destroyTree(tree->left);
    destroyTree(tree->right);
    delete tree;
}

int main() {
    std::string sequence;
    std::cout << "请输入二叉树的先序序列（用 # 表示空子树）：";
    if (!(std::cin >> sequence)) {
        std::cerr << "读取序列失败。\n";
        return 1;
    }

    TreeNode* tree = nullptr;
    if (!createTree(sequence, tree)) {
        destroyTree(tree);
        std::cerr << "序列无效或内存分配失败，无法创建二叉树。\n";
        return 1;
    }

    std::cout << "先序遍历：";
    preorderTraversal(tree, std::cout);
    std::cout << '\n';

    std::cout << "中序遍历：";
    inorderTraversal(tree, std::cout);
    std::cout << '\n';

    std::cout << "后序遍历：";
    postorderTraversal(tree, std::cout);
    std::cout << '\n';

    std::cout << "层次遍历：";
    levelOrderTraversal(tree, std::cout);
    std::cout << '\n';

    std::cout << "结点总数：" << countNodes(tree) << '\n';
    std::cout << "叶子结点数：" << countLeaves(tree) << '\n';
    std::cout << "二叉树深度：" << treeDepth(tree) << '\n';

    destroyTree(tree);
    return 0;
}
