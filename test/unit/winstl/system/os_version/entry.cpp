/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/system/os_version/entry.cpp
 *
 * Purpose: Unit-tests for `winstl/system/os_version.h`.
 *
 * Created: 9th August 2026
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * mock declarations
 *
 * Intercept GetVersionEx and GetSystemMetrics before the component header
 * is included. Version 6.2 identification now consults RtlGetVersion, so
 * those archive cases are not driven by GetVersionEx mocks.
 */

#include <winstl/winstl.h>

extern "C"
BOOL
WINAPI
my_GetVersionEx(
    LPOSVERSIONINFO lpVersionInformation
);

extern "C"
int
WINAPI
my_GetSystemMetrics(
    int nIndex
);

static
BOOL
(WINAPI *s_real_GetVersionEx)(
    LPOSVERSIONINFO
)   =   GetVersionEx;

static
int
(WINAPI *s_real_GetSystemMetrics)(
    int
)   =   GetSystemMetrics;

#undef GetVersionEx
#define GetVersionEx                                            my_GetVersionEx

#undef GetSystemMetrics
#define GetSystemMetrics                                        my_GetSystemMetrics


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <winstl/system/os_version.h>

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
#include <string.h>


#ifndef PROCESSOR_ARCHITECTURE_AMD64
# define PROCESSOR_ARCHITECTURE_AMD64                           (9)
#endif
#ifndef VER_NT_SERVER
# define VER_NT_SERVER                                          (2)
#endif
#ifndef VER_NT_WORKSTATION
# define VER_NT_WORKSTATION                                     (1)
#endif
#ifndef VER_SUITE_WH_SERVER
# define VER_SUITE_WH_SERVER                                    (0x00008000)
#endif


/* /////////////////////////////////////////////////////////////////////////
 * mock state
 */

namespace {

    OSVERSIONINFOEX s_osvi          =   { 0 };
    SYSTEM_INFO     s_si            =   { 0 };
    bool            s_osSucceeds    =   false;
    bool            s_useMock       =   false;
    int             s_sm            =   0;
    bool            s_smOverride    =   false;
} // anonymous namespace

extern "C"
BOOL
WINAPI
my_GetVersionEx(
    LPOSVERSIONINFO lpVersionInformation
)
{
    if (!s_useMock)
    {
        return s_real_GetVersionEx(lpVersionInformation);
    }

    if (!s_osSucceeds)
    {
        return FALSE;
    }

    memcpy(lpVersionInformation, &s_osvi, lpVersionInformation->dwOSVersionInfoSize);

    return TRUE;
}

extern "C"
int
WINAPI
my_GetSystemMetrics(
    int nIndex
)
{
    if (s_smOverride)
    {
        return s_sm;
    }

    return s_real_GetSystemMetrics(nIndex);
}


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_c_str_data_a();
    static void TEST_identify_operating_system_LIVE();
    static void TEST_identify_operating_system_Unknown();
    static void TEST_identify_operating_system_Windows_10();
    static void TEST_identify_operating_system_Windows_11();
    static void TEST_identify_operating_system_Windows_2000();
    static void TEST_identify_operating_system_Windows_7();
    static void TEST_identify_operating_system_Windows_8_1();
    static void TEST_identify_operating_system_Windows_95();
    static void TEST_identify_operating_system_Windows_98();
    static void TEST_identify_operating_system_Windows_Home_Server();
    static void TEST_identify_operating_system_Windows_ME();
    static void TEST_identify_operating_system_Windows_NT4();
    static void TEST_identify_operating_system_Windows_Server_2003();
    static void TEST_identify_operating_system_Windows_Server_2003_R2();
    static void TEST_identify_operating_system_Windows_Server_2008();
    static void TEST_identify_operating_system_Windows_Server_2008_R2();
    static void TEST_identify_operating_system_Windows_Server_2012_R2();
    static void TEST_identify_operating_system_Windows_Server_2016();
    static void TEST_identify_operating_system_Windows_Server_2019();
    static void TEST_identify_operating_system_Windows_Server_2022();
    static void TEST_identify_operating_system_Windows_Server_2025();
    static void TEST_identify_operating_system_Windows_Vista();
    static void TEST_identify_operating_system_Windows_XP();
    static void TEST_identify_operating_system_Windows_XP_Professional_x64();

    static void     mock_GetNativeSystemInfo_(LPSYSTEM_INFO lpSystemInfo);
    static void     reset_mocks_();
    static void     set_build_(DWORD buildNumber);
    static void     set_os_(DWORD major, DWORD minor, DWORD platformId);
    static void     set_processor_(WORD architecture);
    static void     set_product_type_(BYTE productType);
    static void     set_suite_mask_(WORD suiteMask);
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
        XTESTS_RUN_CASE(TEST_c_str_data_a);
        XTESTS_RUN_CASE(TEST_identify_operating_system_LIVE);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Unknown);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_10);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_11);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_2000);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_7);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_8_1);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_95);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_98);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_Home_Server);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_ME);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_NT4);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_Server_2003);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_Server_2003_R2);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_Server_2008);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_Server_2008_R2);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_Server_2012_R2);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_Server_2016);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_Server_2019);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_Server_2022);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_Server_2025);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_Vista);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_XP);
        XTESTS_RUN_CASE(TEST_identify_operating_system_Windows_XP_Professional_x64);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static
