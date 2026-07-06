//
// Created by Branislav Bajic on 06-Jul-26.
//

#ifndef _BST_H_
#define _BST_H_

#include <memory>

class BST {

public:
    BST();

private:
    struct Node {
        int data;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
    };

    std::unique_ptr<Node> root; // is nullptr by default

};

#endif //_BST_H_
