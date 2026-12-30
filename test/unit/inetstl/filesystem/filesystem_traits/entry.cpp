/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/inetstl/filesystem/filesystem_traits/entry.cpp
 *
 * Purpose: Unit-tests for `inetstl::filesystem_traits`;
 *          `get_full_path_name(..., ppFile)` — when `*ppFile` is
 *          non-`nullptr` it must address the basename, not the last
 *          path-name separator; with a trailing separator it must
 *          address the terminating NUL.
 *
 * Created: 9th August 2026
 * Updated: 31st December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */



/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <inetstl/filesystem/filesystem_traits.hpp>
#include <xtests/xtests.h>
#include <xtests/terse-api.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_is_dots();
    static void TEST_ensure_dir_end();
    static void TEST_has_dir_end();
    static void TEST_remove_dir_end();
    static void TEST_is_path_rooted();
    static void TEST_is_path_absolute();
    static void TEST_is_path_name_separator();
    static void TEST_PATH_SEPARATORS();
    static void TEST_pattern_all();
    static void TEST_STAT_DATA_ATTRIBUTES();

    static void TEST_get_full_path_name_ppFile_IS_BASENAME_m();
    static void TEST_get_full_path_name_ppFile_IS_BASENAME_w();
    static void TEST_get_full_path_name_ppFile_IS_EMPTY_BASENAME_WHEN_TRAILING_SEPARATOR_m();
    static void TEST_get_full_path_name_ppFile_IS_EMPTY_BASENAME_WHEN_TRAILING_SEPARATOR_w();
    static void TEST_get_full_path_name_ppFile_IS_NULL_WHEN_PATH_NOT_WRITTEN_m();
    static void TEST_get_full_path_name_ppFile_IS_NULL_WHEN_PATH_NOT_WRITTEN_w();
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
        XTESTS_RUN_CASE(TEST_is_dots);
        XTESTS_RUN_CASE(TEST_ensure_dir_end);
        XTESTS_RUN_CASE(TEST_has_dir_end);
        XTESTS_RUN_CASE(TEST_remove_dir_end);
        XTESTS_RUN_CASE(TEST_is_path_rooted);
        XTESTS_RUN_CASE(TEST_is_path_absolute);
        XTESTS_RUN_CASE(TEST_is_path_name_separator);
        XTESTS_RUN_CASE(TEST_PATH_SEPARATORS);
        XTESTS_RUN_CASE(TEST_pattern_all);
        XTESTS_RUN_CASE(TEST_STAT_DATA_ATTRIBUTES);

        XTESTS_RUN_CASE(TEST_get_full_path_name_ppFile_IS_BASENAME_m);
        XTESTS_RUN_CASE(TEST_get_full_path_name_ppFile_IS_BASENAME_w);
        XTESTS_RUN_CASE(TEST_get_full_path_name_ppFile_IS_EMPTY_BASENAME_WHEN_TRAILING_SEPARATOR_m);
        XTESTS_RUN_CASE(TEST_get_full_path_name_ppFile_IS_EMPTY_BASENAME_WHEN_TRAILING_SEPARATOR_w);
        XTESTS_RUN_CASE(TEST_get_full_path_name_ppFile_IS_NULL_WHEN_PATH_NOT_WRITTEN_m);
        XTESTS_RUN_CASE(TEST_get_full_path_name_ppFile_IS_NULL_WHEN_PATH_NOT_WRITTEN_w);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * names
 */

namespace {

typedef inetstl::filesystem_traits<char>                filesystem_traits_m_t;
    typedef inetstl::filesystem_traits<wchar_t>             filesystem_traits_w_t;
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_is_dots()
{
    {
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_dots(""));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_dots("a"));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_dots("."));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_dots(".."));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_dots("./"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_dots("../"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_dots("..."));
    }

    {
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_dots(L""));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_dots(L"a"));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::is_dots(L"."));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::is_dots(L".."));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_dots(L"./"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_dots(L"../"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_dots(L"..."));
    }
}

