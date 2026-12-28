/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/system/os_version.C/entry.c
 *
 * Purpose: C unit-tests for `winstl/system/os_version.h`.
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

BOOL
WINAPI
my_GetVersionEx(
    LPOSVERSIONINFO lpVersionInformation
);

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

static OSVERSIONINFOEX  s_osvi          =   { 0 };
static SYSTEM_INFO      s_si            =   { 0 };
static int              s_osSucceeds    =   0;
static int              s_useMock       =   0;
static int              s_sm            =   0;
static int              s_smOverride    =   0;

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

static void TEST_winstl_C_identify_operating_system_LIVE(void);
static void TEST_winstl_C_identify_operating_system_Unknown(void);
static void TEST_winstl_C_identify_operating_system_Windows_10(void);
static void TEST_winstl_C_identify_operating_system_Windows_11(void);
static void TEST_winstl_C_identify_operating_system_Windows_2000(void);
static void TEST_winstl_C_identify_operating_system_Windows_7(void);
static void TEST_winstl_C_identify_operating_system_Windows_8_1(void);
static void TEST_winstl_C_identify_operating_system_Windows_95(void);
static void TEST_winstl_C_identify_operating_system_Windows_98(void);
static void TEST_winstl_C_identify_operating_system_Windows_Home_Server(void);
static void TEST_winstl_C_identify_operating_system_Windows_ME(void);
static void TEST_winstl_C_identify_operating_system_Windows_NT4(void);
static void TEST_winstl_C_identify_operating_system_Windows_Server_2003(void);
static void TEST_winstl_C_identify_operating_system_Windows_Server_2003_R2(void);
static void TEST_winstl_C_identify_operating_system_Windows_Server_2008(void);
static void TEST_winstl_C_identify_operating_system_Windows_Server_2008_R2(void);
static void TEST_winstl_C_identify_operating_system_Windows_Server_2012_R2(void);
static void TEST_winstl_C_identify_operating_system_Windows_Server_2016(void);
static void TEST_winstl_C_identify_operating_system_Windows_Server_2019(void);
static void TEST_winstl_C_identify_operating_system_Windows_Server_2022(void);
static void TEST_winstl_C_identify_operating_system_Windows_Server_2025(void);
static void TEST_winstl_C_identify_operating_system_Windows_Vista(void);
static void TEST_winstl_C_identify_operating_system_Windows_XP(void);
static void TEST_winstl_C_identify_operating_system_Windows_XP_Professional_x64(void);

