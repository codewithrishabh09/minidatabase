#include <iostream>
#include <string>

#include "minidatabase/storage/disk_manager.h"

int main() {
    using namespace minidatabase;

    try {
        const std::string database_path =
            "data/minidatabase.db";

        DiskManager disk(database_path);

        const std::string message =
            "MiniDatabase Storage Engine";

        disk.write_bytes(0, message);

        const std::string result =
            disk.read_bytes(0, message.size());

        std::cout << "Database file: "
                  << database_path
                  << '\n';

        std::cout << "Written: "
                  << message
                  << '\n';

        std::cout << "Read: "
                  << result
                  << '\n';

        std::cout << "File size: "
                  << disk.file_size()
                  << " bytes\n";
    } catch (const std::exception& error) {
        std::cout << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}