void
mock_GetNativeSystemInfo_(
    LPSYSTEM_INFO lpSystemInfo
)
{
    memcpy(lpSystemInfo, &s_si, sizeof(s_si));
}

static
void
reset_mocks_()
{
    memset(&s_osvi, 0, sizeof(s_osvi));
    memset(&s_si, 0, sizeof(s_si));

    s_osvi.dwOSVersionInfoSize  =   sizeof(s_osvi);
    s_osSucceeds                =   true;
    s_useMock                   =   true;
    s_sm                        =   0;
    s_smOverride                =   false;
}

static
void
set_build_(
    DWORD buildNumber
)
{
    s_osvi.dwBuildNumber = buildNumber;
}

static
void
set_os_(
    DWORD major
,   DWORD minor
,   DWORD platformId
)
{
    reset_mocks_();

    s_osvi.dwMajorVersion   =   major;
    s_osvi.dwMinorVersion   =   minor;
    s_osvi.dwPlatformId     =   platformId;
}

static
void
set_processor_(
    WORD architecture
)
{
    s_si.wProcessorArchitecture = architecture;
}

static
void
set_product_type_(
    BYTE productType
)
{
    BYTE* const pyProductType = (BYTE*)(&s_osvi.wServicePackMinor + 2);

    *pyProductType = productType;
}

static
void
set_suite_mask_(
    WORD suiteMask
)
{
    WORD* const pwSuiteMask = &s_osvi.wServicePackMinor + 1;

    *pwSuiteMask = suiteMask;
}

static void TEST_c_str_data_a()
{
    TEST_MS_EQ("Invalid_Operating_System_Identifier", winstl::c_str_data_a(winstl::WinSTL_OperatingSystemIdentifier_Invalid));
    TEST_MS_EQ("Unknown", winstl::c_str_data_a(winstl::WinSTL_OperatingSystemIdentifier_Unknown));
    TEST_MS_EQ("Windows_10", winstl::c_str_data_a(winstl::WinSTL_OperatingSystemIdentifier_Windows_10));
    TEST_MS_EQ("Windows_11", winstl::c_str_data_a(winstl::WinSTL_OperatingSystemIdentifier_Windows_11));
    TEST_MS_EQ("Windows_7", winstl::c_str_data_a(winstl::WinSTL_OperatingSystemIdentifier_Windows_7));
    TEST_MS_EQ("Windows_Server_2025", winstl::c_str_data_a(winstl::WinSTL_OperatingSystemIdentifier_Windows_Server_2025));
}

static void TEST_identify_operating_system_LIVE()
{
    winstl::OperatingSystemIdentifier_t osid;

    s_useMock = false;

    osid = winstl::identify_operating_system();

    TEST_ENUM_EQ(osid, winstl::identify_operating_system());
    TEST_BOOLEAN_TRUE(winstl::WinSTL_OperatingSystemIdentifier_Invalid != osid);
    TEST_BOOLEAN_TRUE(winstl::WinSTL_OperatingSystemIdentifier_Unknown != osid);
}

