#pragma once

#include "minidatabase/catalog/database.h"
#include "minidatabase/execution/query_result.h"
#include "minidatabase/parser/ast.h"

namespace minidatabase {

class QueryExecutor {
public:
    explicit QueryExecutor(Database& database);

    QueryResult execute(const Statement& statement);

private:
    QueryResult execute_create_table(
        const CreateTableStatement& statement
    );

    QueryResult execute_insert(
        const InsertStatement& statement
    );

    QueryResult execute_select(
        const SelectStatement& statement
    );

    Database& database_;
};

}  // namespace minidatabase