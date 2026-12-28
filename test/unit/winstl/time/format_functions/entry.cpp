/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/time/format_functions/entry.cpp
 *
 * Purpose: Unit-tests for `winstl/time/format_functions.hpp`.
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

#include <winstl/time/format_functions.hpp>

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


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_GetTimeFormat_msA_H_M();
    static void TEST_GetTimeFormat_msA_H_M_S();
    static void TEST_GetTimeFormat_msA_HH_MM_SS();
    static void TEST_GetTimeFormat_msA_TIME_MARKERS();
    static void TEST_GetTimeFormat_msExA_CUSTOM_MARKERS();
    static void TEST_GetTimeFormat_msW_HH_MM_SS();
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
        XTESTS_RUN_CASE(TEST_GetTimeFormat_msA_H_M);
        XTESTS_RUN_CASE(TEST_GetTimeFormat_msA_H_M_S);
        XTESTS_RUN_CASE(TEST_GetTimeFormat_msA_HH_MM_SS);
        XTESTS_RUN_CASE(TEST_GetTimeFormat_msA_TIME_MARKERS);
        XTESTS_RUN_CASE(TEST_GetTimeFormat_msExA_CUSTOM_MARKERS);
        XTESTS_RUN_CASE(TEST_GetTimeFormat_msW_HH_MM_SS);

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
SYSTEMTIME
make_time_(
    WORD    hour
,   WORD    minute
,   WORD    second
,   WORD    milliseconds
)
{
    SYSTEMTIME t;

    t.wYear         =   2012;
    t.wMonth        =   7;
    t.wDayOfWeek    =   0;
    t.wDay          =   28;
    t.wHour         =   hour;
    t.wMinute       =   minute;
    t.wSecond       =   second;
    t.wMilliseconds =   milliseconds;

    return t;
}

#define TEST_GetTimeFormat_msA_(h, m, s, ms, fmt, expected) \
    \
    do \
    { \
        SYSTEMTIME const    t_ = make_time_((h), (m), (s), (ms)); \
        CHAR                buf_[120] = ""; \
        int const           rv_ = winstl::GetTimeFormat_msA( \
                                    LOCALE_SYSTEM_DEFAULT \
                                ,   0 \
                                ,   &t_ \
                                ,   (fmt) \
                                ,   buf_ \
                                ,   STLSOFT_NUM_ELEMENTS(buf_) \
                                ); \
        \
        TEST_INT_EQ(static_cast<int>(::strlen(expected) + 1), rv_); \
        TEST_MS_EQ((expected), buf_); \
    } while (0)

#define TEST_GetTimeFormat_msA_APPROX_(h, m, s, ms, fmt, expected) \
    \
    do \
    { \
        SYSTEMTIME const    t_ = make_time_((h), (m), (s), (ms)); \
        CHAR                buf_[120] = ""; \
        int const           rv_ = winstl::GetTimeFormat_msA( \
                                    LOCALE_SYSTEM_DEFAULT \
                                ,   0 \
                                ,   &t_ \
                                ,   (fmt) \
                                ,   buf_ \
                                ,   STLSOFT_NUM_ELEMENTS(buf_) \
                                ); \
        \
        TEST_INT_GT(0, rv_); \
        TEST_MS_EQ_APPROX((expected), buf_); \
    } while (0)

#define TEST_GetTimeFormat_msExA_(h, m, s, ms, fmt, am, pm, expected) \
    \
    do \
    { \
        SYSTEMTIME const    t_ = make_time_((h), (m), (s), (ms)); \
        CHAR                buf_[120] = ""; \
        CHAR const*         markers_[2] = { (am), (pm) }; \
        int const           rv_ = winstl::GetTimeFormat_msExA( \
                                    LOCALE_SYSTEM_DEFAULT \
                                ,   0 \
                                ,   &t_ \
                                ,   (fmt) \
                                ,   &markers_ \
                                ,   buf_ \
                                ,   STLSOFT_NUM_ELEMENTS(buf_) \
                                ); \
        \
        TEST_INT_EQ(static_cast<int>(::strlen(expected) + 1), rv_); \
        TEST_MS_EQ((expected), buf_); \
    } while (0)

static void TEST_GetTimeFormat_msA_H_M()
{
    TEST_GetTimeFormat_msA_( 0, 0, 0,   0, "h:m",   "0:0");
    TEST_GetTimeFormat_msA_( 1, 2, 3, 456, "h:m",   "1:2");
    TEST_GetTimeFormat_msA_( 1, 2, 3, 456, "hh:mm", "01:02");
    TEST_GetTimeFormat_msA_(14, 2, 3, 456, "hh:mm", "02:02");
    TEST_GetTimeFormat_msA_(14, 2, 3, 456, "HH:mm", "14:02");
}