static void TEST_ensure_dir_end()
{
    /* Each array that may grow needs one spare slot for the separator.
     * `"abc"` is four characters; writing `"abc/"` needs five. MSVC /GS
     * then aborts the process with no runner output.
     */
    {
        char dirname[] = "abc\0";

        filesystem_traits_m_t::ensure_dir_end(dirname);

        TEST_MS_EQ("abc/", dirname);
    }

    {
        char dirname[] = "abc/";

        filesystem_traits_m_t::ensure_dir_end(dirname);

        TEST_MS_EQ("abc/", dirname);
    }

    {
        char dirname[] = "abc\\def\0";

        filesystem_traits_m_t::ensure_dir_end(dirname);

        TEST_MS_EQ("abc\\def\\", dirname);
    }

    {
        wchar_t dirname[] = L"abc\0";

        filesystem_traits_w_t::ensure_dir_end(dirname);

        TEST_WS_EQ(L"abc/", dirname);
    }

    {
        wchar_t dirname[] = L"abc\\def\0";

        filesystem_traits_w_t::ensure_dir_end(dirname);

        TEST_WS_EQ(L"abc\\def\\", dirname);
    }
}

static void TEST_has_dir_end()
{
    {
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::has_dir_end(""));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::has_dir_end("abc"));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::has_dir_end("abc/"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::has_dir_end("abc\\"));
    }

    {
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::has_dir_end(L""));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::has_dir_end(L"abc"));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::has_dir_end(L"abc/"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::has_dir_end(L"abc\\"));
    }
}

static void TEST_remove_dir_end()
{
    {
        char dirname[] = "abc/";

        filesystem_traits_m_t::remove_dir_end(dirname);

        TEST_MS_EQ("abc", dirname);
    }

    {
        char dirname[] = "abc";

        filesystem_traits_m_t::remove_dir_end(dirname);

        TEST_MS_EQ("abc", dirname);
    }

    {
        wchar_t dirname[] = L"abc/";

        filesystem_traits_w_t::remove_dir_end(dirname);

        TEST_WS_EQ(L"abc", dirname);
    }
}

static void TEST_is_path_rooted()
{
    {
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_rooted(""));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_rooted("abc"));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_rooted("/abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_rooted("\\abc"));
    }

    {
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_path_rooted(L""));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_path_rooted(L"abc"));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::is_path_rooted(L"/abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_path_rooted(L"\\abc"));
    }
}

static void TEST_is_path_absolute()
{
    {
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_absolute("abc"));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_absolute("/abc"));
    }

    {
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_path_absolute(L"abc"));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::is_path_absolute(L"/abc"));
    }
}

static void TEST_is_path_name_separator()
{
    {
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_name_separator('/'));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_name_separator('\\'));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_name_separator('a'));
    }

    {
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::is_path_name_separator(L'/'));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_path_name_separator(L'\\'));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_path_name_separator(L'a'));
    }
}

static void TEST_PATH_SEPARATORS()
{
    {
        TEST_CHAR_EQ(';', filesystem_traits_m_t::path_separator());
        TEST_CHAR_EQ('/', filesystem_traits_m_t::path_name_separator());
    }

    {
        TEST_CHAR_EQ(L';', filesystem_traits_w_t::path_separator());
        TEST_CHAR_EQ(L'/', filesystem_traits_w_t::path_name_separator());
    }
}

static void TEST_pattern_all()
{
    TEST_MS_EQ("*", filesystem_traits_m_t::pattern_all());
    TEST_WS_EQ(L"*", filesystem_traits_w_t::pattern_all());
}

