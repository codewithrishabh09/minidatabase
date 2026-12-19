#pragma once

#include <cstddef>
#include <cstdint>

#include "minidatabase/storage/page.h"

namespace minidatabase {

struct BPlusTreeMetadata {
    NodePageId root_page_id;
    NodePageId next_node_id;
    std::uint64_t tree_size;
};

class BPlusTreeMetadataPage {
public:
    static constexpr std::uint32_t MAGIC = 0x4250544D;
    static constexpr std::uint16_t VERSION = 1;

    static void serialize(
        const BPlusTreeMetadata& metadata,
        Page& page
    );

    static BPlusTreeMetadata deserialize(
        const Page& page
    );
};

} // namespace minidatabase