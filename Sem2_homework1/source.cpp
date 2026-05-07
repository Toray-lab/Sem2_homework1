#include "header.hpp"
#include <fstream>
#include <stdexcept>

namespace tree {

BSTree::BSTree() : root(nullptr) {}

BSTree::BSTree(const BSTree& other) : root(nullptr) {
    root = copy(other.root);
}

BSTree::Node* BSTree::copy(Node* node) {
    if (!node) return nullptr;
    Node* newNode = new Node(node->data);
    newNode->left = copy(node->left);
    newNode->right = copy(node->right);
    return newNode;
}

BSTree::BSTree(BSTree&& other) noexcept : root(other.root) {
    other.root = nullptr;
}

BSTree::~BSTree() {
    clear();
}

BSTree& BSTree::operator=(const BSTree& other) {
    if (this != &other) {
        clear();
        root = copy(other.root);
    }
    return *this;
}

BSTree& BSTree::operator=(BSTree&& other) noexcept {
    if (this != &other) {
        clear();
        root = other.root;
        other.root = nullptr;
    }
    return *this;
}

void BSTree::add(int value) {
    root = add(root, value);
}

BSTree::Node* BSTree::add(Node* node, int value) {
    if (!node) return new Node(value);
    if (value < node->data)
        node->left = add(node->left, value);
    else if (value > node->data)
        node->right = add(node->right, value);
    return node;
}

void BSTree::remove(int value) {
    root = remove(root, value);
}

BSTree::Node* BSTree::remove(Node* node, int value) {
    if (!node) return nullptr;
    if (value < node->data) {
        node->left = remove(node->left, value);
    } else if (value > node->data) {
        node->right = remove(node->right, value);
    } else {
        if (!node->left) {
            Node* rightChild = node->right;
            delete node;
            return rightChild;
        } else if (!node->right) {
            Node* leftChild = node->left;
            delete node;
            return leftChild;
        } else {
            Node* minNode = node->right;
            while (minNode->left)
                minNode = minNode->left;
            node->data = minNode->data;
            node->right = remove(node->right, minNode->data);
        }
    }
    return node;
}

void BSTree::clear() {
    clear(root);
    root = nullptr;
}

void BSTree::clear(Node* node) {
    if (node) {
        clear(node->left);
        clear(node->right);
        delete node;
    }
}

bool BSTree::contains(int value) const {
    return contains(root, value);
}

bool BSTree::contains(Node* node, int value) const {
    if (!node) return false;
    if (value == node->data) return true;
    if (value < node->data) return contains(node->left, value);
    else return contains(node->right, value);
}

void BSTree::preorder(std::ostream& os) const {
    preorder(root, os);
    os << std::endl;
}

void BSTree::preorder(Node* node, std::ostream& os) const {
    if (node) {
        os << node->data << " ";
        preorder(node->left, os);
        preorder(node->right, os);
    }
}

void BSTree::inorder(std::ostream& os) const {
    inorder(root, os);
    os << std::endl;
}

void BSTree::inorder(Node* node, std::ostream& os) const {
    if (node) {
        inorder(node->left, os);
        os << node->data << " ";
        inorder(node->right, os);
    }
}

void BSTree::postorder(std::ostream& os) const {
    postorder(root, os);
    os << std::endl;
}

void BSTree::postorder(Node* node, std::ostream& os) const {
    if (node) {
        postorder(node->left, os);
        postorder(node->right, os);
        os << node->data << " ";
    }
}

std::ostream& operator<<(std::ostream& os, const BSTree& tree) {
    tree.inorder(os);
    return os;
}

void BSTree::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open())
        throw std::runtime_error("Failed to open file for writing");
    save(root, file);
    file.close();
}

void BSTree::save(Node* node, std::ostream& os) const {
    if (!node) {
        os << "# ";
        return;
    }
    os << node->data << " ";
    save(node->left, os);
    save(node->right, os);
}

void BSTree::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open())
        throw std::runtime_error("Failed to open file for writing");
    clear();
    root = load(file);
    file.close();
}

BSTree::Node* BSTree::load(std::istream& is) {
    std::string token;
    if (!(is >> token)) return nullptr;
    if (token == "#") return nullptr;
    int value = std::stoi(token);
    Node* node = new Node(value);
    node->left = load(is);
    node->right = load(is);
    return node;
}

}