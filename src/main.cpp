#include <iostream>

#include "minidatabase/index/b_plus_tree.h"

int main() {
    using namespace minidatabase;

    BPlusTree tree(4, 3);

    for (IndexKey key = 10; key <= 100; key += 10) {
        tree.insert(
            key,
            static_cast<RecordId>(key * 10));
    }

    std::cout << "B+ Tree size: "
              << tree.size() << '\n';

    const IndexKey keys_to_check[] = {
        10,
        30,
        50,
        70,
        90,
        100
    };

    for (IndexKey key : keys_to_check) {
        const auto result = tree.search(key);

        if (result.has_value()) {
            std::cout << "Key "
                      << key
                      << " -> Record "
                      << result.value()
                      << '\n';
        } else {
            std::cout << "Key "
                      << key
                      << " -> NOT FOUND\n";
        }
    }

    std::cout << "Contains 999: "
              << (tree.contains(999) ? "yes" : "no")
              << '\n';

    return 0;
}