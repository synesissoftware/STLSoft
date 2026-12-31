/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/unixstl/system/system_traits/entry.cpp
 *
 * Purpose: Unit-tests for `unixstl::system_traits` wide `path_str_*`;
 *          `get_current_process_path(..., ppFile)` — when `*ppFile` is
 *          non-`nullptr` it must address the basename, not the last
 *          path-name separator. Broader environment-dependent coverage
 *          lives in `test/component/unixstl/system/system_traits` and
 *          `test/component/unixstl/system/process_paths`.
 *
 * Created: 15th October 2026
 * Updated: 29th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <unixstl/system/system_traits.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/memory/auto_buffer.hpp>
#include <unixstl/filesystem/filesystem_traits.hpp>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_path_str_compare_W();

    static void TEST_get_current_process_path_ppFile_IS_BASENAME();
    static void TEST_get_current_process_path_rb_ppFile_IS_BASENAME();
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("test.unit.unixstl.system.system_traits", verbosity))
    {
        XTESTS_RUN_CASE(TEST_path_str_compare_W);

        XTESTS_RUN_CASE(TEST_get_current_process_path_ppFile_IS_BASENAME);
        XTESTS_RUN_CASE(TEST_get_current_process_path_rb_ppFile_IS_BASENAME);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    typedef unixstl::system_traits<char>                    traits_m_t;
    typedef unixstl::system_traits<wchar_t>                 traits_w_t;


static void TEST_path_str_compare_W()
{
    TEST_INT_EQ(0, traits_w_t::path_str_compare(L"/a/b", L"/a/b"));
    TEST_INT_NE(0, traits_w_t::path_str_compare(L"/a/b", L"/a/c"));
    TEST_INT_EQ(0, traits_w_t::path_str_n_compare(L"/a/b", L"/a/c", 3));
    TEST_INT_NE(0, traits_w_t::path_str_n_compare(L"/a/b", L"/a/c", 4));

    TEST_BOOLEAN_EQ(
        traits_m_t::path_str_compare("/tmp/x", "/tmp/y") < 0
    ,   traits_w_t::path_str_compare(L"/tmp/x", L"/tmp/y") < 0
    );
}

static void TEST_get_current_process_path_ppFile_IS_BASENAME()
{
    typedef unixstl::filesystem_traits<char>                fs_traits_m_t;

    size_t const    need    =   traits_m_t::get_current_process_path(
                                    0
                                ,   static_cast<char*>(NULL)
                                ,   static_cast<char**>(NULL)
                                );

    XTESTS_REQUIRE(TEST_INT_GT(1, need));

    stlsoft::auto_buffer<char>  buff(need);
    char*                       pFile   =   NULL;
    size_t const                n       =   traits_m_t::get_current_process_path(
                                                buff.size()
                                            ,   &buff[0]
                                            ,   &pFile
                                            );

    XTESTS_REQUIRE(TEST_INT_GT(0, n));
    XTESTS_REQUIRE(TEST_INT_GE(n + 1, buff.size()));

    char const* const   sep =   fs_traits_m_t::find_last_path_name_separator(&buff[0]);

    /* absent any separator, the whole path is the basename */
    TEST_PTR_NOT_NULL(pFile);
    TEST_PTR_EQ((NULL == sep) ? &buff[0] : sep + 1, pFile);

    if (NULL != pFile)
    {
        TEST_BOOLEAN_FALSE(fs_traits_m_t::is_path_name_separator(*pFile));
        TEST_CHAR_NE('\0', *pFile);
    }
}

static void TEST_get_current_process_path_rb_ppFile_IS_BASENAME()
{
    typedef unixstl::filesystem_traits<char>                fs_traits_m_t;

    stlsoft::auto_buffer<char>  rb(0);
    char*                       pFile   =   NULL;
    size_t const                n       =   traits_m_t::get_current_process_path(rb, &pFile);

    XTESTS_REQUIRE(TEST_INT_GT(0, n));
    XTESTS_REQUIRE(TEST_INT_GE(n + 1, rb.size()));

    char const* const   sep =   fs_traits_m_t::find_last_path_name_separator(&rb[0]);

    /* absent any separator, the whole path is the basename */
    TEST_PTR_NOT_NULL(pFile);
    TEST_PTR_EQ((NULL == sep) ? &rb[0] : sep + 1, pFile);

    if (NULL != pFile)
    {
        TEST_BOOLEAN_FALSE(fs_traits_m_t::is_path_name_separator(*pFile));
        TEST_CHAR_NE('\0', *pFile);
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

