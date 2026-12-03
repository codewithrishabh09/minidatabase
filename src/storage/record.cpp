#include "minidatabase/storage/record.h"

#include <utility>

namespace minidatabase {

Record::Record(std::string data)
    : data_(std::move(data)) {}

const std::string& Record::data() const {
    return data_;
}

std::size_t Record::size() const {
    return data_.size();
}

}  // namespace minidatabase