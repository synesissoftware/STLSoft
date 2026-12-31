#include <platformstl/dl/module.hpp>
#include <xtests/terse-api.h>
#include <stlsoft/stlsoft.h>
#include <stdlib.h>
#if defined(PLATFORMSTL_OS_IS_UNIX)
# include <dlfcn.h>
#endif

static void TEST_LOAD_SYSTEM_LIBRARY(); // anonymous namespace

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;
    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);
    if (XTESTS_START_RUNNER("test.component.platformstl.dl.module", verbosity))
    {
        XTESTS_RUN_CASE(TEST_LOAD_SYSTEM_LIBRARY);
        XTESTS_PRINT_RESULTS();
        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }
    return retCode;
}

static void TEST_LOAD_SYSTEM_LIBRARY()
{
#if defined(PLATFORMSTL_OS_IS_WINDOWS)
    platformstl::dl_module mod("kernel32.dll");
    TEST_PTR_NE(NULL, mod.get());
#elif defined(PLATFORMSTL_OS_IS_UNIX)
# if defined(_WIN32) && \
     !defined(__CYGWIN__)
    /* UNIXem maps dlopen() onto LoadLibraryA(), so the module is a
     * Windows DLL. kernel32.dll is always present; it does not export
     * malloc, so the lookup uses GetCurrentProcessId.
     */
    char const* lib = "kernel32.dll";
    char const* sym = "GetCurrentProcessId";
# elif defined(UNIXSTL_OS_IS_MACOSX)
    char const* lib = "libSystem.B.dylib";
    char const* sym = "malloc";
# elif defined(UNIXSTL_OS_IS_LINUX)
    char const* lib = "libc.so.6";
    char const* sym = "malloc";
# else
    char const* lib = "libc.so";
    char const* sym = "malloc";
# endif
    platformstl::dl_module mod(lib, RTLD_LAZY);
    TEST_PTR_NE(NULL, mod.get());
    TEST_PTR_NE(NULL, mod.get_symbol(sym));
#endif
}

/* ///////////////////////////// end of file //////////////////////////// */

