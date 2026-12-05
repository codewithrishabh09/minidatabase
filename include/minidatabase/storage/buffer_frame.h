#pragma once

#include <cstddef>

#include "minidatabase/storage/page.h"

namespace minidatabase {

class BufferFrame {
public:
    BufferFrame();

    Page& page();
    const Page& page() const;

    bool is_occupied() const;
    void set_occupied(bool occupied);

    PageId page_id() const;
    void set_page_id(PageId page_id);

    std::size_t pin_count() const;
    void pin();
    void unpin();

    bool is_dirty() const;
    void set_dirty(bool dirty);

private:
    Page page_;
    bool occupied_;
    PageId page_id_;
    std::size_t pin_count_;
    bool dirty_;
};

}  // namespace minidatabase