/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/winstl/filesystem/memory_mapped_file/entry.cpp
 *
 * Purpose: Component tests for `winstl::memory_mapped_file`.
 *
 * Created: 9th August 2026
 * Updated: 2nd January 2027
 *
 * ////////////////////////////////////////////////////////////////////// */



/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <winstl/filesystem/memory_mapped_file.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/util/temp_file.hpp>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>
#include <winstl/exception/filesystem_exception.hpp>
#include <winstl/system/system_info.hpp>

/* Standard C++ header files */
#include <algorithm>
#include <string>
#include <vector>

/* Standard C header files */
#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_CONSTRUCT_PARTIAL_VIEW();
    static void TEST_CONSTRUCT_WHOLE_FILE();
    static void TEST_EQUALITY();
    static void TEST_MAP_500B_REQUEST_SIZES();
    static void TEST_MAP_5KB_REQUEST_SIZES();
    static void TEST_MAP_5MB_REQUEST_SIZES_AND_OFFSETS();
    static void TEST_NONEXISTING_FILE();
    static void TEST_OFFSET_AT_EOF_TRIMS_TO_EMPTY();
    static void TEST_OFFSET_NOT_ALIGNED_THROWS();
    static void TEST_OFFSET_PAST_EOF_THROWS();
    static void TEST_OFFSET_VIEW_WITHIN_FILE();
    static void TEST_SWAP_FULL_AND_PARTIAL();
    static void TEST_WIDE_CONSTRUCT();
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
        XTESTS_RUN_CASE(TEST_CONSTRUCT_WHOLE_FILE);
        XTESTS_RUN_CASE(TEST_EQUALITY);
        XTESTS_RUN_CASE(TEST_MAP_500B_REQUEST_SIZES);
        XTESTS_RUN_CASE(TEST_MAP_5KB_REQUEST_SIZES);
        XTESTS_RUN_CASE(TEST_MAP_5MB_REQUEST_SIZES_AND_OFFSETS);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_NONEXISTING_FILE, winstl::filesystem_exception);
        XTESTS_RUN_CASE(TEST_OFFSET_AT_EOF_TRIMS_TO_EMPTY);
        XTESTS_RUN_CASE(TEST_OFFSET_NOT_ALIGNED_THROWS);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_OFFSET_PAST_EOF_THROWS, winstl::filesystem_exception);
        XTESTS_RUN_CASE(TEST_OFFSET_VIEW_WITHIN_FILE);
        XTESTS_RUN_CASE(TEST_SWAP_FULL_AND_PARTIAL);
        XTESTS_RUN_CASE(TEST_WIDE_CONSTRUCT);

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

static
temp_file
make_filled_file_(
    size_t  cb
,   char    fill
)
{
    std::vector<char> bytes(cb, fill);

    return temp_file(
        temp_file::DeleteOnClose | temp_file::EmptyOnOpen | temp_file::CloseOnOpen
    ,   bytes.empty() ? static_cast<void const*>(NULL) : &bytes[0]
    ,   bytes.size()
    );
}

static
std::wstring
wide_path_(
    char const* path
)
{
    std::wstring result;

    for (; '\0' != *path; ++path)
    {
        result += static_cast<wchar_t>(static_cast<unsigned char>(*path));
    }

    return result;
}

#define TEST_MAP_SIZE_(path, offset, request, expected_size) \
    \
    do \
    { \
        winstl::memory_mapped_file mmf_((path), (offset), (request)); \
        \
        TEST_INT_EQ((expected_size), mmf_.size()); \
        if (0u != (expected_size)) \
        { \
            TEST_PTR_NE(NULL, mmf_.memory()); \
        } \
    } while (0)

static void TEST_CONSTRUCT_PARTIAL_VIEW()
{
    temp_file                       f = make_filled_file_(4096u + 17u, 'P');
    winstl::memory_mapped_file      mmf(f.c_str(), 0, 1024);

    TEST_INT_EQ(1024u, mmf.size());
    TEST_PTR_NE(NULL, mmf.memory());
    TEST_INT_EQ(0, ::memcmp(mmf.memory(), "PPPP", 4));
}

static void TEST_CONSTRUCT_WHOLE_FILE()
{
    temp_file                       f = make_filled_file_(500u, 'W');
    winstl::memory_mapped_file      mmf(f.c_str());

    TEST_INT_EQ(500u, mmf.size());
    TEST_PTR_NE(NULL, mmf.memory());
    TEST_INT_EQ(0, ::memcmp(mmf.memory(), std::string(500u, 'W').c_str(), 500u));
}

static void TEST_EQUALITY()
{
    temp_file                       f = make_filled_file_(256u, 'E');
    winstl::memory_mapped_file      mmf1(f.c_str());
    winstl::memory_mapped_file      mmf2(f.c_str());
    winstl::memory_mapped_file      mmf3(f.c_str(), 0, 128);

    TEST_BOOLEAN_TRUE(mmf1 == mmf2);
    TEST_BOOLEAN_TRUE(mmf1.equal(mmf2));
    TEST_BOOLEAN_FALSE(mmf1 == mmf3);
}

