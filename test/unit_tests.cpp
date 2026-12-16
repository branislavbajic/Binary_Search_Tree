#include <catch2/catch_test_macros.hpp>
#include <fstream>
#include <filesystem>

#include "bst.h"

TEST_CASE("Empty tree at the beginning") {

    BST bst;

    CHECK(bst.getNumberOfElements() == 0);
    CHECK(bst.search(10) == bst.end());
    CHECK(bst.findMin() == bst.end());
    CHECK(bst.findMax() == bst.end());

}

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

TEST_CASE("Iterator navigates to child nodes correctly") {

    BST bst;

    bst.insert(10);
    bst.insert(5);
    bst.insert(15);
    bst.insert(12);

    const auto root = bst.search(10);
    REQUIRE(root != bst.end());
    REQUIRE(*root == 10);

    const auto left_child = root.left();
    REQUIRE(left_child != bst.end());
    REQUIRE(*left_child == 5);

    const auto right_child = root.right();
    REQUIRE(right_child != bst.end());
    REQUIRE(*right_child == 15);
    REQUIRE(right_child.left() != bst.end());
    REQUIRE(*right_child.left() == 12);

    CHECK(root.left().left() == bst.end());
    CHECK(root.right().left().right() == bst.end());

}

TEST_CASE("Predecessor and successor are correct") {

    BST bst;

    bst.insert(20);
    bst.insert(10);
    bst.insert(30);
    bst.insert(5);
    bst.insert(15);
    bst.insert(25);
    bst.insert(35);

    const auto pred_15 = bst.findPredecessor(15);
    REQUIRE(pred_15 != bst.end());
    REQUIRE(*pred_15 == 10);

    const auto succ_15 = bst.findSuccessor(15);
    REQUIRE(succ_15 != bst.end());
    REQUIRE(*succ_15 == 20);

    const auto pred_5 = bst.findPredecessor(5);
    REQUIRE(pred_5 == bst.end());

    const auto succ_35 = bst.findSuccessor(35);
    REQUIRE(succ_35 == bst.end());

}

TEST_CASE("Predecessor and successor throw exception for missing elements") {

    BST bst;

    bst.insert(10);
    bst.insert(20);

    REQUIRE_THROWS_AS(bst.findPredecessor(15), std::logic_error);
    REQUIRE_THROWS_AS(bst.findSuccessor(25), std::logic_error);

}


namespace fs = std::filesystem;

namespace {
    struct TempFileGuard {
        fs::path path;

        ~TempFileGuard() {
            std::error_code ec;
            fs::remove(path, ec);
        }
    };
} // namespace

TEST_CASE("BST restores preorder structure from a temporary file") {
    const fs::path temp_path = fs::temp_directory_path() / "bst_preorder_sample.txt";
    TempFileGuard guard{temp_path};

    // Unutrašnji blok {} obezbeđuje da se std::ofstream zatvori pre nego što restoreFromFile čita fajl
    {
        std::ofstream out(temp_path);
        REQUIRE(out.is_open());
        out << "8 3 1 # # 6 4 # # 7 # # 10 # 14 13 # # #\n";
    }

    BST bst;
    REQUIRE_NOTHROW(bst.restoreFromFile(temp_path.string()));
    REQUIRE(bst.getNumberOfElements() == 9);
    REQUIRE(bst.search(10) != bst.end());
    REQUIRE(bst.search(8) != bst.end());
    REQUIRE(*bst.findPredecessor(10) == 8);
    REQUIRE(*bst.findSuccessor(3) == 4);

}


// Element deletion

TEST_CASE("BST deletes elements correctly") {

    BST bst;

    bst.insert(8);
    bst.insert(3);
    bst.insert(10);
    bst.insert(14);
    bst.insert(1);
    bst.insert(6);
    bst.insert(7);
    bst.insert(13);
    bst.insert(4);

    SECTION("Leaf node") {
        bst.deleteElement(4);
        REQUIRE(bst.getNumberOfElements() == 8);
        REQUIRE(bst.search(4) == bst.end());
    }

    SECTION("Node with one child") {
        bst.deleteElement(10);
        REQUIRE(bst.getNumberOfElements() == 8);
        REQUIRE(bst.search(10) == bst.end());
        REQUIRE(*bst.findPredecessor(13) == 8);
    }

    SECTION("Node with two children") {
        bst.deleteElement(3);
        REQUIRE(bst.getNumberOfElements() == 8);
        REQUIRE(bst.search(3) == bst.end());
        REQUIRE(*bst.findPredecessor(4) == 1);
        REQUIRE(*bst.findSuccessor(1) == 4);
    }

    SECTION("Exception for missing elements") {
        REQUIRE_THROWS_AS(bst.deleteElement(100), std::logic_error);
    }

}

