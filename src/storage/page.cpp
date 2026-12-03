#include "minidatabase/storage/page.h"

namespace minidatabase {

Page::Page()
    : id_(0),
      dirty_(false),
      data_{} {}

PageId Page::id() const {
    return id_;
}

void Page::set_id(PageId id) {
    id_ = id;
}

std::array<std::byte, PAGE_SIZE>& Page::data() {
    return data_;
}

const std::array<std::byte, PAGE_SIZE>& Page::data() const {
    return data_;
}

bool Page::is_dirty() const {
    return dirty_;
}

void Page::set_dirty(bool dirty) {
    dirty_ = dirty;
}

}  // namespace minidatabase