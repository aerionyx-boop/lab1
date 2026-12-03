#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

class CompleteBinaryTree {
  public:
    void insert(const std::string &value);
    bool find(const std::string &value) const;
    bool isComplete() const;
    void printTree() const;
    std::vector<std::string> getData() const;
    void setData(const std::vector<std::string> &values);
    std::vector<std::string> traversal(const std::string &order) const;

  private:
    struct Node {
        explicit Node(const std::string &value) : value(value) {
        }

        std::string value;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
    };

    static bool find(const Node *node, const std::string &value);
    static std::size_t countNodes(const Node *node);
    static bool checkPositions(const Node *node, std::size_t position, std::size_t size);
    static void printNode(const Node *node, const std::string &indent, const char *label);
    static void traverse(const Node *node, const std::string &order,
                         std::vector<std::string> &values);

    std::unique_ptr<Node> root;
    std::size_t size = 0;
};
