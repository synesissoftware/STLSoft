/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/memory/auto_buffer.C/entry.c
 *
 * Purpose: Scratch test for `STLSOFT_C_AUTO_BUFFER()`, etc.
 *
 * Created: 5th August 2011
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * test component header file include(s)
 */

#include <stlsoft/memory/auto_buffer.h>

/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C header files */
#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

static void TEST_STLSOFT_C_AUTO_BUFFER_DECLARE_char_INTERNAL(void);
static void TEST_stlsoft_C_auto_buffer_initialise_char_INTERNAL(void);
static void TEST_stlsoft_C_auto_buffer_initialise_char_EXTERNAL(void);
static void TEST_STLSOFT_C_AUTO_BUFFER_DECLARE_char_INTERNAL_ALTERNATE_NAME(void);
static void TEST_STLSOFT_C_AUTO_BUFFER_DECLARE_char_EXTERNAL(void);
static void TEST_STLSOFT_C_AUTO_BUFFER_DECLARE_char_EXTERNAL_THEN_INTERNAL(void);
static void TEST_STLSOFT_C_AUTO_BUFFER_DECLARE_int_INTERNAL(void);
static void TEST_STLSOFT_C_AUTO_BUFFER_DECLARE_int_EXTERNAL(void);


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char **argv)
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("test.unit.stlsoft.memory.auto_buffer.C", verbosity))
    {
        XTESTS_RUN_CASE(TEST_STLSOFT_C_AUTO_BUFFER_DECLARE_char_INTERNAL);
        XTESTS_RUN_CASE(TEST_stlsoft_C_auto_buffer_initialise_char_INTERNAL);
        XTESTS_RUN_CASE(TEST_stlsoft_C_auto_buffer_initialise_char_EXTERNAL);
        XTESTS_RUN_CASE(TEST_STLSOFT_C_AUTO_BUFFER_DECLARE_char_INTERNAL_ALTERNATE_NAME);
        XTESTS_RUN_CASE(TEST_STLSOFT_C_AUTO_BUFFER_DECLARE_char_EXTERNAL);
        XTESTS_RUN_CASE(TEST_STLSOFT_C_AUTO_BUFFER_DECLARE_char_EXTERNAL_THEN_INTERNAL);
        XTESTS_RUN_CASE(TEST_STLSOFT_C_AUTO_BUFFER_DECLARE_int_INTERNAL);
        XTESTS_RUN_CASE(TEST_STLSOFT_C_AUTO_BUFFER_DECLARE_int_EXTERNAL);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * Hacking around
 */

#if 0

typedef int         pan_sev_t;
typedef char        pan_char_t;
typedef struct
{
    size_t              len;
    pan_char_t const*   ptr;

}                   pan_slice_t;
#define PANTHEIOS_INIT_RC_OUT_OF_MEMORY (-2)


int pantheios_dispatch(
    pan_sev_t           severity
,   size_t              cchEntry
,   pan_char_t const*   entry
)
{
    ((void)&severity);
    ((void)&cchEntry);
    ((void)&entry);


    STLSOFT_ASSERT('\0' == entry[cchEntry]);

    return 0;
}


int pantheios_log_n(
    pan_sev_t           severity
,   size_t              numSlices
,   pan_slice_t const*  slices
)
{
    ((void)&severity);


    STLSOFT_C_AUTO_BUFFER_DECLARE(pan_char_t, 2048 + 1, buff);

    int         r;
    size_t      n = 0;

    /* Calculate the total size of the log statement, by summation of the slice array */

    { size_t i; for (i = 0; i != numSlices; ++i)
    {
        n += slices[i].len;
    }}

    r = STLSOFT_C_AUTO_BUFFER_INITIALISE(buff, 8);

    if (0 != r)
    {
#ifdef _DEBUG
#else /* ? _DEBUG */
        pantheios_onBailOut4(
#endif /* _DEBUG */

        return PANTHEIOS_INIT_RC_OUT_OF_MEMORY;
    }
    else
    {
        int   r2;
        char* p = buff.ptr;

        { size_t i; for (i = 0; i != numSlices; ++i)
        {
            memcpy(p, slices[i].ptr, sizeof(pan_char_t) * slices[i].len);
            p += slices[i].len;
        }}
        *p = '\0';

#if 0
        PANTHEIOS_CONTRACT_ENFORCE_POSTCONDITION_RETURN_INTERNAL(buff + cch == p, "Written length differs from allocated length");
#endif /* 0 */

        r2 = pantheios_dispatch(severity, buff.size, buff.ptr);

        STLSOFT_C_AUTO_BUFFER_FREE(buff);

        return r2;
    }
}
#endif


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static void TEST_STLSOFT_C_AUTO_BUFFER_DECLARE_char_INTERNAL(void)
{
    STLSOFT_C_AUTO_BUFFER_DECLARE(char, 10, buff);

    if (0 != STLSOFT_C_AUTO_BUFFER_INITIALISE(buff, 8))
    {
        TEST_FAIL("unexpected failure");
    }
    else
    {
        TEST_INT_EQ(8u, buff.size);
        TEST_PTR_NOT_NULL(buff.ptr);

        STLSOFT_C_AUTO_BUFFER_FREE(buff);
    }
}

static void TEST_stlsoft_C_auto_buffer_initialise_char_INTERNAL(void)
{
    char    buff[10];
    void*   ptr;
    size_t  size;
    int     r = stlsoft_C_auto_buffer_initialise(sizeof(char), &buff[0], sizeof(buff) / sizeof(char), 8, &size, &ptr);

    if (0 != r)
    {
        TEST_FAIL("unexpected failure");
    }
    else
    {
        TEST_INT_EQ(8u, size);
        TEST_PTR_NOT_NULL(ptr);
        TEST_PTR_EQ(buff, ptr);

        stlsoft_C_auto_buffer_free(sizeof(char), &buff[0], STLSOFT_NUM_ELEMENTS(buff), size, ptr);
    }
}

static void TEST_stlsoft_C_auto_buffer_initialise_char_EXTERNAL(void)
{
    char    buff[10];
    void*   ptr;
    size_t  size;
    int     r = stlsoft_C_auto_buffer_initialise(sizeof(char), &buff[0], sizeof(buff) / sizeof(char), 16, &size, &ptr);

    if (0 != r)
    {
    }
    else
    {
        TEST_INT_EQ(16u, size);
        TEST_PTR_NOT_NULL(ptr);
        TEST_PTR_NE(buff, ptr);

        stlsoft_C_auto_buffer_free(sizeof(char), &buff[0], STLSOFT_NUM_ELEMENTS(buff), size, ptr);
    }
}

static void TEST_STLSOFT_C_AUTO_BUFFER_DECLARE_char_INTERNAL_ALTERNATE_NAME(void)
{
    STLSOFT_C_AUTO_BUFFER_DECLARE(char, 10, XXXX);

    if (0 != STLSOFT_C_AUTO_BUFFER_INITIALISE(XXXX, 8))
    {
        TEST_FAIL("unexpected failure");
    }
    else
    {
        TEST_INT_EQ(8u, XXXX.size);
        TEST_PTR_NOT_NULL(XXXX.ptr);

        STLSOFT_C_AUTO_BUFFER_FREE(XXXX);
    }
}

static void TEST_STLSOFT_C_AUTO_BUFFER_DECLARE_char_EXTERNAL(void)
{
    STLSOFT_C_AUTO_BUFFER_DECLARE(char, 10, buff1);

    if (0 != STLSOFT_C_AUTO_BUFFER_INITIALISE(buff1, 16))
    {
    }
    else
    {
        TEST_INT_EQ(16u, buff1.size);
        TEST_PTR_NOT_NULL(buff1.ptr);
        TEST_PTR_NE(buff1.internal_, buff1.ptr);

        STLSOFT_C_AUTO_BUFFER_FREE(buff1);
    }
}

static void TEST_STLSOFT_C_AUTO_BUFFER_DECLARE_char_EXTERNAL_THEN_INTERNAL(void)
{
    STLSOFT_C_AUTO_BUFFER_DECLARE(char, 10, buff1);
    int i;
    STLSOFT_C_AUTO_BUFFER_DECLARE(char, 10, buff2);
    int j;

    if (0 != (i = STLSOFT_C_AUTO_BUFFER_INITIALISE(buff1, 16)))
    {
    }
    else
    {
        TEST_INT_EQ(16u, buff1.size);
        TEST_PTR_NOT_NULL(buff1.ptr);
        TEST_PTR_NE(buff1.internal_, buff1.ptr);

        STLSOFT_C_AUTO_BUFFER_FREE(buff1);
    }

    if (0 != (j = STLSOFT_C_AUTO_BUFFER_INITIALISE(buff2, 10)))
    {
        TEST_FAIL("unexpected failure");
    }
    else
    {
        TEST_INT_EQ(10u, buff2.size);
        TEST_PTR_NOT_NULL(buff2.ptr);
        TEST_PTR_EQ(buff2.internal_, buff2.ptr);

        STLSOFT_C_AUTO_BUFFER_FREE(buff2);
    }
}

static void TEST_STLSOFT_C_AUTO_BUFFER_DECLARE_int_INTERNAL(void)
{
    STLSOFT_C_AUTO_BUFFER_DECLARE(int, 10, buff);

    if (0 != STLSOFT_C_AUTO_BUFFER_INITIALISE(buff, 8))
    {
        TEST_FAIL("unexpected failure");
    }
    else
    {
        TEST_INT_EQ(8u, buff.size);
        TEST_PTR_NOT_NULL(buff.ptr);

        STLSOFT_C_AUTO_BUFFER_FREE(buff);
    }
}

static void TEST_STLSOFT_C_AUTO_BUFFER_DECLARE_int_EXTERNAL(void)
{
    STLSOFT_C_AUTO_BUFFER_DECLARE(int, 10, buff1);

    if (0 != STLSOFT_C_AUTO_BUFFER_INITIALISE(buff1, 16))
    {
    }
    else
    {
        TEST_INT_EQ(16u, buff1.size);
        TEST_PTR_NOT_NULL(buff1.ptr);
        TEST_PTR_NE(buff1.internal_, buff1.ptr);

        STLSOFT_C_AUTO_BUFFER_FREE(buff1);
    }
}


/* ///////////////////////////// end of file //////////////////////////// */

