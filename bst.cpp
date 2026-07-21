//
// Created by Branislav Bajic on 06-Jul-26.
//

#include <iostream>
#include <fstream>

#include <queue>

#include "bst.h"

BST::BST() : root(nullptr), number_of_nodes(0) {};

unsigned int BST::getNumberOfElements() const {
    return number_of_nodes;
}

void BST::restoreFromFile(const std::string &filename) {

    std::fstream ifs;

    ifs.open(filename, std::ios::in);

    if (!ifs) {
        throw std::runtime_error("Nije moguce otvoriti fajl " + filename);
    }

    _preorderRestore(root, nullptr, ifs);

    ifs.close();

}

BST::Iterator BST::end() const {
    return Iterator(nullptr);
}

BST::Iterator BST::search(int key) const {

    Node* current = root.get();

    while (current != nullptr) {
        if (current->data == key) {
            return Iterator(current);
        }

        if (key < current->data) {
            current = current->left.get();
        }
        else {
            current = current->right.get();
        }
    }

    return end();

}

BST::Iterator BST::findMin() const {

    if (root == nullptr) {
        return Iterator(nullptr);
    }

    Node* curr;

    curr = root.get();

    while (curr->left != nullptr) {
        curr = curr->left.get();
    }

    return Iterator(curr);

}

BST::Iterator BST::findMax() const {

    if (root == nullptr) {
        return Iterator(nullptr);
    }

    Node* curr;

    curr = root.get();

    while (curr->right != nullptr) {
        curr = curr->right.get();
    }

    return Iterator(curr);

}

void BST::printLevelOrder() const {

    if (number_of_nodes == 0) {
        std::cout << "Stablo je prazno!";
    }
    else {
        std::cout << "Level order traversal: ";

        std::queue<Node*> q;
        Node* curr = root.get();

        if (curr != nullptr) {
            q.push(curr);
        }

        while (!q.empty()) {
            Node* elem = q.front();
            q.pop();
            std::cout << elem->data << " ";
            if (elem->left) q.push(elem->left.get());
            if (elem->right) q.push(elem->right.get());
        }
    }

    std::cout << std::endl;

}

// Helper methods

void BST::_preorderRestore(std::unique_ptr<Node>& node, Node* parent, std::fstream& ifs) {

    std::string val;

    ifs >> val;

    if (!ifs || val == "#") {
        return;
    }

    node = std::make_unique<Node>(std::stoi(val), parent);
    number_of_nodes++;
    _preorderRestore(node->left, node.get(), ifs);
    _preorderRestore(node->right, node.get(), ifs);

}
