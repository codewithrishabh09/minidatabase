#include <iostream>

#include "minidatabase/index/b_plus_tree.h"

int main() {
    using namespace minidatabase;

    try {
        BPlusTree tree(4);

        tree.insert(30, 300);
        tree.insert(10, 100);
        tree.insert(20, 200);
        tree.insert(40, 400);

        std::cout << "B+ Tree size: "
                  << tree.size() << '\n';

        std::cout << "Contains 20: "
                  << (tree.contains(20) ? "yes" : "no")
                  << '\n';

        std::cout << "Contains 99: "
                  << (tree.contains(99) ? "yes" : "no")
                  << '\n';

        const auto result = tree.search(30);

        if (result.has_value()) {
            std::cout << "Key 30 -> Record "
                      << result.value() << '\n';
        }
    } catch (const std::exception& error) {
        std::cout << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}