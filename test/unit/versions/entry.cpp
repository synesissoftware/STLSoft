/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/versions/entry.cpp
 *
 * Purpose: Unit-tests for versions
 *
 * Created: 23rd August 2025
 * Updated: 3rd January 2027
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <stlsoft/stlsoft.h>
#include <platformstl/platformstl.h>
#if 0
#elif defined(PLATFORMSTL_OS_IS_UNIX)

# include <unixstl/unixstl.h>
#elif defined(PLATFORMSTL_OS_IS_WINDOWS)

# include <comstl/comstl.h>
# include <winstl/winstl.h>
#endif
#ifdef STLSOFT_HAS_ACE
# include <acestl/acestl.hpp>
#endif
#ifdef STLSOFT_HAS_ATL
# include <atlstl/atlstl.hpp>
#endif
#ifdef STLSOFT_HAS_MFC
# include <mfcstl/mfcstl.hpp>
#endif

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

/* STLSoft header files */

/* Standard C++ header files */

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST__STLSOFT_VER();
#ifdef STLSOFT_HAS_ACE
    static void TEST__ACESTL_VER();
#endif
#ifdef STLSOFT_HAS_ATL
    static void TEST__ATLSTL_VER();
#endif
    static void TEST__PLATFORMSTL_VER();
#if 0
#elif defined(PLATFORMSTL_OS_IS_UNIX)

    static void TEST__UNIXSTL_VER();
#elif defined(PLATFORMSTL_OS_IS_WINDOWS)

    static void TEST__COMSTL_VER();
    static void TEST__WINSTL_VER();
#endif
#ifdef STLSOFT_HAS_MFC

    static void TEST__MFCSTL_VER();
#endif
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main
 */

int main(int argc, char **argv)
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("test.unit.versions", verbosity))
    {
        XTESTS_RUN_CASE(TEST__STLSOFT_VER);
#ifdef STLSOFT_HAS_ACE
        XTESTS_RUN_CASE(TEST__ACESTL_VER);
#endif
#ifdef STLSOFT_HAS_ATL
        XTESTS_RUN_CASE(TEST__ATLSTL_VER);
#endif
        XTESTS_RUN_CASE(TEST__PLATFORMSTL_VER);
#if 0
#elif defined(PLATFORMSTL_OS_IS_UNIX)

        XTESTS_RUN_CASE(TEST__UNIXSTL_VER);
#elif defined(PLATFORMSTL_OS_IS_WINDOWS)

        XTESTS_RUN_CASE(TEST__COMSTL_VER);
        XTESTS_RUN_CASE(TEST__WINSTL_VER);
#endif
#ifdef STLSOFT_HAS_MFC
        XTESTS_RUN_CASE(TEST__MFCSTL_VER);
#endif

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST__STLSOFT_VER()
{
	TEST_INT_EQ(_STLSOFT_VER_1_12_0_A02, _STLSOFT_VER);
}
#ifdef STLSOFT_HAS_ACE

static void TEST__ACESTL_VER()
{
    TEST_INT_EQ(_ACESTL_VER_1_2_2, _ACESTL_VER);
}
#endif
#ifdef STLSOFT_HAS_ATL

static void TEST__ATLSTL_VER()
{
    TEST_INT_EQ(_ATLSTL_VER_1_7_2, _ATLSTL_VER);
}
#endif

static void TEST__PLATFORMSTL_VER()
{
	TEST_INT_EQ(_PLATFORMSTL_VER_1_10_0, _PLATFORMSTL_VER);
}

#if 0
#elif defined(PLATFORMSTL_OS_IS_UNIX)

static void TEST__UNIXSTL_VER()
{
	TEST_INT_EQ(_UNIXSTL_VER_1_8_6, _UNIXSTL_VER);
}
#elif defined(PLATFORMSTL_OS_IS_WINDOWS)

static void TEST__COMSTL_VER()
{
	TEST_INT_EQ(_COMSTL_VER_1_10_5, _COMSTL_VER);
}

static void TEST__WINSTL_VER()
{
	TEST_INT_EQ(_WINSTL_VER_1_13_1, _WINSTL_VER);
}
#endif
#ifdef STLSOFT_HAS_MFC

static void TEST__MFCSTL_VER()
{
    TEST_INT_EQ(_MFCSTL_VER_1_6_2, _MFCSTL_VER);
}
#endif

} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

