#include "CompleteBinaryTree.hpp"

#include <iostream>

void CompleteBinaryTree::insert(const std::string &value) {
    auto newNode = std::make_unique<Node>(value);
    const std::size_t position = size + 1;
    auto *slot = &root;

    // In one-based indexing, each bit after the leading 1 selects a child.
    std::size_t bit = 1;
    while (bit <= position / 2) {
        bit *= 2;
    }
    for (bit /= 2; bit != 0; bit /= 2) {
        slot = (position & bit) ? &(*slot)->right : &(*slot)->left;
    }

    *slot = std::move(newNode);
    ++size;
}

bool CompleteBinaryTree::find(const std::string &value) const {
    return find(root.get(), value);
}

bool CompleteBinaryTree::find(const Node *node, const std::string &value) {
    return node && (node->value == value || find(node->left.get(), value) ||
                    find(node->right.get(), value));
}

bool CompleteBinaryTree::isComplete() const {
    return checkPositions(root.get(), 0, countNodes(root.get()));
}

std::size_t CompleteBinaryTree::countNodes(const Node *node) {
    return node ? 1 + countNodes(node->left.get()) + countNodes(node->right.get()) : 0;
}

bool CompleteBinaryTree::checkPositions(const Node *node, std::size_t position, std::size_t size) {
    if (!node) {
        return true;
    }
    return position < size && checkPositions(node->left.get(), 2 * position + 1, size) &&
           checkPositions(node->right.get(), 2 * position + 2, size);
}

std::vector<std::string> CompleteBinaryTree::getData() const {
    std::vector<std::string> values;
    if (!root) {
        return values;
    }

    std::vector<const Node *> queue{root.get()};
    for (std::size_t i = 0; i < queue.size(); ++i) {
        const Node *node = queue[i];
        values.push_back(node->value);
        if (node->left) {
            queue.push_back(node->left.get());
        }
        if (node->right) {
            queue.push_back(node->right.get());
        }
    }
    return values;
}

void CompleteBinaryTree::setData(const std::vector<std::string> &values) {
    root.reset();
    size = 0;
    for (const auto &value : values) {
        insert(value);
    }
}

void CompleteBinaryTree::printTree() const {
    if (root) {
        printNode(root.get(), "", "Root: ");
    } else {
        std::cout << "(empty)\n";
    }
}

void CompleteBinaryTree::printNode(const Node *node, const std::string &indent, const char *label) {
    if (!node) {
        return;
    }
    std::cout << indent << label << node->value << '\n';
    printNode(node->left.get(), indent + "    ", "L: ");
    printNode(node->right.get(), indent + "    ", "R: ");
}

std::vector<std::string> CompleteBinaryTree::traversal(const std::string &order) const {
    if (order == "BFS") {
        return getData();
    }
    std::vector<std::string> values;
    traverse(root.get(), order, values);
    return values;
}

void CompleteBinaryTree::traverse(const Node *node, const std::string &order,
                                  std::vector<std::string> &values) {
    if (!node) {
        return;
    }
    if (order == "PRE") {
        values.push_back(node->value);
    }
    traverse(node->left.get(), order, values);
    if (order == "IN") {
        values.push_back(node->value);
    }
    traverse(node->right.get(), order, values);
    if (order == "POST") {
        values.push_back(node->value);
    }
}
