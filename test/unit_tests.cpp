#include <catch2/catch_test_macros.hpp>

#include "bst.h"

TEST_CASE("Inserted value can be found") {

    BST bst;

    bst.insert(10);
    
    const auto found = bst.search(10);
    REQUIRE(found != bst.end());
    REQUIRE(*found == 10);

}

TEST_CASE("Search returns end for a missing value only") {

    BST bst;

    bst.insert(10);
    bst.insert(15);
    bst.insert(5);
    
    REQUIRE(bst.search(10) != bst.end());
    REQUIRE(bst.search(7) == bst.end());

}

TEST_CASE("Minimum and maximum are correct") {

    BST bst;

    bst.insert(17);
    bst.insert(11);
    bst.insert(-4);
    bst.insert(852);
    bst.insert(70);

    const auto min = bst.findMin();
    const auto max = bst.findMax();

    REQUIRE(min != bst.end());
    REQUIRE(max != bst.end());
    REQUIRE(*min == -4);
    REQUIRE(*max == 852);

}

TEST_CASE("Number of elements is correct") {

    BST bst;

    CHECK(bst.getNumberOfElements() == 0);

    bst.insert(10);
    CHECK(bst.getNumberOfElements() == 1);

    bst.insert(15);
    CHECK(bst.getNumberOfElements() == 2);

    bst.insert(5);
    CHECK(bst.getNumberOfElements() == 3);

}

TEST_CASE("Empty tree at the beginning") {

    BST bst;

    CHECK(bst.getNumberOfElements() == 0);
    CHECK(bst.search(10) == bst.end());
    CHECK(bst.findMin() == bst.end());
    CHECK(bst.findMax() == bst.end());

}

