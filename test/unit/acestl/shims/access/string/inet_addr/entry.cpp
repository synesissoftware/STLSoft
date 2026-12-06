/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/acestl/shims/access/string/inet_addr/entry.cpp
 *
 * Purpose: Unit-tests for string-access-shims for `ACE_INET_Addr`.
 *
 * Created: 9th August 2026
 * Updated: 6th December 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <acestl/shims/access/string/inet_addr.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* ACE header files */
#include <ace/INET_Addr.h>

/* Standard C++ header files */
#include <sstream>

/* Standard C header files */
#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_calls_possible(void);
    static void TEST_loopback_addr(void);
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

    if (XTESTS_START_RUNNER(__FILE__, verbosity))
    {
        XTESTS_RUN_CASE(TEST_calls_possible);
        XTESTS_RUN_CASE(TEST_loopback_addr);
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

static void TEST_calls_possible()
{
    ACE_INET_Addr const addr;

    stlsoft::c_str_data_a(addr);
    stlsoft::c_str_data(addr);

    stlsoft::c_str_len_a(addr);
    stlsoft::c_str_len(addr);

    stlsoft::c_str_ptr_a(addr);
    stlsoft::c_str_ptr(addr);

    stlsoft::c_str_ptr_null_a(addr);
    stlsoft::c_str_ptr_null(addr);

    TEST_PASSED();
}

static void TEST_loopback_addr()
{
    ACE_INET_Addr addr;

    TEST_INT_EQ(0, addr.set(static_cast<u_short>(0), INADDR_LOOPBACK));

    stlsoft::basic_shim_string<char> const s = stlsoft::c_str_ptr_a(addr);

    TEST_BOOLEAN_TRUE(s.size() > 0u);
    TEST_BOOLEAN_TRUE(::strstr(s.data(), "127.0.0.1") != NULL);
}

static void TEST_STREAM_INSERTION()
{
    ACE_INET_Addr addr;

    TEST_INT_EQ(0, addr.set(static_cast<u_short>(0), INADDR_LOOPBACK));

    std::ostringstream stm;

    stm << addr;

    TEST_BOOLEAN_TRUE(::strstr(stm.str().c_str(), "127.0.0.1") != NULL);
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

