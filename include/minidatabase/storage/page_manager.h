#pragma once

#include <cstddef>

#include "minidatabase/storage/disk_manager.h"
#include "minidatabase/storage/page.h"

namespace minidatabase {

class PageManager {
public:
    explicit PageManager(DiskManager& disk_manager);

    void write_page(const Page& page);
    Page read_page(PageId page_id);

    std::size_t page_count();

private:
    DiskManager& disk_manager_;
};

}  // namespace minidatabase