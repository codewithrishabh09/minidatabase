#include "minidatabase/storage/page_manager.h"

#include <algorithm>
#include <stdexcept>
#include <string>

namespace minidatabase {

PageManager::PageManager(DiskManager& disk_manager)
    : disk_manager_(disk_manager) {}

void PageManager::write_page(const Page& page) {
    const std::size_t offset =
        static_cast<std::size_t>(page.id()) *
        PAGE_SIZE;

    const auto& page_data = page.data();

    std::string bytes(
        reinterpret_cast<const char*>(page_data.data()),
        PAGE_SIZE
    );

    disk_manager_.write_bytes(
        offset,
        bytes
    );
}

Page PageManager::read_page(PageId page_id) {
    const std::size_t offset =
        static_cast<std::size_t>(page_id) *
        PAGE_SIZE;

    if (offset + PAGE_SIZE >
        disk_manager_.file_size()) {
        throw std::out_of_range(
            "Page does not exist: " +
            std::to_string(page_id)
        );
    }

    const std::string bytes =
        disk_manager_.read_bytes(
            offset,
            PAGE_SIZE
        );

    Page page;

    page.set_id(page_id);

    auto& page_data = page.data();

    std::copy(
        bytes.begin(),
        bytes.end(),
        reinterpret_cast<char*>(page_data.data())
    );

    return page;
}

std::size_t PageManager::page_count() {
    const std::size_t size =
        disk_manager_.file_size();

    if (size == 0) {
        return 0;
    }

    return (size + PAGE_SIZE - 1) / PAGE_SIZE;
}

}  // namespace minidatabase