static void TEST_STAT_DATA_ATTRIBUTES()
{
    {
        WIN32_FIND_DATAA    fd;

        memset(&fd, 0, sizeof(fd));
        fd.dwFileAttributes = FILE_ATTRIBUTE_DIRECTORY;

        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_directory(&fd));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_file(&fd));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_readonly(&fd));
    }

    {
        WIN32_FIND_DATAA    fd;

        memset(&fd, 0, sizeof(fd));
        fd.dwFileAttributes = FILE_ATTRIBUTE_NORMAL;

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_directory(&fd));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_file(&fd));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_readonly(&fd));
    }

    {
        WIN32_FIND_DATAA    fd;

        memset(&fd, 0, sizeof(fd));
        fd.dwFileAttributes = FILE_ATTRIBUTE_READONLY;

        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_file(&fd));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_readonly(&fd));
    }

    {
        WIN32_FIND_DATAW    fd;

        memset(&fd, 0, sizeof(fd));
        fd.dwFileAttributes = FILE_ATTRIBUTE_DIRECTORY;

        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::is_directory(&fd));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_file(&fd));
    }
}

static void TEST_get_full_path_name_ppFile_IS_BASENAME_m()
{
    /* Rooted path: no WinInet connection is required.
     *
     * `fileName` has the same extent as `buff` because the function copies
     * `cchBuffer` characters from it, regardless of its length.
     */
    char const      fileName[64]    =   "/dir/name.ext";
    char            buff[64];
    char*           pFile   =   NULL;
    size_t const    n       =   filesystem_traits_m_t::get_full_path_name(
                                    NULL
                                ,   fileName
                                ,   STLSOFT_NUM_ELEMENTS(buff)
                                ,   buff
                                ,   &pFile
                                );

    XTESTS_REQUIRE(TEST_INT_GT(0, n));
    TEST_MS_EQ("/dir/name.ext", buff);

    {
        char const* sep     =   strrchr(buff, '/');
        char const* bsep    =   strrchr(buff, '\\');

        if (NULL == sep ||
            (NULL != bsep && bsep > sep))
        {
            sep = bsep;
        }

        XTESTS_REQUIRE(TEST_PTR_NOT_NULL(sep));
        TEST_PTR_NOT_NULL(pFile);
        TEST_PTR_EQ(sep + 1, pFile);
        TEST_PTR_NE(sep, pFile);

        if (NULL != pFile)
        {
            TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_name_separator(*pFile));
            TEST_MS_EQ("name.ext", pFile);
        }
    }
}

static void TEST_get_full_path_name_ppFile_IS_BASENAME_w()
{
    wchar_t const   fileName[64]    =   L"/dir/name.ext";
    wchar_t         buff[64];
    wchar_t*        pFile   =   NULL;
    size_t const    n       =   filesystem_traits_w_t::get_full_path_name(
                                    NULL
                                ,   fileName
                                ,   STLSOFT_NUM_ELEMENTS(buff)
                                ,   buff
                                ,   &pFile
                                );

    XTESTS_REQUIRE(TEST_INT_GT(0, n));
    TEST_WS_EQ(L"/dir/name.ext", buff);

    {
        wchar_t const*  sep     =   wcsrchr(buff, L'/');
        wchar_t const*  bsep    =   wcsrchr(buff, L'\\');

        if (NULL == sep ||
            (NULL != bsep && bsep > sep))
        {
            sep = bsep;
        }

        XTESTS_REQUIRE(TEST_PTR_NOT_NULL(sep));
        TEST_PTR_NOT_NULL(pFile);
        TEST_PTR_EQ(sep + 1, pFile);
        TEST_PTR_NE(sep, pFile);

        if (NULL != pFile)
        {
            TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_path_name_separator(*pFile));
            TEST_WS_EQ(L"name.ext", pFile);
        }
    }
}

/* A path with a trailing separator has an empty basename, so `*ppFile`
 * must be non-NULL and address the terminating NUL.
 *
 * `fileName_` has the same extent as `buff_` because the function copies
 * `cchBuffer` characters from it, regardless of its length.
 *
 * This is a macro so that failures are reported at the invoking line.
 */