static void mock_GetNativeSystemInfo_(LPSYSTEM_INFO lpSystemInfo);
static void reset_mocks_(void);
static void set_build_(DWORD buildNumber);
static void set_os_(DWORD major, DWORD minor, DWORD platformId);
static void set_processor_(WORD architecture);
static void set_product_type_(BYTE productType);
static void set_suite_mask_(WORD suiteMask);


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
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_LIVE);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Unknown);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_10);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_11);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_2000);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_7);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_8_1);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_95);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_98);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_Home_Server);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_ME);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_NT4);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_Server_2003);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_Server_2003_R2);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_Server_2008);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_Server_2008_R2);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_Server_2012_R2);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_Server_2016);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_Server_2019);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_Server_2022);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_Server_2025);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_Vista);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_XP);
        XTESTS_RUN_CASE(TEST_winstl_C_identify_operating_system_Windows_XP_Professional_x64);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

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
reset_mocks_(void)
{
    memset(&s_osvi, 0, sizeof(s_osvi));
    memset(&s_si, 0, sizeof(s_si));

    s_osvi.dwOSVersionInfoSize  =   sizeof(s_osvi);
    s_osSucceeds                =   1;
    s_useMock                   =   1;
    s_sm                        =   0;
    s_smOverride                =   0;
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

static void TEST_winstl_C_identify_operating_system_LIVE(void)
{
    WinSTL_OperatingSystemIdentifier_t osid;

    s_useMock = 0;

    osid = winstl_C_identify_operating_system(NULL);

    TEST_ENUM_EQ(osid, winstl_C_identify_operating_system(NULL));
    TEST_BOOLEAN_TRUE(WinSTL_OperatingSystemIdentifier_Invalid != osid);
    TEST_BOOLEAN_TRUE(WinSTL_OperatingSystemIdentifier_Unknown != osid);
}

static void TEST_winstl_C_identify_operating_system_Unknown(void)
{
    set_os_(0, 0, 0);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Unknown, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_10(void)
{
    set_os_(10, 0, VER_PLATFORM_WIN32_NT);
    set_build_(19045);
    set_product_type_(VER_NT_WORKSTATION);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_10, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_11(void)
{
    set_os_(10, 0, VER_PLATFORM_WIN32_NT);
    set_build_(22000);
    set_product_type_(VER_NT_WORKSTATION);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_11, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_2000(void)
{
    set_os_(5, 0, VER_PLATFORM_WIN32_NT);
    set_processor_(PROCESSOR_ARCHITECTURE_INTEL);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_2000, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_7(void)
{
    set_os_(6, 1, VER_PLATFORM_WIN32_NT);
    set_product_type_(VER_NT_WORKSTATION);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_7, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_8_1(void)
{
    set_os_(6, 3, VER_PLATFORM_WIN32_NT);
    set_product_type_(VER_NT_WORKSTATION);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_8_1, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_95(void)
{
    set_os_(4, 0, VER_PLATFORM_WIN32_WINDOWS);
    set_processor_(PROCESSOR_ARCHITECTURE_INTEL);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_95, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_98(void)
{
    set_os_(4, 10, VER_PLATFORM_WIN32_WINDOWS);
    set_processor_(PROCESSOR_ARCHITECTURE_INTEL);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_98, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_Home_Server(void)
{
    set_os_(5, 2, VER_PLATFORM_WIN32_NT);
    set_suite_mask_(VER_SUITE_WH_SERVER);
    set_processor_(PROCESSOR_ARCHITECTURE_AMD64);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_Home_Server, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_ME(void)
{
    set_os_(4, 90, VER_PLATFORM_WIN32_WINDOWS);
    set_processor_(PROCESSOR_ARCHITECTURE_INTEL);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_ME, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_NT4(void)
{
    set_os_(4, 0, VER_PLATFORM_WIN32_NT);
    set_processor_(PROCESSOR_ARCHITECTURE_INTEL);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_NT4, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_Server_2003(void)
{
    set_os_(5, 2, VER_PLATFORM_WIN32_NT);
    s_sm            =   0;
    s_smOverride    =   1;

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_Server_2003, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_Server_2003_R2(void)
{
    set_os_(5, 2, VER_PLATFORM_WIN32_NT);
    s_sm            =   1;
    s_smOverride    =   1;

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_Server_2003_R2, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_Server_2008(void)
{
    set_os_(6, 0, VER_PLATFORM_WIN32_NT);
    set_product_type_(VER_NT_SERVER);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_Server_2008, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_Server_2008_R2(void)
{
    set_os_(6, 1, VER_PLATFORM_WIN32_NT);
    set_product_type_(VER_NT_SERVER);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_Server_2008_R2, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_Server_2012_R2(void)
{
    set_os_(6, 3, VER_PLATFORM_WIN32_NT);
    set_product_type_(VER_NT_SERVER);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_Server_2012_R2, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_Server_2016(void)
{
    set_os_(10, 0, VER_PLATFORM_WIN32_NT);
    set_build_(14393);
    set_product_type_(VER_NT_SERVER);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_Server_2016, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_Server_2019(void)
{
    set_os_(10, 0, VER_PLATFORM_WIN32_NT);
    set_build_(17763);
    set_product_type_(VER_NT_SERVER);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_Server_2019, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_Server_2022(void)
{
    set_os_(10, 0, VER_PLATFORM_WIN32_NT);
    set_build_(20348);
    set_product_type_(VER_NT_SERVER);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_Server_2022, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_Server_2025(void)
{
    set_os_(10, 0, VER_PLATFORM_WIN32_NT);
    set_build_(26100);
    set_product_type_(VER_NT_SERVER);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_Server_2025, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_Vista(void)
{
    set_os_(6, 0, VER_PLATFORM_WIN32_NT);
    set_product_type_(VER_NT_WORKSTATION);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_Vista, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_XP(void)
{
    set_os_(5, 1, VER_PLATFORM_WIN32_NT);
    set_processor_(PROCESSOR_ARCHITECTURE_INTEL);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_XP, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}

static void TEST_winstl_C_identify_operating_system_Windows_XP_Professional_x64(void)
{
    set_os_(5, 2, VER_PLATFORM_WIN32_NT);
    set_product_type_(VER_NT_WORKSTATION);
    set_processor_(PROCESSOR_ARCHITECTURE_AMD64);

    TEST_ENUM_EQ(WinSTL_OperatingSystemIdentifier_Windows_XP_Professional_x64, winstl_C_identify_operating_system(mock_GetNativeSystemInfo_));
}


/* ///////////////////////////// end of file //////////////////////////// */