static void TEST_MAP_500B_REQUEST_SIZES()
{
    temp_file           f = make_filled_file_(500u, 'A');
    char const* const   path = f.c_str();

    TEST_MAP_SIZE_(path, 0, 500, 500u);
    TEST_MAP_SIZE_(path, 0, 0, 500u);
    {
        winstl::memory_mapped_file mmf(path);

        TEST_INT_EQ(500u, mmf.size());
    }
    TEST_MAP_SIZE_(path, 0, 333, 333u);
    TEST_MAP_SIZE_(path, 0, 1024, 500u);
    TEST_MAP_SIZE_(path, 0, 10 * 1024, 500u);
}

static void TEST_MAP_5KB_REQUEST_SIZES()
{
    temp_file           f = make_filled_file_(5120u, 'B');
    char const* const   path = f.c_str();

    TEST_MAP_SIZE_(path, 0, 5120, 5120u);
    TEST_MAP_SIZE_(path, 0, 0, 5120u);
    {
        winstl::memory_mapped_file mmf(path);

        TEST_INT_EQ(5120u, mmf.size());
    }
    TEST_MAP_SIZE_(path, 0, 333, 333u);
    TEST_MAP_SIZE_(path, 0, 1024, 1024u);
    TEST_MAP_SIZE_(path, 0, 10 * 1024, 5120u);
}

static void TEST_MAP_5MB_REQUEST_SIZES_AND_OFFSETS()
{
    size_t const        fileSize = 5u * 1024u * 1024u;
    temp_file           f = make_filled_file_(fileSize, 'C');
    char const* const   path = f.c_str();
    size_t const        allocGran = winstl::system_info::allocation_granularity();

    TEST_MAP_SIZE_(path, 0, fileSize, fileSize);
    TEST_MAP_SIZE_(path, 0, 0, fileSize);
    {
        winstl::memory_mapped_file mmf(path);

        TEST_INT_EQ(fileSize, mmf.size());
    }
    TEST_MAP_SIZE_(path, 0, 333, 333u);
    TEST_MAP_SIZE_(path, 0, 1024, 1024u);
    TEST_MAP_SIZE_(path, 0, 10 * 1024, 10u * 1024u);
    TEST_MAP_SIZE_(path, 0, 10u * 1024u * 1024u, fileSize);
    TEST_MAP_SIZE_(path, allocGran, 0, fileSize - allocGran);
    TEST_MAP_SIZE_(path, 10 * allocGran, 0, fileSize - (10 * allocGran));
    TEST_MAP_SIZE_(path, 10 * allocGran, 333, 333u);
}

static void TEST_NONEXISTING_FILE()
{
    temp_file                       f(temp_file::DeleteOnOpen | temp_file::DeleteOnClose);
    winstl::memory_mapped_file      mmf(f.c_str());

    TEST_FAIL("should not get here");

    STLSOFT_SUPPRESS_UNUSED(mmf);
}

static void TEST_OFFSET_AT_EOF_TRIMS_TO_EMPTY()
{
    temp_file                       f = make_filled_file_(131072u, 'D');
    winstl::memory_mapped_file      mmf(f.c_str(), 131072, 10);

#ifdef WINSTL_MMF_DONT_TRIM_REQUEST_SIZE
    TEST_FAIL("should not get here");
#else
    TEST_INT_EQ(0u, mmf.size());
#endif
}

static void TEST_OFFSET_NOT_ALIGNED_THROWS()
{
    size_t const                    allocGran = winstl::system_info::allocation_granularity();
    temp_file                       f = make_filled_file_(allocGran * 2u, 'F');

    try
    {
        winstl::memory_mapped_file mmf(f.c_str(), allocGran - 1u, allocGran);

        TEST_FAIL("should not get here");
        STLSOFT_SUPPRESS_UNUSED(mmf);
    }
    catch (winstl::filesystem_exception& x)
    {
        TEST_INT_EQ(ERROR_MAPPED_ALIGNMENT, x.status_code());
    }
}

static void TEST_OFFSET_PAST_EOF_THROWS()
{
    temp_file                       f = make_filled_file_(131072u, 'G');
    winstl::memory_mapped_file      mmf(f.c_str(), 131072 + 65536, 0);

    TEST_FAIL("should not get here");

    STLSOFT_SUPPRESS_UNUSED(mmf);
}

static void TEST_OFFSET_VIEW_WITHIN_FILE()
{
    temp_file                       f = make_filled_file_(65536u + 3072u, 'H');
    winstl::memory_mapped_file      mmf(f.c_str(), 65536, 4096);

    TEST_INT_EQ(3072u, mmf.size());
    TEST_PTR_NE(NULL, mmf.memory());
}

static void TEST_SWAP_FULL_AND_PARTIAL()
{
    temp_file                       f = make_filled_file_(5000u, 'S');
    winstl::memory_mapped_file      mmf1(f.c_str());
    size_t const                    size1 = mmf1.size();
    void const* const               memory1 = mmf1.memory();
    winstl::memory_mapped_file      mmf2(f.c_str(), 0, 999);

    using std::swap;

    swap(mmf1, mmf2);

    TEST_INT_EQ(size1, mmf2.size());
    TEST_PTR_EQ(memory1, mmf2.memory());
    TEST_INT_EQ(999u, mmf1.size());
}

static void TEST_WIDE_CONSTRUCT()
{
    temp_file                       f = make_filled_file_(64u, 'Z');
    std::wstring const              path = wide_path_(f.c_str());
    winstl::memory_mapped_file      mmf(path.c_str());

    TEST_INT_EQ(64u, mmf.size());
    TEST_PTR_NE(NULL, mmf.memory());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

