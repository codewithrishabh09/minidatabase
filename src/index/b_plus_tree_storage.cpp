#include "minidatabase/index/b_plus_tree_storage.h"

#include <stdexcept>

#include "minidatabase/index/b_plus_tree_page.h"

namespace minidatabase {

BPlusTreeStorage::BPlusTreeStorage(
    BufferManager& buffer_manager
)
    : buffer_manager_(buffer_manager) {
}

void BPlusTreeStorage::write_node(
    const BPlusTreeNode& node
) {
    Page& page =
        buffer_manager_.fetch_page(node.page_id());

    BPlusTreePage::serialize(node, page);

    buffer_manager_.unpin_page(
        node.page_id(),
        true
    );
}

BPlusTreeNode BPlusTreeStorage::read_node(
    NodePageId page_id
) {
    Page& page =
        buffer_manager_.fetch_page(page_id);

    try {
        BPlusTreeNode node =
            BPlusTreePage::deserialize(page);

        buffer_manager_.unpin_page(
            page_id,
            false
        );

        return node;
    } catch (...) {
        buffer_manager_.unpin_page(
            page_id,
            false
        );

        throw;
    }
}

void BPlusTreeStorage::flush_node(
    NodePageId page_id
) {
    buffer_manager_.flush_page(page_id);
}

void BPlusTreeStorage::flush_all() {
    buffer_manager_.flush_all();
}

} // namespace minidatabase