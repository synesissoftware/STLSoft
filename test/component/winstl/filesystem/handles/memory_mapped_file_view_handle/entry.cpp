/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/winstl/filesystem/handles/memory_mapped_file_view_handle/entry.cpp
 *
 * Purpose: Component tests for `winstl::memory_mapped_file_view_handle`.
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

#include <winstl/filesystem/handles/memory_mapped_file_view_handle.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/util/temp_file.hpp>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <platformstl/synch/refcount_policies/refcount_policy_multi_threaded.hpp>
#include <stlsoft/stlsoft.h>
#include <stlsoft/synch/refcount_policies/refcount_policy_single_threaded.hpp>
#include <winstl/filesystem/memory_map_functions.h>

/* Standard C++ header files */
#include <vector>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_COPY_REF_SHARES_VIEW();
    static void TEST_CREATE_AND_DESTROY_MT();
    static void TEST_CREATE_AND_DESTROY_ST();
    static void TEST_TYPES_EXIST();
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
        XTESTS_RUN_CASE(TEST_COPY_REF_SHARES_VIEW);
        XTESTS_RUN_CASE(TEST_CREATE_AND_DESTROY_MT);
        XTESTS_RUN_CASE(TEST_CREATE_AND_DESTROY_ST);
        XTESTS_RUN_CASE(TEST_TYPES_EXIST);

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

    typedef winstl::memory_mapped_file_view_handle<stlsoft::refcount_policy_single_threaded>    handle_st_t;
    typedef winstl::memory_mapped_file_view_handle<platformstl::refcount_policy_multi_threaded> handle_mt_t;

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
    ,   &bytes[0]
    ,   bytes.size()
    );
}

static void TEST_COPY_REF_SHARES_VIEW()
{
    temp_file           f = make_filled_file_(128u, 'C');
    winstl::ws_uintptr_t viewSize = 0;
    void* const         memory = winstl::map_readonly_view_of_file_by_name(f.c_str(), GENERIC_READ, 0, &viewSize);

    TEST_PTR_NE(NULL, memory);

    {
        handle_mt_t::Ref instance = handle_mt_t::create(memory, viewSize);

        TEST_PTR_EQ(memory, instance->handle.memory);
        TEST_INT_EQ(viewSize, instance->handle.size);

        handle_mt_t::Ref instance2 = instance;

        TEST_PTR_EQ(memory, instance2->handle.memory);
        TEST_INT_EQ(viewSize, instance2->handle.size);
    }
}

static void TEST_CREATE_AND_DESTROY_MT()
{
    temp_file           f = make_filled_file_(96u, 'M');
    winstl::ws_uintptr_t viewSize = 0;
    void* const         memory = winstl::map_readonly_view_of_file_by_name(f.c_str(), GENERIC_READ, 0, &viewSize);

    TEST_PTR_NE(NULL, memory);

    {
        handle_mt_t::Ref instance = handle_mt_t::create(memory, viewSize);

        TEST_PTR_EQ(memory, instance->handle.memory);
        TEST_INT_EQ(viewSize, instance->handle.size);
    }
}

static void TEST_CREATE_AND_DESTROY_ST()
{
    temp_file           f = make_filled_file_(96u, 'S');
    winstl::ws_uintptr_t viewSize = 0;
    void* const         memory = winstl::map_readonly_view_of_file_by_name(f.c_str(), GENERIC_READ, 0, &viewSize);

    TEST_PTR_NE(NULL, memory);

    {
        handle_st_t::Ref instance = handle_st_t::create(memory, viewSize);

        TEST_PTR_EQ(memory, instance->handle.memory);
        TEST_INT_EQ(viewSize, instance->handle.size);
    }
}

static void TEST_TYPES_EXIST()
{
    handle_st_t::Ref instance_st = handle_st_t::create(NULL, 0);
    handle_mt_t::Ref instance_mt = handle_mt_t::create(NULL, 0);

    TEST_PTR_NULL(instance_st->handle.memory);
    TEST_INT_EQ(0u, instance_st->handle.size);
    TEST_PTR_NULL(instance_mt->handle.memory);
    TEST_INT_EQ(0u, instance_mt->handle.size);
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

