#pragma once
#include <string>
#include <variant>
#include <vector>

#include <string>
#include <variant>
#include <vector>

#include "minidatabase/catalog/data_type.h"

namespace minidatabase {

struct ColumnDefinition {
    std::string name;
    DataType type;
};

struct CreateTableStatement {
    std::string table_name;
    std::vector<ColumnDefinition> columns;
};

struct InsertStatement {
    std::string table_name;
    std::vector<std::string> values;
};

struct SelectStatement {
    std::vector<std::string> columns;
    std::string table_name;
};

using Statement = std::variant<
    CreateTableStatement,
    InsertStatement,
    SelectStatement
>;

}  // namespace minidatabase