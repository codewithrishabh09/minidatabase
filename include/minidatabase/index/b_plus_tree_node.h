#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "minidatabase/index/index_key.h"
#include "minidatabase/storage/record.h"

namespace minidatabase {

using NodePageId = std::uint32_t;

enum class BPlusTreeNodeType {
    INTERNAL,
    LEAF
};

class BPlusTreeNode {
public:
    explicit BPlusTreeNode(BPlusTreeNodeType type);

    BPlusTreeNodeType type() const;

    bool is_leaf() const;

    NodePageId page_id() const;
    void set_page_id(NodePageId page_id);

    const std::vector<IndexKey>& keys() const;
    std::vector<IndexKey>& keys();

    const std::vector<NodePageId>& children() const;
    std::vector<NodePageId>& children();

    const std::vector<RecordId>& record_ids() const;
    std::vector<RecordId>& record_ids();

    NodePageId next_leaf() const;
    void set_next_leaf(NodePageId page_id);

    NodePageId previous_leaf() const;
    void set_previous_leaf(NodePageId page_id);

    std::size_t key_count() const;

private:
    BPlusTreeNodeType type_;

    NodePageId page_id_;

    std::vector<IndexKey> keys_;

    // Used by internal nodes.
    std::vector<NodePageId> children_;

    // Used by leaf nodes.
    std::vector<RecordId> record_ids_;

    // Used to connect leaf nodes.
    NodePageId next_leaf_;
    NodePageId previous_leaf_;
};

}  // namespace minidatabase