static void TEST_identify_operating_system_Unknown()
{
    set_os_(0, 0, 0);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Unknown, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_10()
{
    set_os_(10, 0, VER_PLATFORM_WIN32_NT);
    set_build_(19045);
    set_product_type_(VER_NT_WORKSTATION);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_10, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_11()
{
    set_os_(10, 0, VER_PLATFORM_WIN32_NT);
    set_build_(22000);
    set_product_type_(VER_NT_WORKSTATION);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_11, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_2000()
{
    set_os_(5, 0, VER_PLATFORM_WIN32_NT);
    set_processor_(PROCESSOR_ARCHITECTURE_INTEL);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_2000, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_7()
{
    set_os_(6, 1, VER_PLATFORM_WIN32_NT);
    set_product_type_(VER_NT_WORKSTATION);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_7, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_8_1()
{
    set_os_(6, 3, VER_PLATFORM_WIN32_NT);
    set_product_type_(VER_NT_WORKSTATION);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_8_1, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_95()
{
    set_os_(4, 0, VER_PLATFORM_WIN32_WINDOWS);
    set_processor_(PROCESSOR_ARCHITECTURE_INTEL);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_95, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_98()
{
    set_os_(4, 10, VER_PLATFORM_WIN32_WINDOWS);
    set_processor_(PROCESSOR_ARCHITECTURE_INTEL);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_98, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_Home_Server()
{
    set_os_(5, 2, VER_PLATFORM_WIN32_NT);
    set_suite_mask_(VER_SUITE_WH_SERVER);
    set_processor_(PROCESSOR_ARCHITECTURE_AMD64);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_Home_Server, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_ME()
{
    set_os_(4, 90, VER_PLATFORM_WIN32_WINDOWS);
    set_processor_(PROCESSOR_ARCHITECTURE_INTEL);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_ME, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_NT4()
{
    set_os_(4, 0, VER_PLATFORM_WIN32_NT);
    set_processor_(PROCESSOR_ARCHITECTURE_INTEL);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_NT4, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_Server_2003()
{
    set_os_(5, 2, VER_PLATFORM_WIN32_NT);
    s_sm            =   0;
    s_smOverride    =   true;

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_Server_2003, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_Server_2003_R2()
{
    set_os_(5, 2, VER_PLATFORM_WIN32_NT);
    s_sm            =   1;
    s_smOverride    =   true;

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_Server_2003_R2, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_Server_2008()
{
    set_os_(6, 0, VER_PLATFORM_WIN32_NT);
    set_product_type_(VER_NT_SERVER);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_Server_2008, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_Server_2008_R2()
{
    set_os_(6, 1, VER_PLATFORM_WIN32_NT);
    set_product_type_(VER_NT_SERVER);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_Server_2008_R2, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_Server_2012_R2()
{
    set_os_(6, 3, VER_PLATFORM_WIN32_NT);
    set_product_type_(VER_NT_SERVER);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_Server_2012_R2, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_Server_2016()
{
    set_os_(10, 0, VER_PLATFORM_WIN32_NT);
    set_build_(14393);
    set_product_type_(VER_NT_SERVER);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_Server_2016, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_Server_2019()
{
    set_os_(10, 0, VER_PLATFORM_WIN32_NT);
    set_build_(17763);
    set_product_type_(VER_NT_SERVER);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_Server_2019, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_Server_2022()
{
    set_os_(10, 0, VER_PLATFORM_WIN32_NT);
    set_build_(20348);
    set_product_type_(VER_NT_SERVER);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_Server_2022, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_Server_2025()
{
    set_os_(10, 0, VER_PLATFORM_WIN32_NT);
    set_build_(26100);
    set_product_type_(VER_NT_SERVER);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_Server_2025, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_Vista()
{
    set_os_(6, 0, VER_PLATFORM_WIN32_NT);
    set_product_type_(VER_NT_WORKSTATION);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_Vista, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_XP()
{
    set_os_(5, 1, VER_PLATFORM_WIN32_NT);
    set_processor_(PROCESSOR_ARCHITECTURE_INTEL);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_XP, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_identify_operating_system_Windows_XP_Professional_x64()
{
    set_os_(5, 2, VER_PLATFORM_WIN32_NT);
    set_product_type_(VER_NT_WORKSTATION);
    set_processor_(PROCESSOR_ARCHITECTURE_AMD64);

    TEST_ENUM_EQ(winstl::WinSTL_OperatingSystemIdentifier_Windows_XP_Professional_x64, winstl::identify_operating_system(mock_GetNativeSystemInfo_));
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

