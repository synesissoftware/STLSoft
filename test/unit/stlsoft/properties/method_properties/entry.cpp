/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/properties/method_properties/entry.cpp
 *
 * Purpose: Unit-tests for `stlsoft/properties/method_properties`.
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

#include <stlsoft/properties/method_properties.hpp>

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

    static void test_properties_compile(void);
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
        XTESTS_RUN_CASE(test_properties_compile);
        XTESTS_RUN_CASE(TEST_STREAM_INSERTION);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * types
 */

namespace {

    class Host
    {
    public:
        Host()
            : m_n(42)
            , m_e(7)
        {}

        int get_n() const
        {
            return m_n;
        }

        void set_n(int n)
        {
            m_n = n;
        }

        void set_e(int n)
        {
            m_e = n;
        }

        int get_e() const
        {
            return m_e;
        }

        STLSOFT_METHOD_PROPERTY_GET(int, int, Host, get_n, Number);
        STLSOFT_METHOD_PROPERTY_GETSET(int, int, int, Host, get_n, set_n, Mutable);
        STLSOFT_METHOD_PROPERTY_GET_EXTERNAL(int, Host, get_e, External);
        STLSOFT_METHOD_PROPERTY_GETSET_EXTERNAL(int, int, Host, get_e, set_e, ExternalSet);

    private:
        int m_n;
        int m_e;
    };
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void test_properties_compile()
{
    TEST_BOOLEAN_TRUE(true);
}

static void TEST_STREAM_INSERTION()
{
    Host const          host;
    std::ostringstream  stm;

    stm << host.Number;
    stm << host.Mutable;
    stm << host.External;
    stm << host.ExternalSet;

    TEST_MS_EQ("424277", stm.str().c_str());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

