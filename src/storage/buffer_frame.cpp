#include "minidatabase/storage/buffer_frame.h"

#include <stdexcept>

namespace minidatabase {

BufferFrame::BufferFrame()
    : page_(),
      occupied_(false),
      page_id_(0),
      pin_count_(0),
      dirty_(false) {}

Page& BufferFrame::page() {
    return page_;
}

const Page& BufferFrame::page() const {
    return page_;
}

bool BufferFrame::is_occupied() const {
    return occupied_;
}

void BufferFrame::set_occupied(bool occupied) {
    occupied_ = occupied;
}

PageId BufferFrame::page_id() const {
    return page_id_;
}

void BufferFrame::set_page_id(PageId page_id) {
    page_id_ = page_id;
}

std::size_t BufferFrame::pin_count() const {
    return pin_count_;
}

void BufferFrame::pin() {
    ++pin_count_;
}

void BufferFrame::unpin() {
    if (pin_count_ == 0) {
        throw std::runtime_error(
            "Cannot unpin buffer frame with zero pin count"
        );
    }

    --pin_count_;
}

bool BufferFrame::is_dirty() const {
    return dirty_;
}

void BufferFrame::set_dirty(bool dirty) {
    dirty_ = dirty;
}

}  // namespace minidatabase