#include "minidatabase/index/b_plus_tree_node.h"

namespace minidatabase {

BPlusTreeNode::BPlusTreeNode(BPlusTreeNodeType type)
    : type_(type),
      page_id_(0),
      keys_(),
      children_(),
      record_ids_(),
      next_leaf_(0),
      previous_leaf_(0) {}

BPlusTreeNodeType BPlusTreeNode::type() const {
    return type_;
}

bool BPlusTreeNode::is_leaf() const {
    return type_ == BPlusTreeNodeType::LEAF;
}

NodePageId BPlusTreeNode::page_id() const {
    return page_id_;
}

void BPlusTreeNode::set_page_id(NodePageId page_id) {
    page_id_ = page_id;
}

const std::vector<IndexKey>& BPlusTreeNode::keys() const {
    return keys_;
}

std::vector<IndexKey>& BPlusTreeNode::keys() {
    return keys_;
}

const std::vector<NodePageId>& BPlusTreeNode::children() const {
    return children_;
}

std::vector<NodePageId>& BPlusTreeNode::children() {
    return children_;
}

const std::vector<RecordId>& BPlusTreeNode::record_ids() const {
    return record_ids_;
}

std::vector<RecordId>& BPlusTreeNode::record_ids() {
    return record_ids_;
}

NodePageId BPlusTreeNode::next_leaf() const {
    return next_leaf_;
}

void BPlusTreeNode::set_next_leaf(NodePageId page_id) {
    next_leaf_ = page_id;
}

NodePageId BPlusTreeNode::previous_leaf() const {
    return previous_leaf_;
}

void BPlusTreeNode::set_previous_leaf(NodePageId page_id) {
    previous_leaf_ = page_id;
}

std::size_t BPlusTreeNode::key_count() const {
    return keys_.size();
}

}  // namespace minidatabase