#include "minidatabase/index/b_plus_tree.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace minidatabase {

BPlusTree::BPlusTree(
    std::size_t leaf_capacity,
    std::size_t internal_capacity)
    : leaf_capacity_(leaf_capacity),
      internal_capacity_(internal_capacity),
      next_node_id_(1),
      root_page_id_(0),
      nodes_(),
      size_(0) {
    if (leaf_capacity_ < 2) {
        throw std::invalid_argument(
            "B+ Tree leaf capacity must be at least 2");
    }

    if (internal_capacity_ < 2) {
        throw std::invalid_argument(
            "B+ Tree internal capacity must be at least 2");
    }
}

BPlusTreeNode* BPlusTree::create_node(
    BPlusTreeNodeType type) {
    const NodePageId node_id = next_node_id_++;

    auto node = std::make_unique<BPlusTreeNode>(type);
    node->set_page_id(node_id);

    BPlusTreeNode* node_ptr = node.get();

    nodes_.emplace(node_id, std::move(node));

    return node_ptr;
}

void BPlusTree::insert(
    IndexKey key,
    RecordId record_id) {
    if (root_page_id_ == 0) {
        BPlusTreeNode* root =
            create_node(BPlusTreeNodeType::LEAF);

        root_page_id_ = root->page_id();

        root->keys().push_back(key);
        root->record_ids().push_back(record_id);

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

    if (leaf->key_count() > leaf_capacity_) {
        split_leaf(leaf);
    }
}

std::optional<RecordId> BPlusTree::search(
    IndexKey key) const {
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
    if (root_page_id_ == 0) {
        return nullptr;
    }

    BPlusTreeNode* current =
        nodes_.at(root_page_id_).get();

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

        const NodePageId child_page_id =
            current->children().at(child_index);

        current = nodes_.at(child_page_id).get();
    }

    return current;
}

const BPlusTreeNode* BPlusTree::find_leaf(
    IndexKey key) const {
    if (root_page_id_ == 0) {
        return nullptr;
    }

    const BPlusTreeNode* current =
        nodes_.at(root_page_id_).get();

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

        const NodePageId child_page_id =
            current->children().at(child_index);

        current = nodes_.at(child_page_id).get();
    }

    return current;
}

void BPlusTree::split_leaf(
    BPlusTreeNode* leaf) {
    BPlusTreeNode* right_leaf =
        create_node(BPlusTreeNodeType::LEAF);

    const std::size_t split_position =
        leaf->key_count() / 2;

    right_leaf->keys().assign(
        leaf->keys().begin() +
            static_cast<std::ptrdiff_t>(split_position),
        leaf->keys().end());

    right_leaf->record_ids().assign(
        leaf->record_ids().begin() +
            static_cast<std::ptrdiff_t>(split_position),
        leaf->record_ids().end());

    leaf->keys().erase(
        leaf->keys().begin() +
            static_cast<std::ptrdiff_t>(split_position),
        leaf->keys().end());

    leaf->record_ids().erase(
        leaf->record_ids().begin() +
            static_cast<std::ptrdiff_t>(split_position),
        leaf->record_ids().end());

    right_leaf->set_next_leaf(
        leaf->next_leaf());

    right_leaf->set_previous_leaf(
        leaf->page_id());

    if (leaf->next_leaf() != 0) {
        BPlusTreeNode* old_next =
            nodes_.at(leaf->next_leaf()).get();

        old_next->set_previous_leaf(
            right_leaf->page_id());
    }

    leaf->set_next_leaf(
        right_leaf->page_id());

    const IndexKey separator =
        right_leaf->keys().front();

    insert_into_parent(
        leaf,
        separator,
        right_leaf);
}

void BPlusTree::insert_into_parent(
    BPlusTreeNode* left,
    IndexKey separator,
    BPlusTreeNode* right) {
    if (left->page_id() == root_page_id_) {
        BPlusTreeNode* new_root =
            create_node(BPlusTreeNodeType::INTERNAL);

        new_root->keys().push_back(separator);

        new_root->children().push_back(
            left->page_id());

        new_root->children().push_back(
            right->page_id());

        root_page_id_ = new_root->page_id();

        return;
    }

    const NodePageId parent_page_id =
        find_parent_page_id(left->page_id());

    if (parent_page_id == 0) {
        throw std::runtime_error(
            "B+ Tree parent node could not be found");
    }

    BPlusTreeNode* parent =
        nodes_.at(parent_page_id).get();

    auto key_iterator = std::upper_bound(
        parent->keys().begin(),
        parent->keys().end(),
        separator);

    const std::size_t key_position =
        static_cast<std::size_t>(
            key_iterator - parent->keys().begin());

    parent->keys().insert(
        key_iterator,
        separator);

    parent->children().insert(
        parent->children().begin() +
            static_cast<std::ptrdiff_t>(
                key_position + 1),
        right->page_id());

    if (parent->keys().size() > internal_capacity_) {
        split_internal(parent);
    }
}

void BPlusTree::split_internal(
    BPlusTreeNode* node) {
    const std::size_t middle =
        node->keys().size() / 2;

    const IndexKey separator =
        node->keys().at(middle);

    BPlusTreeNode* right =
        create_node(BPlusTreeNodeType::INTERNAL);

    right->keys().assign(
        node->keys().begin() +
            static_cast<std::ptrdiff_t>(middle + 1),
        node->keys().end());

    right->children().assign(
        node->children().begin() +
            static_cast<std::ptrdiff_t>(middle + 1),
        node->children().end());

    node->keys().erase(
        node->keys().begin() +
            static_cast<std::ptrdiff_t>(middle),
        node->keys().end());

    node->children().erase(
        node->children().begin() +
            static_cast<std::ptrdiff_t>(middle + 1),
        node->children().end());

    insert_into_parent(
        node,
        separator,
        right);
}

NodePageId BPlusTree::find_parent_page_id(
    NodePageId child_page_id) const {
    for (const auto& [page_id, node_ptr] : nodes_) {
        const BPlusTreeNode& node = *node_ptr;

        if (node.is_leaf()) {
            continue;
        }

        const auto& children = node.children();

        const auto iterator = std::find(
            children.begin(),
            children.end(),
            child_page_id);

        if (iterator != children.end()) {
            return page_id;
        }
    }

    return 0;
}

}  // namespace minidatabase