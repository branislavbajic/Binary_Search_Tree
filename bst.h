//
// Created by Branislav Bajic on 06-Jul-26.
//

#ifndef _BST_H_
#define _BST_H_

#include <memory>

class BST {

    public:
        BST();

        void restoreFromFile(const std::string&);
        bool search(int) const;
        void findMinMax() const;

        // getters
        unsigned int getNumberOfElements() const;

        // printing methods
        void printLevelOrder() const;

    private:
        struct Node {
            int data;
            std::unique_ptr<Node> left;
            std::unique_ptr<Node> right;

            explicit Node(int val) : data(val), left(nullptr), right(nullptr) {}
        };

        // fields
        std::unique_ptr<Node> root; // is nullptr by default
        unsigned int number_of_nodes;

        // Helper methods

        void _preorderRestore(std::unique_ptr<Node>&, std::fstream&);

};

#endif //_BST_H_
