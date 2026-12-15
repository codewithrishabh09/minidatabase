#include <cassert>
#include <iostream>
#include <stdexcept>

#include "minidatabase/index/b_plus_tree_page.h"

using namespace minidatabase;

namespace {

void test_leaf_serialization() {
    BPlusTreeNode node(BPlusTreeNodeType::LEAF);

    node.set_page_id(10);
    node.set_next_leaf(20);
    node.set_previous_leaf(5);

    node.keys() = {10, 20, 30};
    node.record_ids() = {100, 200, 300};

    Page page;

    BPlusTreePage::serialize(node, page);

    BPlusTreeNode restored =
        BPlusTreePage::deserialize(page);

    assert(restored.is_leaf());
    assert(restored.page_id() == 10);
    assert(restored.next_leaf() == 20);
    assert(restored.previous_leaf() == 5);
    assert(restored.keys() == node.keys());
    assert(restored.record_ids() == node.record_ids());
}

void test_internal_serialization() {
    BPlusTreeNode node(BPlusTreeNodeType::INTERNAL);

    node.set_page_id(50);

    node.keys() = {20, 40, 60};
    node.children() = {10, 20, 30, 40};

    Page page;

    BPlusTreePage::serialize(node, page);

    BPlusTreeNode restored =
        BPlusTreePage::deserialize(page);

    assert(!restored.is_leaf());
    assert(restored.page_id() == 50);
    assert(restored.keys() == node.keys());
    assert(restored.children() == node.children());
}

void test_empty_leaf() {
    BPlusTreeNode node(BPlusTreeNodeType::LEAF);

    node.set_page_id(1);

    Page page;

    BPlusTreePage::serialize(node, page);

    BPlusTreeNode restored =
        BPlusTreePage::deserialize(page);

    assert(restored.is_leaf());
    assert(restored.page_id() == 1);
    assert(restored.keys().empty());
    assert(restored.record_ids().empty());
}

void test_serialized_size() {
    BPlusTreeNode node(BPlusTreeNodeType::LEAF);

    node.keys() = {1, 2, 3, 4};
    node.record_ids() = {10, 20, 30, 40};

    const std::size_t expected =
        24 +
        (4 * sizeof(IndexKey)) +
        (4 * sizeof(RecordId));

    assert(
        BPlusTreePage::serialized_size(node)
        == expected
    );
}

void test_invalid_magic() {
    Page page;

    bool threw = false;

    try {
        (void)BPlusTreePage::deserialize(page);
    } catch (const std::runtime_error&) {
        threw = true;
    }

    assert(threw);
}

void test_page_size() {
    BPlusTreeNode node(BPlusTreeNodeType::LEAF);

    for (int i = 0; i < 100; ++i) {
        node.keys().push_back(i);
        node.record_ids().push_back(
            static_cast<RecordId>(i + 1000)
        );
    }

    Page page;

    BPlusTreePage::serialize(node, page);

    assert(page.data().size() == PAGE_SIZE);

    BPlusTreeNode restored =
        BPlusTreePage::deserialize(page);

    assert(restored.keys() == node.keys());
    assert(restored.record_ids() == node.record_ids());
}

} // namespace

int main() {
    test_leaf_serialization();
    test_internal_serialization();
    test_empty_leaf();
    test_serialized_size();
    test_invalid_magic();
    test_page_size();

    std::cout
        << "All B+ Tree page tests passed.\n";

    return 0;
}