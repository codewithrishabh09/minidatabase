#include "minidatabase/index/b_plus_tree.h"

#include <algorithm>
#include <stdexcept>

namespace minidatabase {

BPlusTree::BPlusTree(std::size_t leaf_capacity)
    : leaf_capacity_(leaf_capacity),
      root_(nullptr),
      size_(0) {
    if (leaf_capacity_ == 0) {
        throw std::invalid_argument(
            "B+ Tree leaf capacity must be greater than zero");
    }
}

void BPlusTree::insert(IndexKey key, RecordId record_id) {
    if (!root_) {
        root_ = std::make_unique<BPlusTreeNode>(
            BPlusTreeNodeType::LEAF);

        root_->keys().push_back(key);
        root_->record_ids().push_back(record_id);

        ++size_;
        return;
    }

    BPlusTreeNode* leaf = find_leaf(key);

    auto key_iterator = std::lower_bound(
        leaf->keys().begin(),
        leaf->keys().end(),
        key);

    const std::size_t position =
        static_cast<std::size_t>(
            key_iterator - leaf->keys().begin());

    if (key_iterator != leaf->keys().end() &&
        *key_iterator == key) {
        throw std::runtime_error(
            "Duplicate B+ Tree key is not allowed");
    }

    leaf->keys().insert(
        key_iterator,
        key);

    leaf->record_ids().insert(
        leaf->record_ids().begin() +
            static_cast<std::ptrdiff_t>(position),
        record_id);

    ++size_;
}

std::optional<RecordId> BPlusTree::search(IndexKey key) const {
    const BPlusTreeNode* leaf = find_leaf(key);

    if (!leaf) {
        return std::nullopt;
    }

    const auto key_iterator = std::lower_bound(
        leaf->keys().begin(),
        leaf->keys().end(),
        key);

    if (key_iterator == leaf->keys().end() ||
        *key_iterator != key) {
        return std::nullopt;
    }

    const std::size_t position =
        static_cast<std::size_t>(
            key_iterator - leaf->keys().begin());

    return leaf->record_ids().at(position);
}

bool BPlusTree::contains(IndexKey key) const {
    return search(key).has_value();
}

bool BPlusTree::empty() const {
    return size_ == 0;
}

std::size_t BPlusTree::size() const {
    return size_;
}

BPlusTreeNode* BPlusTree::find_leaf(IndexKey key) {
    if (!root_) {
        return nullptr;
    }

    BPlusTreeNode* current = root_.get();

    while (!current->is_leaf()) {
        const auto iterator = std::upper_bound(
            current->keys().begin(),
            current->keys().end(),
            key);

        const std::size_t child_index =
            static_cast<std::size_t>(
                iterator - current->keys().begin());

        if (child_index >= current->children().size()) {
            throw std::runtime_error(
                "B+ Tree internal node has invalid child index");
        }

        // Internal-node child page IDs are not yet materialized
        // into separate node objects in this in-memory stage.
        throw std::runtime_error(
            "Internal B+ Tree traversal is not implemented yet");
    }

    return current;
}

const BPlusTreeNode* BPlusTree::find_leaf(IndexKey key) const {
    if (!root_) {
        return nullptr;
    }

    const BPlusTreeNode* current = root_.get();

    while (!current->is_leaf()) {
        const auto iterator = std::upper_bound(
            current->keys().begin(),
            current->keys().end(),
            key);

        const std::size_t child_index =
            static_cast<std::size_t>(
                iterator - current->keys().begin());

        if (child_index >= current->children().size()) {
            throw std::runtime_error(
                "B+ Tree internal node has invalid child index");
        }

        throw std::runtime_error(
            "Internal B+ Tree traversal is not implemented yet");
    }

    return current;
}

}  // namespace minidatabase