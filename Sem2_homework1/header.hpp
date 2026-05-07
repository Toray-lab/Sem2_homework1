#pragma once

#include <iostream>
#include <string>

namespace tree {

    class BSTree {
    private:
        struct Node {
            int data;
            Node* left;
            Node* right;
            Node(int value) : data(value), left(nullptr), right(nullptr) {}
        };

        Node* root;

        Node* copy(Node* node);
        void clear(Node* node);
        Node* add(Node* node, int value);
        Node* remove(Node* node, int value);
        bool contains(Node* node, int value) const;
        void preorder(Node* node, std::ostream& os) const;
        void inorder(Node* node, std::ostream& os) const;
        void postorder(Node* node, std::ostream& os) const;
        void save(Node* node, std::ostream& os) const;
        Node* load(std::istream& is);

    public:
        BSTree();
        BSTree(const BSTree& other);
        BSTree(BSTree&& other) noexcept;
        ~BSTree();

        BSTree& operator=(const BSTree& other);
        BSTree& operator=(BSTree&& other) noexcept;

        void add(int value);
        void remove(int value);
        void clear();
        bool contains(int value) const;

        void preorder(std::ostream& os = std::cout) const;
        void inorder(std::ostream& os = std::cout) const;
        void postorder(std::ostream& os = std::cout) const;

        friend std::ostream& operator<<(std::ostream& os, const BSTree& tree);

        void saveToFile(const std::string& filename) const;
        void loadFromFile(const std::string& filename);
    };

}