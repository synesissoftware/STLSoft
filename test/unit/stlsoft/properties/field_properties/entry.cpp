/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/properties/field_properties/entry.cpp
 *
 * Purpose: Compile-verified test for component header.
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

#include <stlsoft/properties/field_properties.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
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

    static void TEST_compile_and_link(void);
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
        XTESTS_RUN_CASE(TEST_compile_and_link);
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

    class Box
    {
    public:
        Box()
            : value(42)
        {}

        stlsoft::field_property_get<int, int, Box> value;
    };
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_compile_and_link(void)
{
    TEST_PASSED();
}

static void TEST_STREAM_INSERTION()
{
    Box const                                   box;
    int                                         externalValue = 9;
    stlsoft::field_property_get_external<int, int> external(externalValue);
    std::ostringstream                          stm;

    stm << box.value;
    stm << external;

    TEST_MS_EQ("429", stm.str().c_str());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

