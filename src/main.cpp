#include <algorithm>
#include <iostream>
#include <string>

#include "minidatabase/storage/disk_manager.h"
#include "minidatabase/storage/page.h"
#include "minidatabase/storage/page_manager.h"

int main() {
    using namespace minidatabase;

    try {
        const std::string database_path =
            "data/minidatabase.db";

        DiskManager disk(database_path);

        PageManager page_manager(disk);

        Page page;

        page.set_id(0);

        const std::string message =
            "Hello from MiniDatabase Page";

        auto& data = page.data();

        std::copy(
            message.begin(),
            message.end(),
            reinterpret_cast<char*>(data.data())
        );

        page.set_dirty(true);

        page_manager.write_page(page);

        const Page loaded_page =
            page_manager.read_page(0);

        const std::string loaded_message(
            reinterpret_cast<const char*>(
                loaded_page.data().data()
            ),
            message.size()
        );

        std::cout
            << "Page ID: "
            << loaded_page.id()
            << '\n';

        std::cout
            << "Message: "
            << loaded_message
            << '\n';

        std::cout
            << "Page size: "
            << PAGE_SIZE
            << " bytes\n";

        std::cout
            << "Page count: "
            << page_manager.page_count()
            << '\n';
    } catch (const std::exception& error) {
        std::cout << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}