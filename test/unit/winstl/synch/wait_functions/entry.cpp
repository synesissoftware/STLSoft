/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/synch/wait_functions/entry.cpp
 *
 * Purpose: Unit-tests for `winstl/synch/wait_functions.hpp`.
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

/* MSVC binds the wait_functions.hpp get_synch_handle() verifier to the
 * overload set visible when that template is defined, so the type shims
 * must be included first.
 */
#include <winstl/synch/event.hpp>
#include <winstl/synch/process_mutex.hpp>
#include <winstl/synch/semaphore.hpp>
#include <winstl/synch/wait_functions.hpp>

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

    static void TEST_wait_for_multiple_objects_DUPLICATE_HANDLE();
    static void TEST_wait_for_multiple_objects_EIGHT_EVENTS();
    static void TEST_wait_for_multiple_objects_EVENTS_SIGNALLED();
    static void TEST_wait_for_multiple_objects_EVENTS_TIMEOUT();
    static void TEST_wait_for_multiple_objects_HANDLE_AND_EVENT();
    static void TEST_wait_for_multiple_objects_MUTEX_AND_SEMAPHORE();
    static void TEST_wait_for_multiple_objects_THREE_EVENTS();
    static void TEST_wait_for_multiple_objects_TWO_MUTEXES();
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
        XTESTS_RUN_CASE(TEST_wait_for_multiple_objects_DUPLICATE_HANDLE);
        XTESTS_RUN_CASE(TEST_wait_for_multiple_objects_EIGHT_EVENTS);
        XTESTS_RUN_CASE(TEST_wait_for_multiple_objects_EVENTS_SIGNALLED);
        XTESTS_RUN_CASE(TEST_wait_for_multiple_objects_EVENTS_TIMEOUT);
        XTESTS_RUN_CASE(TEST_wait_for_multiple_objects_HANDLE_AND_EVENT);
        XTESTS_RUN_CASE(TEST_wait_for_multiple_objects_MUTEX_AND_SEMAPHORE);
        XTESTS_RUN_CASE(TEST_wait_for_multiple_objects_THREE_EVENTS);
        XTESTS_RUN_CASE(TEST_wait_for_multiple_objects_TWO_MUTEXES);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_wait_for_multiple_objects_DUPLICATE_HANDLE()
{
    winstl::process_mutex   mx;
    DWORD const             r = winstl::wait_for_multiple_objects(mx, mx, true, 10);

    TEST_INT_EQ(static_cast<int>(WAIT_FAILED), static_cast<int>(r));
    TEST_INT_EQ(static_cast<int>(ERROR_INVALID_PARAMETER), static_cast<int>(::GetLastError()));
}

static void TEST_wait_for_multiple_objects_EIGHT_EVENTS()
{
    winstl::event   ev0(true, true);
    winstl::event   ev1(true, true);
    winstl::event   ev2(true, true);
    winstl::event   ev3(true, true);
    winstl::event   ev4(true, true);
    winstl::event   ev5(true, true);
    winstl::event   ev6(true, true);
    winstl::event   ev7(true, true);
    DWORD const     r = winstl::wait_for_multiple_objects(ev0, ev1, ev2, ev3, ev4, ev5, ev6, ev7, true, 10);

    TEST_INT_EQ(static_cast<int>(WAIT_OBJECT_0), static_cast<int>(r));
}

static void TEST_wait_for_multiple_objects_EVENTS_SIGNALLED()
{
    winstl::event   ev1(true, true);
    winstl::event   ev2(true, true);
    DWORD const     r = winstl::wait_for_multiple_objects(ev1, ev2, false, 0);

    TEST_INT_EQ_ANY_OF2(static_cast<int>(WAIT_OBJECT_0), static_cast<int>(WAIT_OBJECT_0 + 1), static_cast<int>(r));
}

static void TEST_wait_for_multiple_objects_EVENTS_TIMEOUT()
{
    winstl::event   ev1(true, false);
    winstl::event   ev2(true, false);
    DWORD const     r = winstl::wait_for_multiple_objects(ev1, ev2, true, 10);

    TEST_INT_EQ(static_cast<int>(WAIT_TIMEOUT), static_cast<int>(r));
}

static void TEST_wait_for_multiple_objects_HANDLE_AND_EVENT()
{
    winstl::event   ev1(true, true);
    winstl::event   ev2(true, true);
    HANDLE          h = winstl::get_synch_handle(ev1);
    DWORD const     r = winstl::wait_for_multiple_objects(h, ev2, true, 10);

    TEST_INT_EQ(static_cast<int>(WAIT_OBJECT_0), static_cast<int>(r));
}

static void TEST_wait_for_multiple_objects_MUTEX_AND_SEMAPHORE()
{
    winstl::process_mutex   mx;
    winstl::semaphore       sem(1, 10);
    DWORD const             r = winstl::wait_for_multiple_objects(mx, sem, true, 10);

    TEST_INT_EQ(static_cast<int>(WAIT_OBJECT_0), static_cast<int>(r));

    mx.unlock();
}

static void TEST_wait_for_multiple_objects_THREE_EVENTS()
{
    winstl::event   ev1(true, true);
    winstl::event   ev2(true, true);
    winstl::event   ev3(true, true);
    DWORD const     r = winstl::wait_for_multiple_objects(ev1, ev2, ev3, true, 10);

    TEST_INT_EQ(static_cast<int>(WAIT_OBJECT_0), static_cast<int>(r));
}

static void TEST_wait_for_multiple_objects_TWO_MUTEXES()
{
    winstl::process_mutex   mx1;
    winstl::process_mutex   mx2;
    DWORD const             r = winstl::wait_for_multiple_objects(mx1, mx2, true, 10);

    TEST_INT_EQ(static_cast<int>(WAIT_OBJECT_0), static_cast<int>(r));

    mx1.unlock();
    mx2.unlock();
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

