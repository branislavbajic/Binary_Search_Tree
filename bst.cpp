//
// Created by Branislav Bajic on 06-Jul-26.
//

#include <iostream>
#include <fstream>

#include <queue>

#include "bst.h"

BST::BST() = default;

void BST::restoreFromFile(const std::string &filename) {

    std::fstream ifs;

    if (root != nullptr) {
        throw std::logic_error("Cvorovi se mogu uvesti samo kada je stablo prazno!");
    }

    ifs.open(filename, std::ios::in);

    if (!ifs) {
        throw std::runtime_error("Nije moguce otvoriti fajl " + filename);
    }

    _preorderRestore(root, ifs);

    ifs.close();

}

void BST::printLevelOrder() {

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
