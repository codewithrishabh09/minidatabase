#include <cassert>
#include <iostream>
#include <stdexcept>

#include "minidatabase/index/b_plus_tree.h"

namespace {

using minidatabase::BPlusTree;
using minidatabase::IndexKey;
using minidatabase::RecordId;

void test_empty_tree() {
    BPlusTree tree;

    assert(tree.empty());
    assert(tree.size() == 0);
    assert(!tree.contains(10));
    assert(!tree.search(10).has_value());
}

void test_single_insert() {
    BPlusTree tree;

    tree.insert(10, 100);

    assert(!tree.empty());
    assert(tree.size() == 1);
    assert(tree.contains(10));

    const auto result = tree.search(10);

    assert(result.has_value());
    assert(result.value() == 100);
}

void test_multiple_insertions() {
    BPlusTree tree;

    tree.insert(30, 300);
    tree.insert(10, 100);
    tree.insert(20, 200);

    assert(tree.size() == 3);

    assert(tree.search(10).value() == 100);
    assert(tree.search(20).value() == 200);
    assert(tree.search(30).value() == 300);
}

void test_sorted_insertion() {
    BPlusTree tree;

    for (IndexKey key = 10; key <= 100; key += 10) {
        tree.insert(
            key,
            static_cast<RecordId>(key * 10));
    }

    assert(tree.size() == 10);

    for (IndexKey key = 10; key <= 100; key += 10) {
        const auto result = tree.search(key);

        assert(result.has_value());
        assert(
            result.value() ==
            static_cast<RecordId>(key * 10));
    }
}

void test_reverse_insertion() {
    BPlusTree tree;

    for (IndexKey key = 100; key >= 10; key -= 10) {
        tree.insert(
            key,
            static_cast<RecordId>(key * 10));
    }

    assert(tree.size() == 10);

    for (IndexKey key = 10; key <= 100; key += 10) {
        const auto result = tree.search(key);

        assert(result.has_value());
        assert(
            result.value() ==
            static_cast<RecordId>(key * 10));
    }
}

void test_missing_key() {
    BPlusTree tree;

    tree.insert(10, 100);
    tree.insert(20, 200);
    tree.insert(30, 300);

    assert(!tree.contains(99));
    assert(!tree.search(99).has_value());
}

void test_duplicate_key() {
    BPlusTree tree;

    tree.insert(10, 100);

    bool exception_thrown = false;

    try {
        tree.insert(10, 999);
    } catch (const std::runtime_error&) {
        exception_thrown = true;
    }

    assert(exception_thrown);
    assert(tree.size() == 1);
    assert(tree.search(10).value() == 100);
}

void test_leaf_split() {
    BPlusTree tree(4, 3);

    tree.insert(10, 100);
    tree.insert(20, 200);
    tree.insert(30, 300);
    tree.insert(40, 400);
    tree.insert(50, 500);

    assert(tree.size() == 5);

    assert(tree.search(10).value() == 100);
    assert(tree.search(20).value() == 200);
    assert(tree.search(30).value() == 300);
    assert(tree.search(40).value() == 400);
    assert(tree.search(50).value() == 500);
}

void test_multiple_leaf_splits() {
    BPlusTree tree(4, 3);

    for (IndexKey key = 10; key <= 200; key += 10) {
        tree.insert(
            key,
            static_cast<RecordId>(key * 10));
    }

    assert(tree.size() == 20);

    for (IndexKey key = 10; key <= 200; key += 10) {
        const auto result = tree.search(key);

        assert(result.has_value());
        assert(
            result.value() ==
            static_cast<RecordId>(key * 10));
    }
}

void test_internal_node_split() {
    BPlusTree tree(4, 3);

    for (IndexKey key = 10; key <= 1000; key += 10) {
        tree.insert(
            key,
            static_cast<RecordId>(key * 10));
    }

    assert(tree.size() == 100);

    for (IndexKey key = 10; key <= 1000; key += 10) {
        const auto result = tree.search(key);

        assert(result.has_value());
        assert(
            result.value() ==
            static_cast<RecordId>(key * 10));
    }

    assert(!tree.contains(9999));
}

void test_constructor_validation() {
    bool leaf_exception = false;

    try {
        BPlusTree tree(1, 3);
    } catch (const std::invalid_argument&) {
        leaf_exception = true;
    }

    assert(leaf_exception);

    bool internal_exception = false;

    try {
        BPlusTree tree(4, 1);
    } catch (const std::invalid_argument&) {
        internal_exception = true;
    }

    assert(internal_exception);
}

}  // namespace

int main() {
    test_empty_tree();
    test_single_insert();
    test_multiple_insertions();
    test_sorted_insertion();
    test_reverse_insertion();
    test_missing_key();
    test_duplicate_key();
    test_leaf_split();
    test_multiple_leaf_splits();
    test_internal_node_split();
    test_constructor_validation();

    std::cout << "All B+ Tree tests passed.\n";

    return 0;
}