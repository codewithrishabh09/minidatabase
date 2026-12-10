#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <vector>

#include "minidatabase/index/b_plus_tree_node.h"

namespace minidatabase {

class BPlusTree {
public:
    explicit BPlusTree(std::size_t leaf_capacity = 4);

    void insert(IndexKey key, RecordId record_id);

    std::optional<RecordId> search(IndexKey key) const;

    bool contains(IndexKey key) const;

    bool empty() const;

    std::size_t size() const;

private:
    BPlusTreeNode* find_leaf(IndexKey key);
    const BPlusTreeNode* find_leaf(IndexKey key) const;

    std::size_t leaf_capacity_;
    std::unique_ptr<BPlusTreeNode> root_;
    std::size_t size_;
};

}  // namespace minidatabase