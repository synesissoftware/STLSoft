/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/winstl/filesystem/findfile_sequence/entry.cpp
 *
 * Purpose: Component tests for `winstl::basic_findfile_sequence`.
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

#include <winstl/filesystem/findfile_sequence.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>
#include <winstl/filesystem/filesystem_traits.hpp>

/* Standard C++ header files */
#include <set>
#include <sstream>
#include <string>

/* Standard C header files */
#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_findfile_sequence_a_DIRECTORY_DIRECTORIES();
    static void TEST_findfile_sequence_a_DIRECTORY_FILES();
    static void TEST_findfile_sequence_a_DIRECTORY_MULTI_PATTERN();
    static void TEST_findfile_sequence_a_MULTI_PATTERN();
    static void TEST_findfile_sequence_a_PATTERN();
    static void TEST_findfile_sequence_a_PATTERN_RELATIVE_PATH();
    static void TEST_findfile_sequence_EMPTY_MATCH();
    static void TEST_findfile_sequence_INCLUDE_DOTS();
    static void TEST_findfile_sequence_STREAM_INSERTION();
    static void TEST_findfile_sequence_w_DIRECTORY_FILES();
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
        XTESTS_RUN_CASE(TEST_findfile_sequence_a_DIRECTORY_DIRECTORIES);
        XTESTS_RUN_CASE(TEST_findfile_sequence_a_DIRECTORY_FILES);
        XTESTS_RUN_CASE(TEST_findfile_sequence_a_DIRECTORY_MULTI_PATTERN);
        XTESTS_RUN_CASE(TEST_findfile_sequence_a_MULTI_PATTERN);
        XTESTS_RUN_CASE(TEST_findfile_sequence_a_PATTERN);
        XTESTS_RUN_CASE(TEST_findfile_sequence_a_PATTERN_RELATIVE_PATH);
        XTESTS_RUN_CASE(TEST_findfile_sequence_EMPTY_MATCH);
        XTESTS_RUN_CASE(TEST_findfile_sequence_INCLUDE_DOTS);
        XTESTS_RUN_CASE(TEST_findfile_sequence_STREAM_INSERTION);
        XTESTS_RUN_CASE(TEST_findfile_sequence_w_DIRECTORY_FILES);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    typedef winstl::filesystem_traits<char>     traits_a_t;
    typedef winstl::filesystem_traits<wchar_t>  traits_w_t;

static
bool
create_empty_file_a_(
    char const* path
)
{
    HANDLE const h = ::CreateFileA(
        path
    ,   GENERIC_WRITE
    ,   0
    ,   NULL
    ,   CREATE_ALWAYS
    ,   FILE_ATTRIBUTE_NORMAL
    ,   NULL
    );

    if (INVALID_HANDLE_VALUE == h)
    {
        return false;
    }

    ::CloseHandle(h);

    return true;
}

static
void
join_path_a_(
    char*       dest
,   size_t      cchDest
,   char const* dir
,   char const* name
)
{
    size_t const cchDir = ::strlen(dir);

    STLSOFT_ASSERT(cchDir + 1 + ::strlen(name) < cchDest);

    ::memcpy(dest, dir, cchDir + 1);

    if (0 != cchDir &&
        '\\' != dest[cchDir - 1] &&
        '/' != dest[cchDir - 1])
    {
        dest[cchDir] = '\\';
        dest[cchDir + 1] = '\0';
    }

    {
        size_t const cchUsed = ::strlen(dest);

        ::memcpy(dest + cchUsed, name, ::strlen(name) + 1);
    }

    STLSOFT_SUPPRESS_UNUSED(cchDest);
}

class fixture_
{
public:
    fixture_()
        : m_ok(false)
    {
        char    tempPath[1 + MAX_PATH];
        DWORD   cch;

        m_dir[0] = '\0';
        m_fileA[0] = '\0';
        m_fileB[0] = '\0';
        m_subdir[0] = '\0';

        cch = ::GetTempPathA(STLSOFT_NUM_ELEMENTS(tempPath), tempPath);

        if (0 == cch ||
            cch >= STLSOFT_NUM_ELEMENTS(tempPath))
        {
            return;
        }

        if (0 == ::GetTempFileNameA(tempPath, "ffs", 0, m_dir))
        {
            return;
        }

        ::DeleteFileA(m_dir);

        if (!traits_a_t::create_directory(m_dir))
        {
            m_dir[0] = '\0';

            return;
        }

        join_path_a_(m_fileA, STLSOFT_NUM_ELEMENTS(m_fileA), m_dir, "a.txt");
        join_path_a_(m_fileB, STLSOFT_NUM_ELEMENTS(m_fileB), m_dir, "b.dat");
        join_path_a_(m_subdir, STLSOFT_NUM_ELEMENTS(m_subdir), m_dir, "subdir");

        if (!create_empty_file_a_(m_fileA) ||
            !create_empty_file_a_(m_fileB) ||
            !traits_a_t::create_directory(m_subdir))
        {
            cleanup_();

            return;
        }

        m_ok = true;
    }

