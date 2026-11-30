#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "minidatabase/catalog/value.h"

namespace minidatabase {

struct QueryResult {
    std::vector<std::string> columns;
    std::vector<std::vector<Value>> rows;

    std::size_t row_count() const {
        return rows.size();
    }
};

}  // namespace minidatabase