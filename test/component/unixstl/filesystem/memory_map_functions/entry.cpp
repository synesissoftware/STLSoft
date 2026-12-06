/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/unixstl/filesystem/memory_map_functions/entry.cpp
 *
 * Purpose: Component-tests for UnixSTL `unixstl/filesystem/memory_map_functions.h`.
 *
 * Created: 9th August 2026
 * Updated: 3rd December 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
 *
 * ////////////////////////////////////////////////////////////////////// */



/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <unixstl/filesystem/memory_map_functions.h>
#include <unixstl/filesystem/path.hpp>
#include <xtests/xtests.h>
#include <xtests/terse-api.h>
#include <xtests/util/temp_directory.hpp>
#include <stlsoft/stlsoft.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void test_unmap_view_of_file(void);
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER(__FILE__, verbosity))
    {
        XTESTS_RUN_CASE(test_unmap_view_of_file);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * names
 */

namespace {

using xtests::cpp::util::temp_directory;
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void test_unmap_view_of_file()
{
    temp_directory td(temp_directory::EmptyOnOpen | temp_directory::RemoveOnClose);

    unixstl::path_a file(td.c_str());
    file /= "maptest.bin";

    int fd = ::open(file.c_str(), O_RDWR | O_CREAT | O_TRUNC, 0644);
    XTESTS_REQUIRE(TEST(-1 != fd));

    char const payload[] = "mmap-payload";
    XTESTS_REQUIRE(TEST(static_cast<int>(sizeof(payload)) == static_cast<int>(::write(fd, payload, sizeof(payload)))));

    /* MAP_PRIVATE: UNIXem omits MAP_SHARED; matches library mmap use. */
    void* p = ::mmap(NULL, sizeof(payload), PROT_READ, MAP_PRIVATE, fd, 0);
    XTESTS_REQUIRE(TEST(MAP_FAILED != p));

    TEST_MS_EQ(payload, static_cast<char const*>(p));

    unixstl::unmap_view_of_file(p, sizeof(payload));
    ::close(fd);
}
} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */
