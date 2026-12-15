#pragma once

#include <cstddef>
#include <cstdint>

#include "minidatabase/index/b_plus_tree_node.h"
#include "minidatabase/storage/page.h"

namespace minidatabase {

class BPlusTreePage {
public:
    static constexpr std::uint32_t MAGIC = 0x42505431;
    static constexpr std::uint16_t VERSION = 1;

    static void serialize(
        const BPlusTreeNode& node,
        Page& page
    );

    static BPlusTreeNode deserialize(
        const Page& page
    );

    static std::size_t serialized_size(
        const BPlusTreeNode& node
    );

private:
    static constexpr std::size_t MAGIC_OFFSET = 0;
    static constexpr std::size_t VERSION_OFFSET = 4;
    static constexpr std::size_t NODE_TYPE_OFFSET = 6;
    static constexpr std::size_t PAGE_ID_OFFSET = 8;
    static constexpr std::size_t KEY_COUNT_OFFSET = 12;
    static constexpr std::size_t NEXT_LEAF_OFFSET = 16;
    static constexpr std::size_t PREVIOUS_LEAF_OFFSET = 20;
    static constexpr std::size_t DATA_OFFSET = 24;
};

} // namespace minidatabase