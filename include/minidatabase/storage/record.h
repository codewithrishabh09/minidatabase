#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

namespace minidatabase {

using RecordId = std::uint32_t;

class Record {
public:
    explicit Record(std::string data);

    const std::string& data() const;
    std::size_t size() const;

private:
    std::string data_;
};

}  // namespace minidatabase