#include <cassert>
#include <filesystem>
#include <iostream>

#include "minidatabase/index/b_plus_tree_storage.h"
#include "minidatabase/storage/buffer_manager.h"
#include "minidatabase/storage/page_manager.h"

using namespace minidatabase;

namespace {

const std::filesystem::path TEST_DATABASE =
    "data/b_plus_tree_storage_test.db";

void cleanup_database() {
    std::error_code error;

    std::filesystem::remove(
        TEST_DATABASE,
        error
    );
}

void test_write_and_read_leaf() {
    cleanup_database();

    PageManager page_manager(TEST_DATABASE);

    BufferManager buffer_manager(
        page_manager,
        2
    );

    BPlusTreeStorage storage(buffer_manager);

    BPlusTreeNode node(
        BPlusTreeNodeType::LEAF
    );

    node.set_page_id(0);
    node.set_next_leaf(1);
    node.set_previous_leaf(0);

    node.keys() = {
        10,
        20,
        30
    };

    node.record_ids() = {
        100,
        200,
        300
    };

    storage.write_node(node);
    storage.flush_all();

    BPlusTreeNode restored =
        storage.read_node(0);

    assert(restored.is_leaf());
    assert(restored.page_id() == 0);
    assert(restored.next_leaf() == 1);
    assert(restored.previous_leaf() == 0);
    assert(restored.keys() == node.keys());
    assert(
        restored.record_ids()
        == node.record_ids()
    );
}

void test_write_and_read_internal() {
    cleanup_database();

    PageManager page_manager(TEST_DATABASE);

    BufferManager buffer_manager(
        page_manager,
        3
    );

    BPlusTreeStorage storage(buffer_manager);

    BPlusTreeNode node(
        BPlusTreeNodeType::INTERNAL
    );

    node.set_page_id(2);

    node.keys() = {
        20,
        40,
        60
    };

    node.children() = {
        0,
        1,
        2,
        3
    };

    storage.write_node(node);
    storage.flush_all();

    BPlusTreeNode restored =
        storage.read_node(2);

    assert(!restored.is_leaf());
    assert(restored.page_id() == 2);
    assert(restored.keys() == node.keys());
    assert(
        restored.children()
        == node.children()
    );
}

void test_persistence_after_buffer_flush() {
    cleanup_database();

    {
        PageManager page_manager(
            TEST_DATABASE
        );

        BufferManager buffer_manager(
            page_manager,
            2
        );

        BPlusTreeStorage storage(
            buffer_manager
        );

        BPlusTreeNode node(
            BPlusTreeNodeType::LEAF
        );

        node.set_page_id(5);

        node.keys() = {
            11,
            22,
            33
        };

        node.record_ids() = {
            111,
            222,
            333
        };

        storage.write_node(node);
        storage.flush_all();
    }

    {
        PageManager page_manager(
            TEST_DATABASE
        );

        BufferManager buffer_manager(
            page_manager,
            2
        );

        BPlusTreeStorage storage(
            buffer_manager
        );

        BPlusTreeNode restored =
            storage.read_node(5);

        assert(restored.is_leaf());

        assert(
            restored.keys()
            == std::vector<IndexKey>{
                11,
                22,
                33
            }
        );

        assert(
            restored.record_ids()
            == std::vector<RecordId>{
                111,
                222,
                333
            }
        );
    }
}

void test_multiple_nodes() {
    cleanup_database();

    PageManager page_manager(TEST_DATABASE);

    BufferManager buffer_manager(
        page_manager,
        3
    );

    BPlusTreeStorage storage(buffer_manager);

    BPlusTreeNode first(
        BPlusTreeNodeType::LEAF
    );

    first.set_page_id(0);
    first.keys() = {10, 20};
    first.record_ids() = {100, 200};

    BPlusTreeNode second(
        BPlusTreeNodeType::LEAF
    );

    second.set_page_id(1);
    second.keys() = {30, 40};
    second.record_ids() = {300, 400};

    storage.write_node(first);
    storage.write_node(second);

    storage.flush_all();

    BPlusTreeNode first_restored =
        storage.read_node(0);

    BPlusTreeNode second_restored =
        storage.read_node(1);

    assert(
        first_restored.keys()
        == first.keys()
    );

    assert(
        first_restored.record_ids()
        == first.record_ids()
    );

    assert(
        second_restored.keys()
        == second.keys()
    );

    assert(
        second_restored.record_ids()
        == second.record_ids()
    );
}

} // namespace

int main() {
    test_write_and_read_leaf();
    test_write_and_read_internal();
    test_persistence_after_buffer_flush();
    test_multiple_nodes();

    std::cout
        << "All B+ Tree storage tests passed.\n";

    cleanup_database();

    return 0;
}