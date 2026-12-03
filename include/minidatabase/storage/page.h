#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace minidatabase {

constexpr std::size_t PAGE_SIZE = 4096;

using PageId = std::uint32_t;

class Page {
public:
    Page();

    PageId id() const;
    void set_id(PageId id);

    std::array<std::byte, PAGE_SIZE>& data();
    const std::array<std::byte, PAGE_SIZE>& data() const;

    bool is_dirty() const;
    void set_dirty(bool dirty);

private:
    PageId id_;
    bool dirty_;
    std::array<std::byte, PAGE_SIZE> data_;
};

}  // namespace minidatabase