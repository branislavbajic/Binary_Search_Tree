//
// Created by Branislav Bajic on 06-Jul-26.
//

#ifndef _BST_H_
#define _BST_H_

#include <memory>

class BST {

    // private struct, defined here to be visible to iterator
    struct Node {
        int data;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
        Node* parent;

        explicit Node(int val, Node* p) : data(val), left(nullptr), right(nullptr), parent(p) {}
    };

    public:
        // public wrapper around private Node
        class [[nodiscard]] Iterator {
            public:
                int& operator*() const { return current->data; }
                bool operator==(const Iterator& other) const { return current == other.current; }
                bool operator!=(const Iterator& other) const { return current != other.current; }

                Iterator left() const {
                    return Iterator(current->left.get());
                }

                Iterator right() const {
                    return Iterator(current->right.get());
                }

            private:
                Node* current;
                friend class BST; // BST u svojim metodama mora da pristupa nekim privatnim stvarima Iteratora

                explicit Iterator(Node* n) : current(n) {}
        };

        BST();

        void restoreFromFile(const std::string&);

        // Iterator begin() const;
        Iterator end() const;

        Iterator search(int) const;
        Iterator findMin() const;
        Iterator findMax() const;
        Iterator findPredecessor(int) const;
        Iterator findSuccessor(int) const;

        void insert(int);
        void deleteElement(int);

        // getters
        [[nodiscard]] unsigned int getNumberOfElements() const;

        // printing methods
        void printLevelOrder() const;

    private:
        // fields
        std::unique_ptr<Node> root; // is nullptr by default
        unsigned int number_of_nodes;

        // Helper methods
        void _preorderRestore(std::unique_ptr<Node>&, Node*, std::fstream&);
        Node* _findMin(Node*) const;
        Node* _findMax(Node*) const;

};

#endif //_BST_H_
