#include <iostream>
#include <string>
#include <variant>

#include "minidatabase/parser/ast.h"
#include "minidatabase/parser/lexer.h"
#include "minidatabase/parser/parser.h"

int main() {
    using namespace minidatabase;

    const std::string sql =
        "CREATE TABLE users (id INT, name STRING, age INT);";

    Lexer lexer(sql);
    Parser parser(lexer.tokenize());

    const Statement statement = parser.parse();

    const auto& create_table =
        std::get<CreateTableStatement>(statement);

    std::cout << "Statement: CREATE TABLE\n";
    std::cout << "Table: "
              << create_table.table_name
              << '\n';

    std::cout << "Columns:\n";

    for (const auto& column : create_table.columns) {
        std::cout << "  "
                  << column.name
                  << " -> ";

        if (column.type == DataType::INT) {
            std::cout << "INT";
        } else {
            std::cout << "STRING";
        }

        std::cout << '\n';
    }

    return 0;
}