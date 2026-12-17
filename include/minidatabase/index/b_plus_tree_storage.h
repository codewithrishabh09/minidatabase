#pragma once

#include <cstddef>

#include "minidatabase/index/b_plus_tree_node.h"
#include "minidatabase/storage/buffer_manager.h"

namespace minidatabase {

class BPlusTreeStorage {
public:
    explicit BPlusTreeStorage(BufferManager& buffer_manager);

    void write_node(const BPlusTreeNode& node);

    BPlusTreeNode read_node(
        NodePageId page_id
    );

    void flush_node(
        NodePageId page_id
    );

    void flush_all();

private:
    BufferManager& buffer_manager_;
};

} // namespace minidatabase