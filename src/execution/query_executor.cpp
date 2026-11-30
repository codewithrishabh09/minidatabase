#include "minidatabase/execution/query_executor.h"

#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

#include "minidatabase/catalog/column.h"
#include "minidatabase/catalog/row.h"
#include "minidatabase/catalog/schema.h"
#include "minidatabase/catalog/table.h"

namespace minidatabase {

QueryExecutor::QueryExecutor(Database& database)
    : database_(database) {}

QueryResult QueryExecutor::execute(
    const Statement& statement
) {
    return std::visit(
        [this](const auto& current_statement) {
            using StatementType =
                std::decay_t<decltype(current_statement)>;

            if constexpr (
                std::is_same_v<
                    StatementType,
                    CreateTableStatement
                >
            ) {
                return execute_create_table(
                    current_statement
                );
            } else if constexpr (
                std::is_same_v<
                    StatementType,
                    InsertStatement
                >
            ) {
                return execute_insert(
                    current_statement
                );
            } else {
                return execute_select(
                    current_statement
                );
            }
        },
        statement
    );
}

QueryResult QueryExecutor::execute_create_table(
    const CreateTableStatement& statement
) {
    std::vector<Column> columns;

    for (const auto& column_definition : statement.columns) {
        columns.emplace_back(
            column_definition.name,
            column_definition.type
        );
    }

    Schema schema(std::move(columns));

    Table table(
        statement.table_name,
        std::move(schema)
    );

    database_.create_table(std::move(table));

    return {};
}

QueryResult QueryExecutor::execute_insert(
    const InsertStatement& statement
) {
    if (!database_.has_table(statement.table_name)) {
        throw std::runtime_error(
            "Table not found: " + statement.table_name
        );
    }

    Table& table =
        database_.get_table(statement.table_name);

    const auto& columns =
        table.schema().columns();

    if (statement.values.size() != columns.size()) {
        throw std::invalid_argument(
            "INSERT value count does not match table schema"
        );
    }

    std::vector<Value> values;

    for (std::size_t index = 0;
         index < statement.values.size();
         ++index) {

        const std::string& raw_value =
            statement.values[index];

        const DataType expected_type =
            columns[index].type();

        if (expected_type == DataType::INT) {
            try {
                std::size_t processed = 0;

                const int value =
                    std::stoi(
                        raw_value,
                        &processed
                    );

                if (processed != raw_value.size()) {
                    throw std::invalid_argument(
                        "Invalid integer value"
                    );
                }

                values.emplace_back(value);
            } catch (...) {
                throw std::invalid_argument(
                    "Expected INT value for column: " +
                    columns[index].name()
                );
            }
        } else if (expected_type == DataType::STRING) {
            values.emplace_back(raw_value);
        }
    }

    table.insert(Row(std::move(values)));

    return {};
}

QueryResult QueryExecutor::execute_select(
    const SelectStatement& statement
) {
    if (!database_.has_table(statement.table_name)) {
        throw std::runtime_error(
            "Table not found: " + statement.table_name
        );
    }

    const Table& table =
        database_.get_table(statement.table_name);

    const auto& schema =
        table.schema();

    QueryResult result;

    const auto& schema_columns =
        schema.columns();

    std::vector<std::size_t> selected_indexes;

    for (const auto& requested_column :
         statement.columns) {

        bool found = false;

        for (std::size_t index = 0;
             index < schema_columns.size();
             ++index) {

            if (schema_columns[index].name() ==
                requested_column) {

                result.columns.push_back(
                    requested_column
                );

                selected_indexes.push_back(index);

                found = true;
                break;
            }
        }

        if (!found) {
            throw std::runtime_error(
                "Column not found: " +
                requested_column
            );
        }
    }

    for (const Row& row : table.rows()) {
        std::vector<Value> result_row;

        for (const std::size_t index :
             selected_indexes) {

            result_row.push_back(
                row.get(index)
            );
        }

        result.rows.push_back(
            std::move(result_row)
        );
    }

    return result;
}

}  // namespace minidatabase