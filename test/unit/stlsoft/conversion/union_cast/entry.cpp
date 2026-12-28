/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/conversion/union_cast/entry.cpp
 *
 * Purpose: Unit-tests for `stlsoft/conversion/union_cast.hpp`.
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

#include <stlsoft/conversion/union_cast.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_union_cast_INT_IDENTITY();
    static void TEST_union_cast_WCHAR_PTR_TO_CHAR_PTR();
    static void TEST_union_cast_sint16_t_TO_uint16_t();
    static void TEST_union_cast_EMPTY_STRUCT_PTR();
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
        XTESTS_RUN_CASE(TEST_union_cast_INT_IDENTITY);
        XTESTS_RUN_CASE(TEST_union_cast_WCHAR_PTR_TO_CHAR_PTR);
        XTESTS_RUN_CASE(TEST_union_cast_sint16_t_TO_uint16_t);
        XTESTS_RUN_CASE(TEST_union_cast_EMPTY_STRUCT_PTR);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    struct struct1
    {
    } s1;

    struct struct2
    {
    };

static void TEST_union_cast_INT_IDENTITY()
{
    int f = 10;
    int t = stlsoft::union_cast<int>(f);

    TEST_INT_EQ(10, t);
}

static void TEST_union_cast_WCHAR_PTR_TO_CHAR_PTR()
{
    wchar_t const*  ws  =   L"0";
    char const*     mbs =   stlsoft::union_cast<char const*>(ws);

    TEST_PTR_EQ(static_cast<void const*>(ws), static_cast<void const*>(mbs));
}

static void TEST_union_cast_sint16_t_TO_uint16_t()
{
    stlsoft::sint16_t   f   =   10;
    stlsoft::uint16_t   t   =   stlsoft::union_cast<stlsoft::uint16_t>(f);

    TEST_INT_EQ(10, t);
}

static void TEST_union_cast_EMPTY_STRUCT_PTR()
{
    struct1 const*  f   =   &s1;
    struct2 const*  t   =   stlsoft::union_cast<struct2 const*>(f);

    TEST_PTR_EQ(static_cast<void const*>(f), static_cast<void const*>(t));
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