static void TEST_GetTimeFormat_msA_H_M_S()
{
    SYSTEMTIME const    t = make_time_(0, 0, 0, 1);
    CHAR                buf[120];
    int const           r = winstl::GetTimeFormat_msA(
                                LOCALE_SYSTEM_DEFAULT
                            ,   0
                            ,   &t
                            ,   "h:m:s"
                            ,   buf
                            ,   STLSOFT_NUM_ELEMENTS(buf)
                            );

    TEST_INT_EQ(10, r);
    TEST_MS_EQ("0:0:0.001", buf);

    TEST_GetTimeFormat_msA_( 0, 0, 0, 0, "h:m:s",  "0:0:0.000");
    TEST_GetTimeFormat_msA_( 1, 2, 3, 4, "h:m:s",  "1:2:3.004");
    TEST_GetTimeFormat_msA_(13, 2, 3, 4, "h:m:s",  "1:2:3.004");
    TEST_GetTimeFormat_msA_(13, 2, 3, 4, "H:m:s", "13:2:3.004");
}

static void TEST_GetTimeFormat_msA_HH_MM_SS()
{
    SYSTEMTIME const    t1 = make_time_(0, 0, 0, 1);
    CHAR                buf1[120];
    int const           r1 = winstl::GetTimeFormat_msA(
                                LOCALE_SYSTEM_DEFAULT
                            ,   0
                            ,   &t1
                            ,   "hh:mm:ss"
                            ,   buf1
                            ,   STLSOFT_NUM_ELEMENTS(buf1)
                            );

    TEST_INT_EQ(13, r1);
    TEST_MS_EQ("00:00:00.001", buf1);

    SYSTEMTIME const    t2 = make_time_(1, 2, 3, 45);
    CHAR                buf2[120];
    int const           r2 = winstl::GetTimeFormat_msA(
                                LOCALE_SYSTEM_DEFAULT
                            ,   0
                            ,   &t2
                            ,   "hh:mm:ss"
                            ,   buf2
                            ,   STLSOFT_NUM_ELEMENTS(buf2)
                            );

    TEST_INT_EQ(13, r2);
    TEST_MS_EQ("01:02:03.045", buf2);
}

static void TEST_GetTimeFormat_msA_TIME_MARKERS()
{
    TEST_GetTimeFormat_msA_APPROX_(14, 25, 59, 1, "h:mm:ss tt", "2:25:59.001 pm");
    TEST_GetTimeFormat_msA_APPROX_(14, 25, 59, 1, "h:mm:ss t",  "2:25:59.001 p");
}

static void TEST_GetTimeFormat_msExA_CUSTOM_MARKERS()
{
    TEST_GetTimeFormat_msExA_( 0, 0, 0, 0, "h:m:s tt", "am", "pm",  "0:0:0.000 am");
    TEST_GetTimeFormat_msExA_( 1, 2, 3, 4, "h:m:s tt", "am", "pm",  "1:2:3.004 am");
    TEST_GetTimeFormat_msExA_(13, 2, 3, 4, "h:m:s tt", "am", "pm",  "1:2:3.004 pm");
    TEST_GetTimeFormat_msExA_(13, 2, 3, 4, "H:m:s tt", "am", "pm", "13:2:3.004 pm");

    TEST_GetTimeFormat_msExA_( 0, 0, 0, 0, "h:m:s tt", "XX", "postmeridian",  "0:0:0.000 XX");
    TEST_GetTimeFormat_msExA_( 1, 2, 3, 4, "h:m:s tt", "XX", "postmeridian",  "1:2:3.004 XX");
    TEST_GetTimeFormat_msExA_(13, 2, 3, 4, "h:m:s tt", "XX", "postmeridian",  "1:2:3.004 postmeridian");
    TEST_GetTimeFormat_msExA_(13, 2, 3, 4, "H:m:s tt", "XX", "postmeridian", "13:2:3.004 postmeridian");
}

static void TEST_GetTimeFormat_msW_HH_MM_SS()
{
    SYSTEMTIME const    t = make_time_(1, 2, 3, 45);
    WCHAR               buf[120];
    int const           r = winstl::GetTimeFormat_msW(
                                LOCALE_SYSTEM_DEFAULT
                            ,   0
                            ,   &t
                            ,   L"hh:mm:ss"
                            ,   buf
                            ,   STLSOFT_NUM_ELEMENTS(buf)
                            );

    TEST_INT_EQ(13, r);
    TEST_WS_EQ(L"01:02:03.045", buf);
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

