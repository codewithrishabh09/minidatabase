#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <unordered_map>

#include "minidatabase/index/b_plus_tree_node.h"

namespace minidatabase {

class BPlusTree {
public:
    explicit BPlusTree(
        std::size_t leaf_capacity = 4,
        std::size_t internal_capacity = 4);

    void insert(IndexKey key, RecordId record_id);

    std::optional<RecordId> search(IndexKey key) const;

    bool contains(IndexKey key) const;

    bool empty() const;

    std::size_t size() const;

private:
    BPlusTreeNode* create_node(BPlusTreeNodeType type);

    BPlusTreeNode* find_leaf(IndexKey key);
    const BPlusTreeNode* find_leaf(IndexKey key) const;

    void split_leaf(BPlusTreeNode* leaf);

    void insert_into_parent(
        BPlusTreeNode* left,
        IndexKey separator,
        BPlusTreeNode* right);

    void split_internal(BPlusTreeNode* node);

    NodePageId find_parent_page_id(NodePageId child_page_id) const;

    std::size_t leaf_capacity_;
    std::size_t internal_capacity_;

    NodePageId next_node_id_;
    NodePageId root_page_id_;

    std::unordered_map<
        NodePageId,
        std::unique_ptr<BPlusTreeNode>>
        nodes_;

    std::size_t size_;
};

}  // namespace minidatabase