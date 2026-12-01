#include "minidatabase/storage/disk_manager.h"

#include <filesystem>
#include <stdexcept>
#include <utility>

namespace minidatabase {

DiskManager::DiskManager(const std::string& file_path)
    : file_path_(file_path) {
    open_or_create();
}

DiskManager::~DiskManager() {
    if (file_.is_open()) {
        file_.close();
    }
}

void DiskManager::open_or_create() {
    const std::filesystem::path path(file_path_);

    if (path.has_parent_path()) {
        std::filesystem::create_directories(
            path.parent_path()
        );
    }

    file_.open(
        file_path_,
        std::ios::in |
        std::ios::out |
        std::ios::binary
    );

    if (file_.is_open()) {
        return;
    }

    file_.clear();

    std::ofstream create_file(
        file_path_,
        std::ios::binary
    );

    if (!create_file) {
        throw std::runtime_error(
            "Failed to create database file: " +
            file_path_
        );
    }

    create_file.close();

    file_.open(
        file_path_,
        std::ios::in |
        std::ios::out |
        std::ios::binary
    );

    if (!file_.is_open()) {
        throw std::runtime_error(
            "Failed to open database file: " +
            file_path_
        );
    }
}

void DiskManager::write_bytes(
    std::size_t offset,
    const std::string& data
) {
    file_.clear();

    file_.seekp(
        static_cast<std::streamoff>(offset),
        std::ios::beg
    );

    if (!file_) {
        throw std::runtime_error(
            "Failed to seek database file for writing"
        );
    }

    file_.write(
        data.data(),
        static_cast<std::streamsize>(data.size())
    );

    if (!file_) {
        throw std::runtime_error(
            "Failed to write database file"
        );
    }

    file_.flush();

    if (!file_) {
        throw std::runtime_error(
            "Failed to flush database file"
        );
    }
}

std::string DiskManager::read_bytes(
    std::size_t offset,
    std::size_t size
) {
    if (size == 0) {
        return {};
    }

    const std::size_t current_size = file_size();

    if (offset > current_size ||
        size > current_size - offset) {

        throw std::out_of_range(
            "Requested read exceeds database file size"
        );
    }

    file_.clear();

    file_.seekg(
        static_cast<std::streamoff>(offset),
        std::ios::beg
    );

    if (!file_) {
        throw std::runtime_error(
            "Failed to seek database file for reading"
        );
    }

    std::string data(size, '\0');

    file_.read(
        data.data(),
        static_cast<std::streamsize>(size)
    );

    if (file_.gcount() !=
        static_cast<std::streamsize>(size)) {

        throw std::runtime_error(
            "Failed to read requested database bytes"
        );
    }

    return data;
}

std::size_t DiskManager::file_size() {
    file_.clear();

    file_.seekg(0, std::ios::end);

    if (!file_) {
        throw std::runtime_error(
            "Failed to determine database file size"
        );
    }

    const std::streampos position =
        file_.tellg();

    if (position < 0) {
        throw std::runtime_error(
            "Invalid database file position"
        );
    }

    return static_cast<std::size_t>(position);
}

}  // namespace minidatabase