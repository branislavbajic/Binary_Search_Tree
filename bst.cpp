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

    Node* min_elem = _findMin(root.get());

    return Iterator(min_elem);

}

BST::Iterator BST::findMax() const {

    Node* max_elem = _findMax(root.get());

    return Iterator(max_elem);

}

BST::Iterator BST::findPredecessor(const int key) const {

    Node* elem = search(key).current;

    if (elem == nullptr) {
        throw std::logic_error("Element ne postoji u stablu!");
    }

    Node* prev = nullptr;
    if (elem->left != nullptr) {
        // ima levog sina
        prev = _findMax(elem->left.get());;
    }
    else {
        Node* curr = elem;
        while (curr->parent != nullptr) {
            if (curr->parent->right.get() == curr) {
                prev = curr->parent;
                break;
            }

            curr = curr->parent;
        }
    }

    return Iterator(prev);


}

BST::Iterator BST::findSuccessor(int key) const {

    Node* elem = search(key).current;

    if (elem == nullptr) {
        throw std::logic_error("Element ne postoji u stablu!");
    }

    Node* succ = nullptr;
    if (elem->right != nullptr) {
        // ima desnog sina
        succ = _findMin(elem->right.get());
    }
    else {
        Node* curr = elem;
        while (curr->parent != nullptr) {
            if (curr->parent->left.get() == curr) {
                succ = curr->parent;
                break;
            }

            curr = curr->parent;
        }
    }

    return Iterator(succ);

}

void BST::insert(int value) {

    std::unique_ptr<Node> new_node = std::make_unique<Node>(value, nullptr);

    Node* prev = nullptr;
    Node* curr = root.get();

    while (curr != nullptr) {

        if (curr->data == value) {
            throw std::logic_error("Element vec postoji u stablu!");
        }

        prev = curr;
        if (value < curr->data) {
            curr = curr->left.get();
        }
        else {
            curr = curr->right.get();
        }

    }

    if (prev == nullptr) {
        root = std::move(new_node);
    }
    else {
        new_node->parent = prev;
        if (value < prev->data) {
            prev->left = std::move(new_node);
        }
        else {
            prev->right = std::move(new_node);
        }
    }

}

void BST::deleteElement(int value) {

    Node* current = root.get();

    while (current != nullptr) {
        if (current->data == value) {
            break;
        }

        if (value < current->data) {
            current = current->left.get();
        }
        else {
            current = current->right.get();
        }
    }

    if (current == nullptr) {
        throw std::logic_error("Element ne postoji u stablu!");
    }

    // Leaf
    if (current->left == nullptr && current->right == nullptr) {
        if (current == current->parent->left.get()) {
            current->parent->left = nullptr;
        }
        else {
            current->parent->right = nullptr;
        }
    }
    else
    // One son
    if ((current->left == nullptr && current->right != nullptr) || (current->left != nullptr && current->right == nullptr)) {

        if (current == current->parent->left.get()) {
            if (current->left != nullptr) {
                current->left->parent = current->parent;
                current->parent->left = std::move(current->left);
            }
            else {
                current->right->parent = current->parent;
                current->parent->left = std::move(current->right);
            }
        }
        else {
            if (current->left != nullptr) {
                current->left->parent = current->parent;
                current->parent->right = std::move(current->left);
            }
            else {
                current->right->parent = current->parent;
                current->parent->right = std::move(current->right);
            }
        }
    }
    else
    // Both sons
    if (current->left != nullptr && current->right != nullptr) {

        Node* succ = _findMin(current->right.get());

        current->data = succ->data;

        if (succ->right != nullptr) {
            succ->right->parent = succ->parent;
        }

        if (succ == succ->parent->left.get()) {
            succ->parent->left = std::move(succ->right);
        }
        else {
            succ->parent->right = std::move(succ->right);
        }

    }

    number_of_nodes--;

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

BST::Node* BST::_findMin(Node* _root) const {

    if (root == nullptr) {
        return nullptr;
    }

    Node* curr = _root;

    while (curr->left != nullptr) {
        curr = curr->left.get();
    }

    return curr;

}

BST::Node* BST::_findMax(Node* _root) const {

    if (root == nullptr) {
        return nullptr;
    }

    Node* curr = _root;

    while (curr->right != nullptr) {
        curr = curr->right.get();
    }

    return curr;

}
