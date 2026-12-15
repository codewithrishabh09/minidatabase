#include "minidatabase/index/b_plus_tree_page.h"

#include <cstring>
#include <stdexcept>
#include <string>

namespace minidatabase {

namespace {

template <typename T>
void write_value(
    Page& page,
    std::size_t offset,
    T value
) {
    if (offset + sizeof(T) > PAGE_SIZE) {
        throw std::runtime_error(
            "B+ Tree page serialization exceeds page size"
        );
    }

    std::memcpy(
        page.data().data() + offset,
        &value,
        sizeof(T)
    );
}

template <typename T>
T read_value(
    const Page& page,
    std::size_t offset
) {
    if (offset + sizeof(T) > PAGE_SIZE) {
        throw std::runtime_error(
            "B+ Tree page deserialization exceeds page size"
        );
    }

    T value{};

    std::memcpy(
        &value,
        page.data().data() + offset,
        sizeof(T)
    );

    return value;
}

} // namespace

std::size_t BPlusTreePage::serialized_size(
    const BPlusTreeNode& node
) {
    std::size_t size = DATA_OFFSET;

    size += node.keys().size() * sizeof(IndexKey);

    if (node.is_leaf()) {
        size += node.record_ids().size() * sizeof(RecordId);
    } else {
        size += node.children().size() * sizeof(NodePageId);
    }

    return size;
}

void BPlusTreePage::serialize(
    const BPlusTreeNode& node,
    Page& page
) {
    if (serialized_size(node) > PAGE_SIZE) {
        throw std::runtime_error(
            "B+ Tree node does not fit inside a page"
        );
    }

    page = Page();
    page.set_id(node.page_id());

    write_value<std::uint32_t>(
        page,
        MAGIC_OFFSET,
        MAGIC
    );

    write_value<std::uint16_t>(
        page,
        VERSION_OFFSET,
        VERSION
    );

    const std::uint16_t node_type =
        node.is_leaf()
            ? 1
            : 2;

    write_value<std::uint16_t>(
        page,
        NODE_TYPE_OFFSET,
        node_type
    );

    write_value<std::uint32_t>(
        page,
        PAGE_ID_OFFSET,
        node.page_id()
    );

    write_value<std::uint32_t>(
        page,
        KEY_COUNT_OFFSET,
        static_cast<std::uint32_t>(
            node.keys().size()
        )
    );

    write_value<std::uint32_t>(
        page,
        NEXT_LEAF_OFFSET,
        node.next_leaf()
    );

    write_value<std::uint32_t>(
        page,
        PREVIOUS_LEAF_OFFSET,
        node.previous_leaf()
    );

    std::size_t offset = DATA_OFFSET;

    for (IndexKey key : node.keys()) {
        write_value<IndexKey>(
            page,
            offset,
            key
        );

        offset += sizeof(IndexKey);
    }

    if (node.is_leaf()) {
        for (RecordId record_id : node.record_ids()) {
            write_value<RecordId>(
                page,
                offset,
                record_id
            );

            offset += sizeof(RecordId);
        }
    } else {
        for (NodePageId child : node.children()) {
            write_value<NodePageId>(
                page,
                offset,
                child
            );

            offset += sizeof(NodePageId);
        }
    }

    page.set_dirty(true);
}

BPlusTreeNode BPlusTreePage::deserialize(
    const Page& page
) {
    const std::uint32_t magic =
        read_value<std::uint32_t>(
            page,
            MAGIC_OFFSET
        );

    if (magic != MAGIC) {
        throw std::runtime_error(
            "Invalid B+ Tree page magic"
        );
    }

    const std::uint16_t version =
        read_value<std::uint16_t>(
            page,
            VERSION_OFFSET
        );

    if (version != VERSION) {
        throw std::runtime_error(
            "Unsupported B+ Tree page version"
        );
    }

    const std::uint16_t node_type =
        read_value<std::uint16_t>(
            page,
            NODE_TYPE_OFFSET
        );

    BPlusTreeNodeType type;

    if (node_type == 1) {
        type = BPlusTreeNodeType::LEAF;
    } else if (node_type == 2) {
        type = BPlusTreeNodeType::INTERNAL;
    } else {
        throw std::runtime_error(
            "Invalid B+ Tree node type"
        );
    }

    const NodePageId page_id =
        read_value<std::uint32_t>(
            page,
            PAGE_ID_OFFSET
        );

    const std::uint32_t key_count =
        read_value<std::uint32_t>(
            page,
            KEY_COUNT_OFFSET
        );

    const NodePageId next_leaf =
        read_value<std::uint32_t>(
            page,
            NEXT_LEAF_OFFSET
        );

    const NodePageId previous_leaf =
        read_value<std::uint32_t>(
            page,
            PREVIOUS_LEAF_OFFSET
        );

    BPlusTreeNode node(type);

    node.set_page_id(page_id);
    node.set_next_leaf(next_leaf);
    node.set_previous_leaf(previous_leaf);

    std::size_t offset = DATA_OFFSET;

    for (std::uint32_t i = 0; i < key_count; ++i) {
        if (offset + sizeof(IndexKey) > PAGE_SIZE) {
            throw std::runtime_error(
                "Corrupted B+ Tree page: invalid key count"
            );
        }

        const IndexKey key =
            read_value<IndexKey>(
                page,
                offset
            );

        node.keys().push_back(key);

        offset += sizeof(IndexKey);
    }

    if (node.is_leaf()) {
        for (std::uint32_t i = 0; i < key_count; ++i) {
            if (offset + sizeof(RecordId) > PAGE_SIZE) {
                throw std::runtime_error(
                    "Corrupted B+ Tree page: invalid record count"
                );
            }

            const RecordId record_id =
                read_value<RecordId>(
                    page,
                    offset
                );

            node.record_ids().push_back(record_id);

            offset += sizeof(RecordId);
        }
    } else {
        const std::size_t child_count =
            static_cast<std::size_t>(key_count) + 1;

        for (std::size_t i = 0; i < child_count; ++i) {
            if (offset + sizeof(NodePageId) > PAGE_SIZE) {
                throw std::runtime_error(
                    "Corrupted B+ Tree page: invalid child count"
                );
            }

            const NodePageId child =
                read_value<NodePageId>(
                    page,
                    offset
                );

            node.children().push_back(child);

            offset += sizeof(NodePageId);
        }
    }

    return node;
}

} // namespace minidatabase