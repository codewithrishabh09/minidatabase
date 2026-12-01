#pragma once

#include <cstddef>
#include <fstream>
#include <string>

namespace minidatabase {

class DiskManager {
public:
    explicit DiskManager(const std::string& file_path);

    ~DiskManager();

    DiskManager(const DiskManager&) = delete;
    DiskManager& operator=(const DiskManager&) = delete;

    void write_bytes(
        std::size_t offset,
        const std::string& data
    );

    std::string read_bytes(
        std::size_t offset,
        std::size_t size
    );

    std::size_t file_size();

private:
    void open_or_create();

    std::string file_path_;
    std::fstream file_;
};

}  // namespace minidatabase