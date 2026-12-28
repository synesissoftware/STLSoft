/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/conversion/integer_to_string/integer_to_string/entry.cpp
 *
 * Purpose: Unit tests for deprecated `stlsoft::integer_to_string()`.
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

#include <stlsoft/conversion/integer_to_string/integer_to_string.hpp>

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

    static void TEST_ARRAY_FORM();
    static void TEST_LENGTH_AND_N();
    static void TEST_POINTER_LENGTH();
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
        XTESTS_RUN_CASE(TEST_ARRAY_FORM);
        XTESTS_RUN_CASE(TEST_LENGTH_AND_N);
        XTESTS_RUN_CASE(TEST_POINTER_LENGTH);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_ARRAY_FORM()
{
#ifdef STLSOFT_CF_STATIC_ARRAY_SIZE_DETERMINATION_SUPPORT
    {
        char                sz[21];
        char const* const   s = stlsoft::integer_to_string(sz, 0);

        TEST_MS_EQ("0", s);
    }

    {
        char                sz[21];
        char const* const   s = stlsoft::integer_to_string(sz, -123);

        TEST_MS_EQ("-123", s);
    }

    {
        char                sz[21];
        char const* const   s = stlsoft::integer_to_string(sz, +123);

        TEST_MS_EQ("123", s);
    }
#endif /* STLSOFT_CF_STATIC_ARRAY_SIZE_DETERMINATION_SUPPORT */
}

static void TEST_LENGTH_AND_N()
{
    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), 0, &n);

        TEST_INT_EQ(1u, n);
        TEST_MS_EQ("0", s);
    }

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), -123, &n);

        TEST_INT_EQ(4u, n);
        TEST_MS_EQ("-123", s);
    }

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), +123, &n);

        TEST_INT_EQ(3u, n);
        TEST_MS_EQ("123", s);
    }
}

static void TEST_POINTER_LENGTH()
{
    {
        char                sz[21];
        char const* const   s = stlsoft::integer_to_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), 0);

        TEST_MS_EQ("0", s);
    }

    {
        char                sz[21];
        char const* const   s = stlsoft::integer_to_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), -123);

        TEST_MS_EQ("-123", s);
    }

    {
        char                sz[21];
        char const* const   s = stlsoft::integer_to_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), +123);

        TEST_MS_EQ("123", s);
    }

    {
        char                    sz[21];
        unsigned int const      value = 123u;
        char const* const       s = stlsoft::integer_to_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value);

        TEST_MS_EQ("123", s);
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

