#include <iostream>

#include "minidatabase/index/b_plus_tree.h"

int main() {
    using namespace minidatabase;

    BPlusTree tree(4);

    tree.insert(10, 100);
    tree.insert(20, 200);
    tree.insert(30, 300);
    tree.insert(40, 400);

    std::cout << "Before split\n";
    std::cout << "Tree size: "
              << tree.size() << '\n';

    tree.insert(50, 500);

    std::cout << "\nAfter split\n";
    std::cout << "Tree size: "
              << tree.size() << '\n';

    std::cout << "Contains 10: "
              << (tree.contains(10) ? "yes" : "no")
              << '\n';

    std::cout << "Contains 30: "
              << (tree.contains(30) ? "yes" : "no")
              << '\n';

    std::cout << "Contains 50: "
              << (tree.contains(50) ? "yes" : "no")
              << '\n';

    std::cout << "Contains 99: "
              << (tree.contains(99) ? "yes" : "no")
              << '\n';

    const auto result = tree.search(50);

    if (result.has_value()) {
        std::cout << "Key 50 -> Record "
                  << result.value() << '\n';
    }

    return 0;
}