    ~fixture_()
    {
        cleanup_();
    }

    bool ok() const
    {
        return m_ok;
    }

    char const* dir() const
    {
        return m_dir;
    }

private:
    void cleanup_()
    {
        if ('\0' != m_fileA[0])
        {
            traits_a_t::delete_file(m_fileA);
        }
        if ('\0' != m_fileB[0])
        {
            traits_a_t::delete_file(m_fileB);
        }
        if ('\0' != m_subdir[0])
        {
            traits_a_t::remove_directory(m_subdir);
        }
        if ('\0' != m_dir[0])
        {
            traits_a_t::remove_directory(m_dir);
        }

        m_ok = false;
        m_dir[0] = '\0';
        m_fileA[0] = '\0';
        m_fileB[0] = '\0';
        m_subdir[0] = '\0';
    }

    bool    m_ok;
    char    m_dir[1 + MAX_PATH];
    char    m_fileA[1 + MAX_PATH];
    char    m_fileB[1 + MAX_PATH];
    char    m_subdir[1 + MAX_PATH];
};

static void TEST_findfile_sequence_a_DIRECTORY_DIRECTORIES()
{
    fixture_ fixture;

    TEST_BOOLEAN_TRUE(fixture.ok());

    winstl::findfile_sequence_a directories(
        fixture.dir()
    ,   "*.*"
    ,   winstl::findfile_sequence_a::directories
    );
    size_t                      n = 0;

    for (winstl::findfile_sequence_a::const_iterator b = directories.begin(); b != directories.end(); ++b)
    {
        TEST_BOOLEAN_TRUE(traits_a_t::file_exists((*b).get_path()));
        TEST_BOOLEAN_TRUE(traits_a_t::is_directory((*b).get_path()));
        TEST_BOOLEAN_TRUE((*b).is_directory());
        TEST_MS_EQ("subdir", (*b).get_filename());

        ++n;
    }

    TEST_INT_EQ(1u, n);
}

static void TEST_findfile_sequence_a_DIRECTORY_FILES()
{
    fixture_                    fixture;
    std::set<std::string>       names;

    TEST_BOOLEAN_TRUE(fixture.ok());

    winstl::findfile_sequence_a files(
        fixture.dir()
    ,   "*.*"
    ,   winstl::findfile_sequence_a::files
    );

    for (winstl::findfile_sequence_a::const_iterator b = files.begin(); b != files.end(); ++b)
    {
        TEST_BOOLEAN_TRUE(traits_a_t::file_exists((*b).get_path()));
        TEST_BOOLEAN_TRUE(traits_a_t::is_file((*b).get_path()));
        TEST_BOOLEAN_TRUE((*b).is_file());

        names.insert((*b).get_filename());
    }

    TEST_INT_EQ(2u, names.size());
    TEST_BOOLEAN_TRUE(0 != names.count("a.txt"));
    TEST_BOOLEAN_TRUE(0 != names.count("b.dat"));
}

static void TEST_findfile_sequence_a_DIRECTORY_MULTI_PATTERN()
{
    fixture_                    fixture;
    std::set<std::string>       names;

    TEST_BOOLEAN_TRUE(fixture.ok());

    winstl::findfile_sequence_a files(
        fixture.dir()
    ,   "*.txt|*.dat"
    ,   '|'
    ,   winstl::findfile_sequence_a::files
    );

    for (winstl::findfile_sequence_a::const_iterator b = files.begin(); b != files.end(); ++b)
    {
        TEST_BOOLEAN_TRUE(traits_a_t::file_exists((*b).get_path()));
        TEST_BOOLEAN_TRUE((*b).is_file());

        names.insert((*b).get_filename());
    }

    TEST_INT_EQ(2u, names.size());
    TEST_BOOLEAN_TRUE(0 != names.count("a.txt"));
    TEST_BOOLEAN_TRUE(0 != names.count("b.dat"));
}

