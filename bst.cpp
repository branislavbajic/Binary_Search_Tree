//
// Created by Branislav Bajic on 06-Jul-26.
//

#include <iostream>
#include <fstream>

#include <queue>

#include "bst.h"

BST::BST() : root(nullptr), number_of_nodes(0) {};

void BST::restoreFromFile(const std::string &filename) {

    std::fstream ifs;

    ifs.open(filename, std::ios::in);

    if (!ifs) {
        throw std::runtime_error("Nije moguce otvoriti fajl " + filename);
    }

    _preorderRestore(root, ifs);

    ifs.close();

}

bool BST::search(int key) const {

    Node* curr = root.get();

    while (curr != nullptr) {
        if (curr->data == key) {
            return true;
        }

        if (key < curr->data) {
            curr = curr->left.get();
        }
        else {
            curr = curr->right.get();
        }
    }

    return false;

}

unsigned int BST::getNumberOfElements() const {
    return number_of_nodes;
}

void BST::printLevelOrder() const {

    std::queue<Node*> q;
    Node* curr = root.get();

    if (curr != nullptr) {
        q.push(curr);
    }

    std::cout << "Level order traversal: ";

    while (!q.empty()) {
        Node* elem = q.front();
        q.pop();
        std::cout << elem->data << " ";
        if (elem->left) q.push(elem->left.get());
        if (elem->right) q.push(elem->right.get());
    }

    std::cout << std::endl;

}

// Helper methods

void BST::_preorderRestore(std::unique_ptr<Node>& node, std::fstream& ifs) {

    std::string val;

    ifs >> val;

    if (!ifs || val == "#") {
        return;
    }

    node = std::make_unique<Node>(std::stoi(val));
    number_of_nodes++;
    _preorderRestore(node->left, ifs);
    _preorderRestore(node->right, ifs);

}
