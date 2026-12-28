/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/winstl/filesystem/readonly_memory_mapped_file/entry.cpp
 *
 * Purpose: Component tests for `winstl::readonly_memory_mapped_file`.
 *
 * Created: 9th August 2026
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */



/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <winstl/filesystem/readonly_memory_mapped_file.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/util/temp_file.hpp>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <platformstl/synch/refcount_policies/refcount_policy_multi_threaded.hpp>
#include <stlsoft/limits/integral_limits.hpp>
#include <stlsoft/stlsoft.h>
#include <stlsoft/synch/refcount_policies/refcount_policy_single_threaded.hpp>

/* Standard C++ header files */
#include <string>
#include <vector>

/* Standard C header files */
#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_COPY_CONSTRUCT_EMPTY_FILE();
    static void TEST_MAP_EMPTY_FILE();
    static void TEST_MAP_OVERSIZE_REQUEST();
    static void TEST_MAP_PARTIAL_VIEW();
    static void TEST_MAP_WHOLE_FILE_MT();
    static void TEST_MAP_WHOLE_FILE_ST();
    static void TEST_TYPES_EXIST();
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
        XTESTS_RUN_CASE(TEST_COPY_CONSTRUCT_EMPTY_FILE);
        XTESTS_RUN_CASE(TEST_MAP_EMPTY_FILE);
        XTESTS_RUN_CASE(TEST_MAP_OVERSIZE_REQUEST);
        XTESTS_RUN_CASE(TEST_MAP_PARTIAL_VIEW);
        XTESTS_RUN_CASE(TEST_MAP_WHOLE_FILE_MT);
        XTESTS_RUN_CASE(TEST_MAP_WHOLE_FILE_ST);
        XTESTS_RUN_CASE(TEST_TYPES_EXIST);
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

    typedef winstl::readonly_memory_mapped_file_base<stlsoft::refcount_policy_single_threaded>      ro_mmf_st_t;
    typedef winstl::readonly_memory_mapped_file_base<platformstl::refcount_policy_multi_threaded>   ro_mmf_mt_t;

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

static void TEST_COPY_CONSTRUCT_EMPTY_FILE()
{
    temp_file       f(temp_file::DeleteOnClose | temp_file::EmptyOnOpen | temp_file::CloseOnOpen);
    ro_mmf_st_t     mmf1(f.c_str());
    ro_mmf_st_t     mmf2(mmf1);

    TEST_PTR_NULL(mmf1.memory());
    TEST_INT_EQ(0u, mmf1.size());
    TEST_PTR_NULL(mmf2.memory());
    TEST_INT_EQ(0u, mmf2.size());
}

static void TEST_MAP_EMPTY_FILE()
{
    temp_file       f(temp_file::DeleteOnClose | temp_file::EmptyOnOpen | temp_file::CloseOnOpen);
    ro_mmf_st_t     mmf(f.c_str());

    TEST_PTR_NULL(mmf.memory());
    TEST_INT_EQ(0u, mmf.size());
}

static void TEST_MAP_OVERSIZE_REQUEST()
{
    temp_file       f = make_filled_file_(2048u, 'O');
    ro_mmf_st_t     mmf1(f.c_str());
    ro_mmf_st_t     mmf2(f.c_str(), 0, stlsoft::integral_limits<ro_mmf_st_t::size_type>::maximum());

    TEST_PTR_NE(NULL, mmf1.memory());
    TEST_PTR_NE(NULL, mmf2.memory());
    TEST_INT_EQ(mmf1.size(), mmf2.size());
    TEST_INT_EQ(0, ::memcmp(mmf1.memory(), mmf2.memory(), mmf1.size()));
}

static void TEST_MAP_PARTIAL_VIEW()
{
    temp_file       f = make_filled_file_(4096u, 'P');
    ro_mmf_st_t     mmf(f.c_str(), 0, 1024);

    TEST_PTR_NE(NULL, mmf.memory());
    TEST_INT_EQ(1024u, mmf.size());
}

static void TEST_MAP_WHOLE_FILE_MT()
{
    temp_file       f = make_filled_file_(300u, 'M');
    ro_mmf_mt_t     mmf(f.c_str());

    TEST_PTR_NE(NULL, mmf.memory());
    TEST_INT_EQ(300u, mmf.size());
}

static void TEST_MAP_WHOLE_FILE_ST()
{
    temp_file       f = make_filled_file_(300u, 'S');
    ro_mmf_st_t     mmf(f.c_str());

    TEST_PTR_NE(NULL, mmf.memory());
    TEST_INT_EQ(300u, mmf.size());
}

static void TEST_TYPES_EXIST()
{
    STLSOFT_SUPPRESS_UNUSED(typeid(ro_mmf_st_t));
    STLSOFT_SUPPRESS_UNUSED(typeid(ro_mmf_mt_t));
}

static void TEST_WIDE_CONSTRUCT()
{
    temp_file               f = make_filled_file_(48u, 'W');
    std::wstring const      path = wide_path_(f.c_str());
    ro_mmf_st_t             mmf(path.c_str());

    TEST_PTR_NE(NULL, mmf.memory());
    TEST_INT_EQ(48u, mmf.size());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

