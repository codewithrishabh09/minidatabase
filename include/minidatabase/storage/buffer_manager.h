#pragma once

#include <cstddef>
#include <memory>
#include <unordered_map>
#include <vector>

#include "minidatabase/storage/buffer_frame.h"
#include "minidatabase/storage/page_manager.h"

namespace minidatabase {

class BufferManager {
public:
    BufferManager(
        PageManager& page_manager,
        std::size_t pool_size
    );

    ~BufferManager();

    BufferManager(const BufferManager&) = delete;
    BufferManager& operator=(const BufferManager&) = delete;

    Page& fetch_page(PageId page_id);

    void unpin_page(
        PageId page_id,
        bool is_dirty
    );

    void flush_page(PageId page_id);
    void flush_all();

    std::size_t pool_size() const;
    std::size_t cached_page_count() const;

private:
    std::size_t find_free_frame() const;
    void evict_frame(std::size_t frame_index);

    PageManager& page_manager_;
    std::vector<std::unique_ptr<BufferFrame>> frames_;
    std::unordered_map<PageId, std::size_t> page_table_;
};

}  // namespace minidatabase