#define TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(traits_t_, char_t_, path_)        \
                                                                                    \
    do                                                                              \
    {                                                                               \
        char_t_         fileName_[64]   =   path_;                                  \
        char_t_         buff_[64];                                                  \
        char_t_*        pFile_          =   NULL;                                   \
        size_t const    n_              =   traits_t_::get_full_path_name(          \
                                                NULL                                \
                                            ,   fileName_                           \
                                            ,   STLSOFT_NUM_ELEMENTS(buff_)         \
                                            ,   buff_                               \
                                            ,   &pFile_                             \
                                            );                                      \
                                                                                    \
        XTESTS_REQUIRE(TEST_INT_GT(0, n_));                                         \
        XTESTS_REQUIRE(TEST_INT_LT(STLSOFT_NUM_ELEMENTS(buff_), n_));               \
        TEST_CHAR_EQ(fileName_[n_ - 1], buff_[n_ - 1]);                             \
                                                                                    \
        TEST_PTR_NOT_NULL(pFile_);                                                  \
        TEST_PTR_EQ(&buff_[0] + n_, pFile_);                                        \
        if (NULL != pFile_)                                                         \
        {                                                                           \
            TEST_CHAR_EQ(static_cast<char_t_>('\0'), *pFile_);                      \
        }                                                                           \
    } while (0)

static void TEST_get_full_path_name_ppFile_IS_EMPTY_BASENAME_WHEN_TRAILING_SEPARATOR_m()
{
    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(filesystem_traits_m_t, char, "/");
    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(filesystem_traits_m_t, char, "/dir/name/");
    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(filesystem_traits_m_t, char, "\\dir\\name\\");
}

static void TEST_get_full_path_name_ppFile_IS_EMPTY_BASENAME_WHEN_TRAILING_SEPARATOR_w()
{
    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(filesystem_traits_w_t, wchar_t, L"/");
    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(filesystem_traits_w_t, wchar_t, L"/dir/name/");
    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(filesystem_traits_w_t, wchar_t, L"\\dir\\name\\");
}

#undef TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_

static void TEST_get_full_path_name_ppFile_IS_NULL_WHEN_PATH_NOT_WRITTEN_m()
{
    /* size probe */
    {
        char            sentinel;
        char*           pFile   =   &sentinel;
        size_t const n  =   filesystem_traits_m_t::get_full_path_name(
                                        NULL
                                    ,   "/dir/name.ext"
                                    ,   0
                                    ,   static_cast<char*>(NULL)
                                    ,   &pFile
                                    );

        TEST_INT_GT(0, n);
        TEST_PTR_NULL(pFile);
    }

    /* insufficient buffer; zeroed so that it is always NUL-terminated */
    {
        char            sentinel;
        char            buff[64] =  { 0 };
        char*           pFile   =   &sentinel;

        filesystem_traits_m_t::get_full_path_name(
                                        NULL
                                    ,   "/dir/name.ext"
                                    ,   6
                                    ,   buff
                                    ,   &pFile
                                    );

        TEST_PTR_NULL(pFile);
    }
}

static void TEST_get_full_path_name_ppFile_IS_NULL_WHEN_PATH_NOT_WRITTEN_w()
{
    /* size probe */
    {
        wchar_t         sentinel;
        wchar_t*        pFile   =   &sentinel;
        size_t const n  =   filesystem_traits_w_t::get_full_path_name(
                                        NULL
                                    ,   L"/dir/name.ext"
                                    ,   0
                                    ,   static_cast<wchar_t*>(NULL)
                                    ,   &pFile
                                    );

        TEST_INT_GT(0, n);
        TEST_PTR_NULL(pFile);
    }

    /* insufficient buffer; zeroed so that it is always NUL-terminated */
    {
        wchar_t         sentinel;
        wchar_t         buff[64] =  { 0 };
        wchar_t*        pFile   =   &sentinel;

        filesystem_traits_w_t::get_full_path_name(
                                        NULL
                                    ,   L"/dir/name.ext"
                                    ,   6
                                    ,   buff
                                    ,   &pFile
                                    );

        TEST_PTR_NULL(pFile);
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

