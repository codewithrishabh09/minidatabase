#include <cassert>
#include <iostream>
#include <stdexcept>

#include "minidatabase/index/b_plus_tree_metadata.h"

using namespace minidatabase;

namespace {

void test_metadata_serialization() {
    BPlusTreeMetadata metadata{
        10,
        25,
        100
    };

    Page page;

    BPlusTreeMetadataPage::serialize(
        metadata,
        page
    );

    BPlusTreeMetadata restored =
        BPlusTreeMetadataPage::deserialize(
            page
        );

    assert(
        restored.root_page_id
        == metadata.root_page_id
    );

    assert(
        restored.next_node_id
        == metadata.next_node_id
    );

    assert(
        restored.tree_size
        == metadata.tree_size
    );
}

void test_empty_tree_metadata() {
    BPlusTreeMetadata metadata{
        0,
        1,
        0
    };

    Page page;

    BPlusTreeMetadataPage::serialize(
        metadata,
        page
    );

    const auto restored =
        BPlusTreeMetadataPage::deserialize(
            page
        );

    assert(restored.root_page_id == 0);
    assert(restored.next_node_id == 1);
    assert(restored.tree_size == 0);
}

void test_invalid_magic() {
    Page page;

    bool threw = false;

    try {
        (void)BPlusTreeMetadataPage::deserialize(
            page
        );
    } catch (const std::runtime_error&) {
        threw = true;
    }

    assert(threw);
}

} // namespace

int main() {
    test_metadata_serialization();
    test_empty_tree_metadata();
    test_invalid_magic();

    std::cout
        << "All B+ Tree metadata tests passed.\n";

    return 0;
}