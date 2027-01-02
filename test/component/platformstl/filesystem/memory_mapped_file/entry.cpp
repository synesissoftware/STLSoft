/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/platformstl/filesystem/memory_mapped_file/entry.cpp
 *
 * Purpose: Component test for `platformstl::memory_mapped_file`.
 *
 * Created: sometime in 2010s
 * Updated: 2nd January 2027
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <platformstl/filesystem/memory_mapped_file.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/util/temp_file.hpp>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <platformstl/exception/filesystem_exception.hpp>
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <algorithm>

/* Standard C header files */
#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_CONSTRUCT_PARTIAL_VIEW();
    static void TEST_EQUALITY();
    static void TEST_EXISTING_FILE_WITH_KNOWN_CONTENTS();
    static void TEST_NONEXISTING_FILE();
    static void TEST_SWAP();
    static void TEST_SWAP_STD();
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
        XTESTS_RUN_CASE(TEST_CONSTRUCT_PARTIAL_VIEW);
        XTESTS_RUN_CASE(TEST_EQUALITY);
        XTESTS_RUN_CASE(TEST_EXISTING_FILE_WITH_KNOWN_CONTENTS);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_NONEXISTING_FILE, platformstl::filesystem_exception);
        XTESTS_RUN_CASE(TEST_SWAP);
        XTESTS_RUN_CASE(TEST_SWAP_STD);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    using ::xtests::cpp::util::temp_file;


static void TEST_CONSTRUCT_PARTIAL_VIEW()
{
    stlsoft::byte_t bytes[4 * 1024];

    std::fill_n(&bytes[0], STLSOFT_NUM_ELEMENTS(bytes), stlsoft::byte_t(123));

    temp_file                           f(temp_file::DeleteOnClose | temp_file::EmptyOnOpen | temp_file::CloseOnOpen, &bytes[0], STLSOFT_NUM_ELEMENTS(bytes));
    platformstl::memory_mapped_file     mmf(f.c_str(), 0, 1024);

    TEST_INT_GE(1024u, mmf.size());
    TEST_PTR_NE(NULL, mmf.memory());
}

static void TEST_EQUALITY()
{
    stlsoft::byte_t bytes[4 * 1024];

    std::fill_n(&bytes[0], STLSOFT_NUM_ELEMENTS(bytes), stlsoft::byte_t(123));

    temp_file                           f(temp_file::DeleteOnClose | temp_file::EmptyOnOpen | temp_file::CloseOnOpen, &bytes[0], STLSOFT_NUM_ELEMENTS(bytes));
    platformstl::memory_mapped_file     mmf1(f.c_str());
    platformstl::memory_mapped_file     mmf2(f.c_str());

    TEST_BOOLEAN_TRUE(mmf1 == mmf2);
}

static void TEST_EXISTING_FILE_WITH_KNOWN_CONTENTS()
{
    stlsoft::byte_t bytes[4 * 1024];

    std::fill_n(&bytes[0], STLSOFT_NUM_ELEMENTS(bytes), stlsoft::byte_t(123));

    temp_file f(temp_file::DeleteOnClose | temp_file::EmptyOnOpen | temp_file::CloseOnOpen, &bytes[0], STLSOFT_NUM_ELEMENTS(bytes));

    platformstl::memory_mapped_file mmf(f.c_str());

    TEST_INT_GE(sizeof(bytes), mmf.size());
    TEST_BOOLEAN_TRUE((0 == ::memcmp(bytes, mmf.memory(), sizeof(bytes))));
}

static void TEST_NONEXISTING_FILE()
{
    temp_file f(temp_file::DeleteOnOpen | temp_file::DeleteOnClose);

    platformstl::memory_mapped_file mmf(f.c_str());

    TEST_FAIL("should not get here");

    STLSOFT_SUPPRESS_UNUSED(mmf);
}

static void TEST_SWAP()
{
    stlsoft::byte_t bytes[8 * 1024];

    std::fill_n(&bytes[0], STLSOFT_NUM_ELEMENTS(bytes), stlsoft::byte_t(77));

    temp_file                           f(temp_file::DeleteOnClose | temp_file::EmptyOnOpen | temp_file::CloseOnOpen, &bytes[0], STLSOFT_NUM_ELEMENTS(bytes));
    platformstl::memory_mapped_file     mmf1(f.c_str(), 0, 1024);
    platformstl::memory_mapped_file     mmf2(f.c_str(), 0, 2048);

    TEST_INT_GE(1024u, mmf1.size());
    TEST_INT_GE(2048u, mmf2.size());

    mmf1.swap(mmf2);

    TEST_INT_GE(2048u, mmf1.size());
    TEST_INT_GE(1024u, mmf2.size());
}

static void TEST_SWAP_STD()
{
    stlsoft::byte_t bytes[8 * 1024];

    std::fill_n(&bytes[0], STLSOFT_NUM_ELEMENTS(bytes), stlsoft::byte_t(77));

    temp_file                           f(temp_file::DeleteOnClose | temp_file::EmptyOnOpen | temp_file::CloseOnOpen, &bytes[0], STLSOFT_NUM_ELEMENTS(bytes));
    platformstl::memory_mapped_file     mmf1(f.c_str(), 0, 1024);
    platformstl::memory_mapped_file     mmf2(f.c_str(), 0, 2048);

    TEST_INT_GE(1024u, mmf1.size());
    TEST_INT_GE(2048u, mmf2.size());

    using std::swap;

    swap(mmf1, mmf2);

    TEST_INT_GE(2048u, mmf1.size());
    TEST_INT_GE(1024u, mmf2.size());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

