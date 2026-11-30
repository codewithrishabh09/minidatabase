#include <iostream>
#include <string>
#include <variant>

#include "minidatabase/catalog/database.h"
#include "minidatabase/execution/query_executor.h"
#include "minidatabase/parser/lexer.h"
#include "minidatabase/parser/parser.h"

int main() {
    using namespace minidatabase;

    Database database;
    QueryExecutor executor(database);

    // 1. CREATE TABLE
    {
        const std::string sql =
            "CREATE TABLE users "
            "(id INT, name STRING, age INT);";

        Lexer lexer(sql);
        Parser parser(lexer.tokenize());

        const Statement statement = parser.parse();

        executor.execute(statement);
    }

    // 2. INSERT
    {
        const std::string sql =
            "INSERT INTO users "
            "VALUES (1, \"Rishabh\", 21);";

        Lexer lexer(sql);
        Parser parser(lexer.tokenize());

        const Statement statement = parser.parse();

        executor.execute(statement);
    }

    // 3. INSERT
    {
        const std::string sql =
            "INSERT INTO users "
            "VALUES (2, \"Rahul\", 22);";

        Lexer lexer(sql);
        Parser parser(lexer.tokenize());

        const Statement statement = parser.parse();

        executor.execute(statement);
    }

    // 4. SELECT
    {
        const std::string sql =
            "SELECT id, name, age FROM users;";

        Lexer lexer(sql);
        Parser parser(lexer.tokenize());

        const Statement statement = parser.parse();

        const QueryResult result =
            executor.execute(statement);

        std::cout << "Query Result\n";
        std::cout << "------------\n";

        for (const auto& column : result.columns) {
            std::cout << column << '\t';
        }

        std::cout << '\n';

        for (const auto& row : result.rows) {
            for (const auto& value : row) {
                std::visit(
                    [](const auto& current_value) {
                        std::cout
                            << current_value
                            << '\t';
                    },
                    value
                );
            }

            std::cout << '\n';
        }

        std::cout << "\nRows: "
                  << result.row_count()
                  << '\n';
    }

    return 0;
}