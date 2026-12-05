#include "minidatabase/storage/buffer_manager.h"

#include <limits>
#include <stdexcept>

namespace minidatabase {

BufferManager::BufferManager(
    PageManager& page_manager,
    std::size_t pool_size
)
    : page_manager_(page_manager),
      frames_(),
      page_table_() {

    if (pool_size == 0) {
        throw std::invalid_argument(
            "Buffer pool size must be greater than zero"
        );
    }

    frames_.reserve(pool_size);

    for (std::size_t index = 0;
         index < pool_size;
         ++index) {

        frames_.push_back(
            std::make_unique<BufferFrame>()
        );
    }
}

BufferManager::~BufferManager() {
    try {
        flush_all();
    } catch (...) {
        // Destructors must not throw.
    }
}

Page& BufferManager::fetch_page(PageId page_id) {
    const auto cached =
        page_table_.find(page_id);

    if (cached != page_table_.end()) {
        BufferFrame& frame =
            *frames_[cached->second];

        frame.pin();

        return frame.page();
    }

    const std::size_t frame_index =
        find_free_frame();

    evict_frame(frame_index);

    BufferFrame& frame =
        *frames_[frame_index];

    frame.page() =
        page_manager_.read_page(page_id);

    frame.set_page_id(page_id);
    frame.set_occupied(true);
    frame.set_dirty(false);
    frame.pin();

    page_table_[page_id] = frame_index;

    return frame.page();
}

void BufferManager::unpin_page(
    PageId page_id,
    bool is_dirty
) {
    const auto iterator =
        page_table_.find(page_id);

    if (iterator == page_table_.end()) {
        throw std::runtime_error(
            "Cannot unpin page that is not cached"
        );
    }

    BufferFrame& frame =
        *frames_[iterator->second];

    if (frame.pin_count() == 0) {
        throw std::runtime_error(
            "Cannot unpin page with zero pin count"
        );
    }

    frame.unpin();

    if (is_dirty) {
        frame.set_dirty(true);
    }
}

void BufferManager::flush_page(PageId page_id) {
    const auto iterator =
        page_table_.find(page_id);

    if (iterator == page_table_.end()) {
        throw std::runtime_error(
            "Cannot flush page that is not cached"
        );
    }

    BufferFrame& frame =
        *frames_[iterator->second];

    if (frame.is_dirty()) {
        page_manager_.write_page(frame.page());
        frame.set_dirty(false);
    }
}

void BufferManager::flush_all() {
    for (const auto& frame_ptr : frames_) {
        BufferFrame& frame = *frame_ptr;

        if (!frame.is_occupied()) {
            continue;
        }

        if (frame.is_dirty()) {
            page_manager_.write_page(frame.page());
            frame.set_dirty(false);
        }
    }
}

std::size_t BufferManager::pool_size() const {
    return frames_.size();
}

std::size_t BufferManager::cached_page_count() const {
    return page_table_.size();
}

std::size_t BufferManager::find_free_frame() const {
    for (std::size_t index = 0;
         index < frames_.size();
         ++index) {

        const BufferFrame& frame =
            *frames_[index];

        if (!frame.is_occupied()) {
            return index;
        }
    }

    for (std::size_t index = 0;
         index < frames_.size();
         ++index) {

        const BufferFrame& frame =
            *frames_[index];

        if (frame.pin_count() == 0) {
            return index;
        }
    }

    throw std::runtime_error(
        "No available buffer frame for eviction"
    );
}

void BufferManager::evict_frame(
    std::size_t frame_index
) {
    BufferFrame& frame =
        *frames_[frame_index];

    if (!frame.is_occupied()) {
        return;
    }

    if (frame.pin_count() != 0) {
        throw std::runtime_error(
            "Cannot evict a pinned page"
        );
    }

    if (frame.is_dirty()) {
        page_manager_.write_page(frame.page());
        frame.set_dirty(false);
    }

    page_table_.erase(frame.page_id());

    frame.set_occupied(false);
}

}  // namespace minidatabase