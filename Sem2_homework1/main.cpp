#include "header.hpp"
#include <iostream>

int main() {
    using namespace tree;

    try {
        BSTree tree;

        tree.add(50);
        tree.add(30);
        tree.add(70);
        tree.add(20);
        tree.add(40);
        tree.add(60);
        tree.add(80);

        std::cout << "Initial tree (inorder): " << tree << std::endl;

        std::cout << "Preorder traversal: ";

        std::cout << "Postorder traversal: ";
        tree.postorder();

        std::cout << "Search for 40: " << (tree.contains(40) ? "found" : "not found") << std::endl;
        std::cout << "Search for 100: " << (tree.contains(100) ? "found" : "not found") << std::endl;

        tree.remove(30);
        std::cout << "After removing 30: " << tree << std::endl;

        tree.saveToFile("tree.txt");
        std::cout << "Tree saved to tree.txt" << std::endl;

        BSTree tree2;
        tree2.loadFromFile("tree.txt");
        std::cout << "Loaded tree: " << tree2 << std::endl;

        BSTree tree3(tree2);
        std::cout << "Copy of tree: " << tree3 << std::endl;

        BSTree tree4(std::move(tree3));
        std::cout << "Moved tree: " << tree4 << std::endl;
        std::cout << "Original after move (empty): " << tree3 << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}