static void TEST_findfile_sequence_a_MULTI_PATTERN()
{
    winstl::findfile_sequence_a files(
        "*.*"
    ,   '|'
    ,   winstl::findfile_sequence_a::files
    );

    for (winstl::findfile_sequence_a::const_iterator b = files.begin(); b != files.end(); ++b)
    {
        TEST_BOOLEAN_TRUE(traits_a_t::file_exists((*b).get_path()));
        TEST_BOOLEAN_TRUE(traits_a_t::is_file((*b).get_path()));
    }
}

static void TEST_findfile_sequence_a_PATTERN()
{
    winstl::findfile_sequence_a files("*.*");

    for (winstl::findfile_sequence_a::const_iterator b = files.begin(); b != files.end(); ++b)
    {
        TEST_BOOLEAN_TRUE(traits_a_t::file_exists((*b).get_path()));
    }
}

static void TEST_findfile_sequence_a_PATTERN_RELATIVE_PATH()
{
    winstl::findfile_sequence_a files(
        "*.*"
    ,   winstl::findfile_sequence_a::relativePath
    );

    for (winstl::findfile_sequence_a::const_iterator b = files.begin(); b != files.end(); ++b)
    {
        TEST_BOOLEAN_TRUE(traits_a_t::file_exists((*b).get_path()));
        TEST_BOOLEAN_FALSE(traits_a_t::is_path_absolute((*b).get_path()));
    }
}

static void TEST_findfile_sequence_EMPTY_MATCH()
{
    fixture_ fixture;

    TEST_BOOLEAN_TRUE(fixture.ok());

    winstl::findfile_sequence_a files(
        fixture.dir()
    ,   "*.nomatch"
    ,   winstl::findfile_sequence_a::files
    );

    TEST_BOOLEAN_TRUE(files.empty());
    TEST_BOOLEAN_TRUE(files.begin() == files.end());
}

static void TEST_findfile_sequence_INCLUDE_DOTS()
{
    fixture_                    fixture;
    std::set<std::string>       names;

    TEST_BOOLEAN_TRUE(fixture.ok());

    winstl::findfile_sequence_a directories(
        fixture.dir()
    ,   "*.*"
    ,   winstl::findfile_sequence_a::directories | winstl::findfile_sequence_a::includeDots
    );

    for (winstl::findfile_sequence_a::const_iterator b = directories.begin(); b != directories.end(); ++b)
    {
        TEST_BOOLEAN_TRUE((*b).is_directory());

        names.insert((*b).get_filename());
    }

    TEST_BOOLEAN_TRUE(0 != names.count("."));
    TEST_BOOLEAN_TRUE(0 != names.count(".."));
    TEST_BOOLEAN_TRUE(0 != names.count("subdir"));
}

static void TEST_findfile_sequence_STREAM_INSERTION()
{
    fixture_ fixture;

    TEST_BOOLEAN_TRUE(fixture.ok());

    winstl::findfile_sequence_a const ffs(
        fixture.dir()
    ,   "*.*"
    ,   winstl::findfile_sequence_a::files | winstl::findfile_sequence_a::directories
    );

    TEST_BOOLEAN_FALSE(ffs.empty());

    std::ostringstream stm;

    stm << *ffs.begin();

    TEST_MS_EQ((*ffs.begin()).get_path(), stm.str().c_str());
}

static void TEST_findfile_sequence_w_DIRECTORY_FILES()
{
    fixture_                        fixture;
    wchar_t                         wdir[1 + MAX_PATH];
    std::set<std::wstring>          names;
    int                             cch;

    TEST_BOOLEAN_TRUE(fixture.ok());

    cch = ::MultiByteToWideChar(
        CP_ACP
    ,   0
    ,   fixture.dir()
    ,   -1
    ,   wdir
    ,   STLSOFT_NUM_ELEMENTS(wdir)
    );

    TEST_BOOLEAN_TRUE(0 != cch);

    winstl::findfile_sequence_w files(
        wdir
    ,   L"*.*"
    ,   winstl::findfile_sequence_w::files
    );

    for (winstl::findfile_sequence_w::const_iterator b = files.begin(); b != files.end(); ++b)
    {
        TEST_BOOLEAN_TRUE(traits_w_t::file_exists((*b).get_path()));
        TEST_BOOLEAN_TRUE((*b).is_file());

        names.insert((*b).get_filename());
    }

    TEST_INT_EQ(2u, names.size());
    TEST_BOOLEAN_TRUE(0 != names.count(L"a.txt"));
    TEST_BOOLEAN_TRUE(0 != names.count(L"b.dat"));
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

