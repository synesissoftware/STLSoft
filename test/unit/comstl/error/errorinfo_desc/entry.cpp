/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/comstl/error/errorinfo_desc/entry.cpp
 *
 * Purpose: Unit-tests for `comstl::errorinfo_desc`.
 *
 * Created: 6th December 2026
 * Updated: 6th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <comstl/error/errorinfo_desc.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <sstream>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_STREAM_INSERTION(void);
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("test.unit.comstl.error.errorinfo_desc", verbosity))
    {
        XTESTS_RUN_CASE(TEST_STREAM_INSERTION);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_STREAM_INSERTION()
{
    comstl::errorinfo_desc const                        ed;
    STLSOFT_NS_QUAL_STD(basic_ostringstream)<TCHAR>     stm;

    stm << ed;

    TEST_MS_EQ(ed.c_str(), stm.str().c_str());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

