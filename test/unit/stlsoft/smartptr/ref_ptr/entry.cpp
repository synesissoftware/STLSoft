/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/smartptr/ref_ptr/entry.cpp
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

#include <stlsoft/smartptr/ref_ptr.hpp>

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

    struct counted_int
    {
        int     value;
        long    refs;

        explicit counted_int(int v)
            : value(v)
            , refs(1)
        {}

        void AddRef()
        {
            ++refs;
        }

        void Release()
        {
            if (0 == --refs)
            {
                delete this;
            }
        }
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

std::ostream&
operator <<(
    std::ostream&       stm
,   counted_int const&  value
)
{
    stm << value.value;

    return stm;
}

static void TEST_STREAM_INSERTION()
{
    stlsoft::ref_ptr<counted_int> const ptr = stlsoft::ref_ptr<counted_int>::own(new counted_int(7));
    std::ostringstream                  stm;

    stm << ptr;

    TEST_MS_EQ("7", stm.str().c_str());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

