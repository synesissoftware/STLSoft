/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/winstl/system/environment_block/entry.cpp
 *
 * Purpose: Component-tests for `system/environment_block`.
 *
 * Created: 9th August 2026
 * Updated: 29th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <winstl/system/environment_block.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <string>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_CHILD_PROCESS_CASE_INSENSITIVITY();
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
        XTESTS_RUN_CASE(TEST_CHILD_PROCESS_CASE_INSENSITIVITY);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

/* The block has no lookup of its own, so its names are looked up by a child
 * process that is given the block as its environment. The child exits with
 * 17 when the differently-cased name yields the value, and 18 otherwise.
 */
static void TEST_CHILD_PROCESS_CASE_INSENSITIVITY()
{
    char windowsDir[1 + _MAX_PATH] = { '\0' };

    REQUIRE(TEST_INT_NE(0u, ::GetWindowsDirectoryA(windowsDir, STLSOFT_NUM_ELEMENTS(windowsDir))));

    winstl::environment_block_a env;

    /* in the (case-insensitive) name order that CreateProcess() expects */
    env.push_back("STLSOFT_TEST_WINSTL_EB", "Value-1");
    env.push_back("SystemRoot", &windowsDir[0]);

    std::string const   application = std::string(windowsDir) + "\\System32\\cmd.exe";
    char                commandLine[] = "cmd.exe /d /c if \"%stlsoft_test_winstl_eb%\"==\"Value-1\" (exit 17) else (exit 18)";
    STARTUPINFOA        si;
    PROCESS_INFORMATION pi;
    DWORD               exitCode = 0;

    ::ZeroMemory(&si, sizeof(si));
    ::ZeroMemory(&pi, sizeof(pi));
    si.cb = sizeof(si);

    REQUIRE(TEST_BOOLEAN_TRUE(FALSE != ::CreateProcessA(
        application.c_str()
    ,   commandLine
    ,   NULL
    ,   NULL
    ,   FALSE
    ,   CREATE_NO_WINDOW
    ,   const_cast<void*>(env.base())
    ,   NULL
    ,   &si
    ,   &pi
    )));

    DWORD const         wait = ::WaitForSingleObject(pi.hProcess, 30000);

    if (WAIT_OBJECT_0 != wait)
    {
        ::TerminateProcess(pi.hProcess, 1);
    }

    BOOL const          obtained = ::GetExitCodeProcess(pi.hProcess, &exitCode);

    ::CloseHandle(pi.hThread);
    ::CloseHandle(pi.hProcess);

    TEST_INT_EQ(WAIT_OBJECT_0, wait);
    TEST_BOOLEAN_TRUE(FALSE != obtained);
    TEST_INT_EQ(17u, exitCode);
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

