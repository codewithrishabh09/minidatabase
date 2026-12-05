#include <algorithm>
#include <iostream>
#include <string>

#include "minidatabase/storage/buffer_manager.h"
#include "minidatabase/storage/disk_manager.h"
#include "minidatabase/storage/page_manager.h"

int main() {
    using namespace minidatabase;

    const std::string database_path =
        "data/minidatabase.db";

    DiskManager disk(database_path);
    PageManager page_manager(disk);

    BufferManager buffer_manager(
        page_manager,
        2
    );

    // Page 0
    Page& page0 =
        buffer_manager.fetch_page(0);

    const std::string message0 =
        "Page zero";

    std::copy(
        message0.begin(),
        message0.end(),
        reinterpret_cast<char*>(
            page0.data().data()
        )
    );

    buffer_manager.unpin_page(
        0,
        true
    );

    // Page 1
    Page& page1 =
        buffer_manager.fetch_page(1);

    const std::string message1 =
        "Page one";

    std::copy(
        message1.begin(),
        message1.end(),
        reinterpret_cast<char*>(
            page1.data().data()
        )
    );

    buffer_manager.unpin_page(
        1,
        true
    );

    std::cout
        << "Buffer pool size: "
        << buffer_manager.pool_size()
        << '\n';

    std::cout
        << "Cached pages: "
        << buffer_manager.cached_page_count()
        << '\n';

    buffer_manager.flush_all();

    std::cout
        << "All dirty pages flushed.\n";

    return 0;
}