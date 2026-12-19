#include "minidatabase/index/b_plus_tree_metadata.h"

#include <cstring>
#include <stdexcept>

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
            "B+ Tree metadata exceeds page size"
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
            "B+ Tree metadata exceeds page size"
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

void BPlusTreeMetadataPage::serialize(
    const BPlusTreeMetadata& metadata,
    Page& page
) {
    page = Page();

    constexpr std::size_t MAGIC_OFFSET = 0;
    constexpr std::size_t VERSION_OFFSET = 4;
    constexpr std::size_t ROOT_PAGE_ID_OFFSET = 8;
    constexpr std::size_t NEXT_NODE_ID_OFFSET = 12;
    constexpr std::size_t TREE_SIZE_OFFSET = 16;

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

    write_value<NodePageId>(
        page,
        ROOT_PAGE_ID_OFFSET,
        metadata.root_page_id
    );

    write_value<NodePageId>(
        page,
        NEXT_NODE_ID_OFFSET,
        metadata.next_node_id
    );

    write_value<std::uint64_t>(
        page,
        TREE_SIZE_OFFSET,
        metadata.tree_size
    );

    page.set_dirty(true);
}

BPlusTreeMetadata
BPlusTreeMetadataPage::deserialize(
    const Page& page
) {
    constexpr std::size_t MAGIC_OFFSET = 0;
    constexpr std::size_t VERSION_OFFSET = 4;
    constexpr std::size_t ROOT_PAGE_ID_OFFSET = 8;
    constexpr std::size_t NEXT_NODE_ID_OFFSET = 12;
    constexpr std::size_t TREE_SIZE_OFFSET = 16;

    const auto magic =
        read_value<std::uint32_t>(
            page,
            MAGIC_OFFSET
        );

    if (magic != MAGIC) {
        throw std::runtime_error(
            "Invalid B+ Tree metadata magic"
        );
    }

    const auto version =
        read_value<std::uint16_t>(
            page,
            VERSION_OFFSET
        );

    if (version != VERSION) {
        throw std::runtime_error(
            "Unsupported B+ Tree metadata version"
        );
    }

    BPlusTreeMetadata metadata{};

    metadata.root_page_id =
        read_value<NodePageId>(
            page,
            ROOT_PAGE_ID_OFFSET
        );

    metadata.next_node_id =
        read_value<NodePageId>(
            page,
            NEXT_NODE_ID_OFFSET
        );

    metadata.tree_size =
        read_value<std::uint64_t>(
            page,
            TREE_SIZE_OFFSET
        );

    return metadata;
}

} // namespace minidatabase