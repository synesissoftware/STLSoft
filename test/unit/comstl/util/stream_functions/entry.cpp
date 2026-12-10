/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/comstl/util/stream_functions/entry.cpp
 *
 * Purpose: Unit-tests for COM stream helper functions.
 *
 * Created: 9th August 2026
 * Updated: 10th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <comstl/util/stream_functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>

#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_get_stream_size();
    static void TEST_get_stream_size_FAILED_STAT_LEAVES_SIZE();
    static void TEST_get_stream_size_NULL_PSTM();
    static void TEST_get_stream_size_NULL_PSIZE();
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    OleInitialize(NULL);

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER(__FILE__, verbosity))
    {
        XTESTS_RUN_CASE(TEST_get_stream_size);
        XTESTS_RUN_CASE(TEST_get_stream_size_FAILED_STAT_LEAVES_SIZE);
        XTESTS_RUN_CASE(TEST_get_stream_size_NULL_PSTM);
        XTESTS_RUN_CASE(TEST_get_stream_size_NULL_PSIZE);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    OleUninitialize();

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * helpers — minimal IStream that fails Stat
 */

namespace {

struct mock_failing_stream
    : public IStream
{
    STDMETHOD(QueryInterface)(REFIID, void**)
    {
        return E_NOINTERFACE;
    }
    STDMETHOD_(ULONG, AddRef)()
    {
        return 2;
    }
    STDMETHOD_(ULONG, Release)()
    {
        return 1;
    }
    STDMETHOD(Read)(void*, ULONG, ULONG*)
    {
        return E_NOTIMPL;
    }
    STDMETHOD(Write)(void const*, ULONG, ULONG*)
    {
        return E_NOTIMPL;
    }
    STDMETHOD(Seek)(LARGE_INTEGER, DWORD, ULARGE_INTEGER*)
    {
        return E_NOTIMPL;
    }
    STDMETHOD(SetSize)(ULARGE_INTEGER)
    {
        return E_NOTIMPL;
    }
    STDMETHOD(CopyTo)(IStream*, ULARGE_INTEGER, ULARGE_INTEGER*, ULARGE_INTEGER*)
    {
        return E_NOTIMPL;
    }
    STDMETHOD(Commit)(DWORD)
    {
        return E_NOTIMPL;
    }
    STDMETHOD(Revert)()
    {
        return E_NOTIMPL;
    }
    STDMETHOD(LockRegion)(ULARGE_INTEGER, ULARGE_INTEGER, DWORD)
    {
        return E_NOTIMPL;
    }
    STDMETHOD(UnlockRegion)(ULARGE_INTEGER, ULARGE_INTEGER, DWORD)
    {
        return E_NOTIMPL;
    }
    STDMETHOD(Stat)(STATSTG*, DWORD)
    {
        return E_FAIL;
    }
    STDMETHOD(Clone)(IStream**)
    {
        return E_NOTIMPL;
    }
};

} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_get_stream_size()
{
    IStream*            pstm = NULL;
    ULARGE_INTEGER      size = { { 0, 0 } };
    unsigned char const data[] = { 1, 2, 3, 4, 5 };

    TEST_INT_EQ((int)S_OK, (int)::CreateStreamOnHGlobal(NULL, TRUE, &pstm));
    TEST_PTR_NE(NULL, pstm);

    TEST_INT_EQ((int)S_OK, (int)pstm->Write(data, sizeof(data), NULL));
    TEST_INT_EQ((int)S_OK, (int)comstl::get_stream_size(pstm, &size));
    TEST_INT_EQ(static_cast<int>(sizeof(data)), static_cast<int>(size.LowPart));

    pstm->Release();
}

static void TEST_get_stream_size_FAILED_STAT_LEAVES_SIZE()
{
    mock_failing_stream stream;
    ULARGE_INTEGER      size;

    size.QuadPart = 0xDEADBEEFCAFEULL;

    TEST_INT_EQ((int)E_FAIL, (int)comstl::get_stream_size(&stream, &size));
    TEST_INT_EQ(0xDEADBEEFCAFEULL, size.QuadPart);
}

static void TEST_get_stream_size_NULL_PSTM()
{
    /* Desired (step 25): E_POINTER, *psize unchanged. Today dereferences
     * NULL and crashes — expect red until fixed.
     */
    ULARGE_INTEGER size;

    size.QuadPart = 0xAABBCCDDEEFFULL;

    TEST_INT_EQ((int)E_POINTER, (int)comstl::get_stream_size(NULL, &size));
    TEST_INT_EQ(0xAABBCCDDEEFFULL, size.QuadPart);
}

static void TEST_get_stream_size_NULL_PSIZE()
{
    /* Desired (step 25): E_POINTER without writing through a null out-param.
     */
    IStream* pstm = NULL;

    TEST_INT_EQ((int)S_OK, (int)::CreateStreamOnHGlobal(NULL, TRUE, &pstm));
    TEST_PTR_NE(NULL, pstm);

    TEST_INT_EQ((int)E_POINTER, (int)comstl::get_stream_size(pstm, NULL));

    pstm->Release();
}

} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */
