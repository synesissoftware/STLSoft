/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/filesystem/path_classify/entry.cpp
 *
 * Purpose: Unit-tests for `winstl_C_path_classify` (Remediation-4 matrix
 *          rows: portable core, dots/parts, flags, Windows host-only;
 *          R10 ASCII drive letters; R11 long-path; R12 device namespaces;
 *          result-slice locks for sealed kinds; wchar dots/parts parity).
 *
 * Created: 20th October 2026
 * Updated: 30th November 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <winstl/filesystem/path_classify_functions.h>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C header files */
#include <stdlib.h>
#include <string.h>
#include <wchar.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_matrix_PORTABLE_CORE();
    static void TEST_matrix_PORTABLE_HOME();
    static void TEST_matrix_PORTABLE_FLAGS();
    static void TEST_matrix_PORTABLE_CORE_wchar();
    static void TEST_matrix_WINDOWS_DRIVE();
    static void TEST_matrix_WINDOWS_UNC();
    static void TEST_matrix_WINDOWS_LONG_PATH();
    static void TEST_matrix_WINDOWS_SLASH_ROOTED();
    static void TEST_slices_SEALED_KINDS();
    static void TEST_slices_SEALED_KINDS_wchar();
    static void TEST_slices_EARLY_RETURN_BLANK();
    static void TEST_numDotsDirectoryParts_EMPTY_AND_ENTRY_ONLY();
    static void TEST_numDotsDirectoryParts_DOT_AND_DOTDOT_AS_ENTRY();
    static void TEST_numDotsDirectoryParts_DOT_AND_DOTDOT_AS_DIRECTORY();
    static void TEST_numDotsDirectoryParts_MIXED_DIRECTORY_PARTS();
    static void TEST_numDotsDirectoryParts_NON_EXACT_DOT_NAMES();
    static void TEST_numDotsDirectoryParts_BACKSLASH_SEPARATORS();
    static void TEST_numDotsDirectoryParts_DRIVE_ROOTED();
    static void TEST_numDotsDirectoryParts_wchar();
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
        XTESTS_RUN_CASE(TEST_matrix_PORTABLE_CORE);
        XTESTS_RUN_CASE(TEST_matrix_PORTABLE_HOME);
        XTESTS_RUN_CASE(TEST_matrix_PORTABLE_FLAGS);
        XTESTS_RUN_CASE(TEST_matrix_PORTABLE_CORE_wchar);
        XTESTS_RUN_CASE(TEST_matrix_WINDOWS_DRIVE);
        XTESTS_RUN_CASE(TEST_matrix_WINDOWS_UNC);
        XTESTS_RUN_CASE(TEST_matrix_WINDOWS_LONG_PATH);
        XTESTS_RUN_CASE(TEST_matrix_WINDOWS_SLASH_ROOTED);
        XTESTS_RUN_CASE(TEST_slices_SEALED_KINDS);
        XTESTS_RUN_CASE(TEST_slices_SEALED_KINDS_wchar);
        XTESTS_RUN_CASE(TEST_slices_EARLY_RETURN_BLANK);
        XTESTS_RUN_CASE(TEST_numDotsDirectoryParts_EMPTY_AND_ENTRY_ONLY);
        XTESTS_RUN_CASE(TEST_numDotsDirectoryParts_DOT_AND_DOTDOT_AS_ENTRY);
        XTESTS_RUN_CASE(TEST_numDotsDirectoryParts_DOT_AND_DOTDOT_AS_DIRECTORY);
        XTESTS_RUN_CASE(TEST_numDotsDirectoryParts_MIXED_DIRECTORY_PARTS);
        XTESTS_RUN_CASE(TEST_numDotsDirectoryParts_NON_EXACT_DOT_NAMES);
        XTESTS_RUN_CASE(TEST_numDotsDirectoryParts_BACKSLASH_SEPARATORS);
        XTESTS_RUN_CASE(TEST_numDotsDirectoryParts_DRIVE_ROOTED);
        XTESTS_RUN_CASE(TEST_numDotsDirectoryParts_wchar);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * macros
 *
 * Expand at the call site so assertion failures keep path/line context
 * (see test-standards → Assertion Failure Location).
 */

#define CLASSIFY_EXPECT_KIND_(                                                  \
    path                                                                        \
,   flags                                                                       \
,   expected_kind                                                               \
,   expect_rooted                                                               \
,   expect_absolute                                                             \
)                                                                               \
                                                                                \
    do                                                                          \
    {                                                                           \
        winstl_C_path_classification_results_m_t    results_;                   \
        char const* const                           path_   =   (path);         \
        size_t const                                cch_    =                   \
            (ss_nullptr_k == path_) ? 0u : strlen(path_);                       \
        winstl_C_path_classification_t const        pc_     =                   \
            winstl_C_path_classify(path_, cch_, (flags), &results_);            \
                                                                                \
        TEST_INT_EQ(int(expected_kind), int(pc_));                              \
        TEST_INT_EQ(                                                            \
            (expect_rooted) ? 1 : 0                                             \
        ,   int(winstl_C_path_is_rooted(pc_))                                   \
        );                                                                      \
        TEST_INT_EQ(                                                            \
            (expect_absolute) ? 1 : 0                                           \
        ,   int(winstl_C_path_is_absolute(pc_))                                 \
        );                                                                      \
        STLSOFT_SUPPRESS_UNUSED(results_);                                      \
    } while (0)

#define CLASSIFY_EXPECT_KIND_W_(                                                \
    path                                                                        \
,   flags                                                                       \
,   expected_kind                                                               \
,   expect_rooted                                                               \
,   expect_absolute                                                             \
)                                                                               \
                                                                                \
    do                                                                          \
    {                                                                           \
        winstl_C_path_classification_results_w_t    results_;                   \
        wchar_t const* const                        path_   =   (path);         \
        size_t const                                cch_    =                   \
            (ss_nullptr_k == path_) ? 0u : wcslen(path_);                       \
        winstl_C_path_classification_t const        pc_     =                   \
            winstl_C_path_classify(path_, cch_, (flags), &results_);            \
                                                                                \
        TEST_INT_EQ(int(expected_kind), int(pc_));                              \
        TEST_INT_EQ(                                                            \
            (expect_rooted) ? 1 : 0                                             \
        ,   int(winstl_C_path_is_rooted(pc_))                                   \
        );                                                                      \
        TEST_INT_EQ(                                                            \
            (expect_absolute) ? 1 : 0                                           \
        ,   int(winstl_C_path_is_absolute(pc_))                                 \
        );                                                                      \
        STLSOFT_SUPPRESS_UNUSED(results_);                                      \
    } while (0)

#define CLASSIFY_EXPECT_DOTS_(path, expected_dots, expected_parts)              \
                                                                                \
    do                                                                          \
    {                                                                           \
        winstl_C_path_classification_results_m_t    results_;                   \
        char const* const                           path_   =   (path);         \
        size_t const                                cch_    =                   \
            (ss_nullptr_k == path_) ? 0u : strlen(path_);                       \
        winstl_C_path_classification_t const        pc_     =                   \
            winstl_C_path_classify(path_, cch_, 0, &results_);                  \
                                                                                \
        TEST_INT_GE(int(winstl_C_PathType_Empty), int(pc_));                    \
        TEST_INT_EQ((expected_dots), results_.numDotsDirectoryParts);           \
        TEST_INT_EQ((expected_parts), results_.numDirectoryParts);              \
    } while (0)

#define CLASSIFY_EXPECT_DOTS_W_(path, expected_dots, expected_parts)            \
                                                                                \
    do                                                                          \
    {                                                                           \
        winstl_C_path_classification_results_w_t    results_;                   \
        wchar_t const* const                        path_   =   (path);         \
        size_t const                                cch_    =                   \
            (ss_nullptr_k == path_) ? 0u : wcslen(path_);                       \
        winstl_C_path_classification_t const        pc_     =                   \
            winstl_C_path_classify(path_, cch_, 0, &results_);                  \
                                                                                \
        TEST_INT_GE(int(winstl_C_PathType_Empty), int(pc_));                    \
        TEST_INT_EQ((expected_dots), results_.numDotsDirectoryParts);           \
        TEST_INT_EQ((expected_parts), results_.numDirectoryParts);              \
    } while (0)

/* Compare a results slice to an expected C string ("" ⇒ len 0). */
#define CLASSIFY_SLICE_EQ_M_(slice_, expected_)                                 \
                                                                                \
    do                                                                          \
    {                                                                           \
        char const* const   exp_    =   (expected_);                            \
        size_t const        exp_len_ =                                          \
            (ss_nullptr_k == exp_) ? 0u : strlen(exp_);                         \
                                                                                \
        TEST_INT_EQ(exp_len_, (slice_).len);                                    \
        if (0u != exp_len_)                                                     \
        {                                                                       \
            TEST_MS_EQ_N(exp_, (slice_).ptr, (int)(slice_).len);                \
        }                                                                       \
    } while (0)

#define CLASSIFY_SLICE_EQ_W_(slice_, expected_)                                 \
                                                                                \
    do                                                                          \
    {                                                                           \
        wchar_t const* const    exp_    =   (expected_);                        \
        size_t const            exp_len_ =                                      \
            (ss_nullptr_k == exp_) ? 0u : wcslen(exp_);                         \
                                                                                \
        TEST_INT_EQ(exp_len_, (slice_).len);                                    \
        if (0u != exp_len_)                                                     \
        {                                                                       \
            TEST_WS_EQ_N(exp_, (slice_).ptr, (int)(slice_).len);                \
        }                                                                       \
    } while (0)

#define CLASSIFY_EXPECT_SLICES_(                                                \
    path                                                                        \
,   flags                                                                       \
,   expected_kind                                                               \
,   expect_rooted                                                               \
,   expect_absolute                                                             \
,   expected_prefix                                                             \
,   expected_root                                                               \
,   expected_location                                                           \
,   expected_directory                                                          \
,   expected_entry                                                              \
,   expected_stem                                                               \
,   expected_extension                                                          \
)                                                                               \
                                                                                \
    do                                                                          \
    {                                                                           \
        winstl_C_path_classification_results_m_t    results_;                   \
        char const* const                           path_   =   (path);         \
        size_t const                                cch_    =                   \
            (ss_nullptr_k == path_) ? 0u : strlen(path_);                       \
        winstl_C_path_classification_t const        pc_     =                   \
            winstl_C_path_classify(path_, cch_, (flags), &results_);            \
                                                                                \
        TEST_INT_EQ(int(expected_kind), int(pc_));                              \
        TEST_INT_EQ(                                                            \
            (expect_rooted) ? 1 : 0                                             \
        ,   int(winstl_C_path_is_rooted(pc_))                                   \
        );                                                                      \
        TEST_INT_EQ(                                                            \
            (expect_absolute) ? 1 : 0                                           \
        ,   int(winstl_C_path_is_absolute(pc_))                                 \
        );                                                                      \
        CLASSIFY_SLICE_EQ_M_(results_.input, path_);                            \
        CLASSIFY_SLICE_EQ_M_(results_.fullPath, "");                            \
        CLASSIFY_SLICE_EQ_M_(results_.prefix, (expected_prefix));               \
        CLASSIFY_SLICE_EQ_M_(results_.root, (expected_root));                   \
        CLASSIFY_SLICE_EQ_M_(results_.location, (expected_location));           \
        CLASSIFY_SLICE_EQ_M_(results_.directory, (expected_directory));         \
        CLASSIFY_SLICE_EQ_M_(results_.entry, (expected_entry));                 \
        CLASSIFY_SLICE_EQ_M_(results_.stem, (expected_stem));                   \
        CLASSIFY_SLICE_EQ_M_(results_.extension, (expected_extension));         \
    } while (0)

#define CLASSIFY_EXPECT_SLICES_W_(                                              \
    path                                                                        \
,   flags                                                                       \
,   expected_kind                                                               \
,   expect_rooted                                                               \
,   expect_absolute                                                             \
,   expected_prefix                                                             \
,   expected_root                                                               \
,   expected_location                                                           \
,   expected_directory                                                          \
,   expected_entry                                                              \
,   expected_stem                                                               \
,   expected_extension                                                          \
)                                                                               \
                                                                                \
    do                                                                          \
    {                                                                           \
        winstl_C_path_classification_results_w_t    results_;                   \
        wchar_t const* const                        path_   =   (path);         \
        size_t const                                cch_    =                   \
            (ss_nullptr_k == path_) ? 0u : wcslen(path_);                       \
        winstl_C_path_classification_t const        pc_     =                   \
            winstl_C_path_classify(path_, cch_, (flags), &results_);            \
                                                                                \
        TEST_INT_EQ(int(expected_kind), int(pc_));                              \
        TEST_INT_EQ(                                                            \
            (expect_rooted) ? 1 : 0                                             \
        ,   int(winstl_C_path_is_rooted(pc_))                                   \
        );                                                                      \
        TEST_INT_EQ(                                                            \
            (expect_absolute) ? 1 : 0                                           \
        ,   int(winstl_C_path_is_absolute(pc_))                                 \
        );                                                                      \
        CLASSIFY_SLICE_EQ_W_(results_.input, path_);                            \
        CLASSIFY_SLICE_EQ_W_(results_.fullPath, L"");                           \
        CLASSIFY_SLICE_EQ_W_(results_.prefix, (expected_prefix));               \
        CLASSIFY_SLICE_EQ_W_(results_.root, (expected_root));                   \
        CLASSIFY_SLICE_EQ_W_(results_.location, (expected_location));           \
        CLASSIFY_SLICE_EQ_W_(results_.directory, (expected_directory));         \
        CLASSIFY_SLICE_EQ_W_(results_.entry, (expected_entry));                 \
        CLASSIFY_SLICE_EQ_W_(results_.stem, (expected_stem));                   \
        CLASSIFY_SLICE_EQ_W_(results_.extension, (expected_extension));         \
    } while (0)

/* Early-return kinds leave structural slices blank (input may be set;
 * firstInvalid may be set — not asserted here).
 */
#define CLASSIFY_EXPECT_SLICES_BLANK_(path, flags, expected_kind)               \
                                                                                \
    do                                                                          \
    {                                                                           \
        winstl_C_path_classification_results_m_t    results_;                   \
        char const* const                           path_   =   (path);         \
        size_t const                                cch_    =                   \
            (ss_nullptr_k == path_) ? 0u : strlen(path_);                       \
        winstl_C_path_classification_t const        pc_     =                   \
            winstl_C_path_classify(path_, cch_, (flags), &results_);            \
                                                                                \
        TEST_INT_EQ(int(expected_kind), int(pc_));                              \
        CLASSIFY_SLICE_EQ_M_(results_.input, path_);                            \
        CLASSIFY_SLICE_EQ_M_(results_.fullPath, "");                            \
        CLASSIFY_SLICE_EQ_M_(results_.prefix, "");                              \
        CLASSIFY_SLICE_EQ_M_(results_.root, "");                                \
        CLASSIFY_SLICE_EQ_M_(results_.location, "");                            \
        CLASSIFY_SLICE_EQ_M_(results_.directory, "");                           \
        CLASSIFY_SLICE_EQ_M_(results_.entry, "");                               \
        CLASSIFY_SLICE_EQ_M_(results_.stem, "");                                \
        CLASSIFY_SLICE_EQ_M_(results_.extension, "");                           \
        TEST_INT_EQ(0u, results_.numDirectoryParts);                            \
        TEST_INT_EQ(0u, results_.numDotsDirectoryParts);                        \
    } while (0)


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

/* Matrix section A — portable core (Win: slash-rooted ≠ absolute). */

static void TEST_matrix_PORTABLE_CORE()
{
    CLASSIFY_EXPECT_KIND_("", 0, winstl_C_PathType_Empty, 0, 0);
    CLASSIFY_EXPECT_KIND_("file.txt", 0, winstl_C_PathType_Relative, 0, 0);
    CLASSIFY_EXPECT_KIND_("a/b/c", 0, winstl_C_PathType_Relative, 0, 0);
    CLASSIFY_EXPECT_KIND_("./file", 0, winstl_C_PathType_Relative, 0, 0);
    CLASSIFY_EXPECT_KIND_("../file", 0, winstl_C_PathType_Relative, 0, 0);
    CLASSIFY_EXPECT_KIND_(".", 0, winstl_C_PathType_Relative, 0, 0);
    CLASSIFY_EXPECT_KIND_("..", 0, winstl_C_PathType_Relative, 0, 0);
    CLASSIFY_EXPECT_KIND_("/", 0, winstl_C_PathType_SlashRooted, 1, 0);
    CLASSIFY_EXPECT_KIND_("/a/b", 0, winstl_C_PathType_SlashRooted, 1, 0);
    CLASSIFY_EXPECT_KIND_("\\a\\b", 0, winstl_C_PathType_SlashRooted, 1, 0);
}

static void TEST_matrix_PORTABLE_HOME()
{
    CLASSIFY_EXPECT_KIND_("~", 0, winstl_C_PathType_Relative, 0, 0);
    CLASSIFY_EXPECT_KIND_(
        "~"
    ,   WINSTL_PATH_CLASSIFY_F_RECOGNISETILDEHOME
    ,   winstl_C_PathType_HomeRooted
    ,   1
    ,   1
    );
    CLASSIFY_EXPECT_KIND_(
        "~/a"
    ,   WINSTL_PATH_CLASSIFY_F_RECOGNISETILDEHOME
    ,   winstl_C_PathType_HomeRooted
    ,   1
    ,   1
    );
}

static void TEST_matrix_PORTABLE_FLAGS()
{
    CLASSIFY_EXPECT_KIND_(
        "a//b"
    ,   0
    ,   winstl_C_PathType_InvalidSlashRuns
    ,   0
    ,   0
    );
    CLASSIFY_EXPECT_KIND_(
        "a//b"
    ,   WINSTL_PATH_CLASSIFY_F_IGNORESLASHRUNS
    ,   winstl_C_PathType_Relative
    ,   0
    ,   0
    );
    /* "a:b" is DriveLetterRelative (letter + ':' + non-separator). */
    CLASSIFY_EXPECT_KIND_("a:b", 0, winstl_C_PathType_DriveLetterRelative, 0, 0);
    /* Colon mid-component (not X: form) → InvalidChars. */
    CLASSIFY_EXPECT_KIND_("ab:c", 0, winstl_C_PathType_InvalidChars, 0, 0);
    CLASSIFY_EXPECT_KIND_("a?b", 0, winstl_C_PathType_InvalidChars, 0, 0);
    CLASSIFY_EXPECT_KIND_(
        "a?b"
    ,   WINSTL_PATH_CLASSIFY_F_IGNOREINVALIDCHARS
    ,   winstl_C_PathType_Relative
    ,   0
    ,   0
    );
}

static void TEST_matrix_PORTABLE_CORE_wchar()
{
    CLASSIFY_EXPECT_KIND_W_(L"", 0, winstl_C_PathType_Empty, 0, 0);
    CLASSIFY_EXPECT_KIND_W_(L"file.txt", 0, winstl_C_PathType_Relative, 0, 0);
    CLASSIFY_EXPECT_KIND_W_(L"/a/b", 0, winstl_C_PathType_SlashRooted, 1, 0);
    CLASSIFY_EXPECT_KIND_W_(L"\\foo", 0, winstl_C_PathType_SlashRooted, 1, 0);
}

/* Matrix section D — Windows host-only. */

static void TEST_matrix_WINDOWS_DRIVE()
{
    CLASSIFY_EXPECT_KIND_("C:foo", 0, winstl_C_PathType_DriveLetterRelative, 0, 0);
    CLASSIFY_EXPECT_KIND_("C:", 0, winstl_C_PathType_DriveLetterRelative, 0, 0);
    CLASSIFY_EXPECT_KIND_("C:\\", 0, winstl_C_PathType_DriveLetterRooted, 1, 1);
    CLASSIFY_EXPECT_KIND_("C:\\a\\b", 0, winstl_C_PathType_DriveLetterRooted, 1, 1);
    CLASSIFY_EXPECT_KIND_("C:/a/./b", 0, winstl_C_PathType_DriveLetterRooted, 1, 1);
    CLASSIFY_EXPECT_KIND_("z:\\", 0, winstl_C_PathType_DriveLetterRooted, 1, 1);

    /* R10: non-ASCII “letter” is not a drive (ASCII A–Z/a–z only). */
    CLASSIFY_EXPECT_KIND_("\xC0:\\a", 0, winstl_C_PathType_InvalidChars, 0, 0);
    CLASSIFY_EXPECT_KIND_W_(L"\u00C0:\\a", 0, winstl_C_PathType_InvalidChars, 0, 0);
}

static void TEST_matrix_WINDOWS_UNC()
{
    /* W-unc-share: complete root, no trailing separator (R8 / R1). */
    CLASSIFY_EXPECT_KIND_("\\\\svr\\share", 0, winstl_C_PathType_UncRooted, 1, 1);
    CLASSIFY_EXPECT_KIND_W_(L"\\\\svr\\share", 0, winstl_C_PathType_UncRooted, 1, 1);

    /* W-unc-share-sep / W-unc-child: trailing sep or further path. */
    CLASSIFY_EXPECT_KIND_("\\\\svr\\share\\", 0, winstl_C_PathType_UncRooted, 1, 1);
    CLASSIFY_EXPECT_KIND_("\\\\svr\\share\\a", 0, winstl_C_PathType_UncRooted, 1, 1);

    /* W-unc-host: incomplete (no share). */
    CLASSIFY_EXPECT_KIND_("\\\\svr", 0, winstl_C_PathType_UncIncomplete, 0, 0);

    /* Empty share after host separator. */
    CLASSIFY_EXPECT_KIND_("\\\\svr\\", 0, winstl_C_PathType_UncIncomplete, 0, 0);

    /* Empty host (extra slash after UNC prefix). */
    CLASSIFY_EXPECT_KIND_("\\\\\\share", 0, winstl_C_PathType_UncIncomplete, 0, 0);

    /* Invalid character in UNC host / share (default). */
    CLASSIFY_EXPECT_KIND_("\\\\sv|r\\share", 0, winstl_C_PathType_InvalidChars, 0, 0);
    CLASSIFY_EXPECT_KIND_("\\\\svr\\sha?re", 0, winstl_C_PathType_InvalidChars, 0, 0);

    /* Same paths with IGNOREINVALIDCHARS: UNC root check is skipped →
     * UncRooted (flag applies to host+share as well as the remainder).
     */
    CLASSIFY_EXPECT_KIND_(
        "\\\\sv|r\\share"
    ,   WINSTL_PATH_CLASSIFY_F_IGNOREINVALIDCHARS
    ,   winstl_C_PathType_UncRooted
    ,   1
    ,   1
    );
    CLASSIFY_EXPECT_KIND_W_(
        L"\\\\sv|r\\share"
    ,   WINSTL_PATH_CLASSIFY_F_IGNOREINVALIDCHARS
    ,   winstl_C_PathType_UncRooted
    ,   1
    ,   1
    );
    CLASSIFY_EXPECT_KIND_(
        "\\\\svr\\sha?re"
    ,   WINSTL_PATH_CLASSIFY_F_IGNOREINVALIDCHARS
    ,   winstl_C_PathType_UncRooted
    ,   1
    ,   1
    );
    CLASSIFY_EXPECT_KIND_W_(
        L"\\\\svr\\sha?re"
    ,   WINSTL_PATH_CLASSIFY_F_IGNOREINVALIDCHARS
    ,   winstl_C_PathType_UncRooted
    ,   1
    ,   1
    );

    /* W-unc-only: no host at all → Invalid. */
    CLASSIFY_EXPECT_KIND_("\\\\", 0, winstl_C_PathType_Invalid, 0, 0);
    CLASSIFY_EXPECT_KIND_W_(L"\\\\", 0, winstl_C_PathType_Invalid, 0, 0);

    /* W-unc-short: host of 1-2 chars is incomplete, by structure not
     * length (cf. "\\\\svr").
     */
    CLASSIFY_EXPECT_KIND_("\\\\a", 0, winstl_C_PathType_UncIncomplete, 0, 0);
    CLASSIFY_EXPECT_KIND_W_(L"\\\\a", 0, winstl_C_PathType_UncIncomplete, 0, 0);
    CLASSIFY_EXPECT_KIND_("\\\\ab", 0, winstl_C_PathType_UncIncomplete, 0, 0);
    CLASSIFY_EXPECT_KIND_W_(L"\\\\ab", 0, winstl_C_PathType_UncIncomplete, 0, 0);
    CLASSIFY_EXPECT_KIND_("\\\\a\\", 0, winstl_C_PathType_UncIncomplete, 0, 0);
    CLASSIFY_EXPECT_KIND_W_(L"\\\\a\\", 0, winstl_C_PathType_UncIncomplete, 0, 0);
    CLASSIFY_EXPECT_KIND_("\\\\\\", 0, winstl_C_PathType_UncIncomplete, 0, 0);
    CLASSIFY_EXPECT_KIND_W_(L"\\\\\\", 0, winstl_C_PathType_UncIncomplete, 0, 0);

    /* Shortest complete root. */
    CLASSIFY_EXPECT_KIND_("\\\\a\\b", 0, winstl_C_PathType_UncRooted, 1, 1);
    CLASSIFY_EXPECT_KIND_W_(L"\\\\a\\b", 0, winstl_C_PathType_UncRooted, 1, 1);

    /* Namespace prefix alone remains Invalid. */
    CLASSIFY_EXPECT_KIND_("\\\\?\\", 0, winstl_C_PathType_Invalid, 0, 0);
    CLASSIFY_EXPECT_KIND_W_(L"\\\\?\\", 0, winstl_C_PathType_Invalid, 0, 0);
    CLASSIFY_EXPECT_KIND_("\\\\.\\", 0, winstl_C_PathType_Invalid, 0, 0);
    CLASSIFY_EXPECT_KIND_W_(L"\\\\.\\", 0, winstl_C_PathType_Invalid, 0, 0);
}

static void TEST_matrix_WINDOWS_LONG_PATH()
{
    /* L-q-drive: extended drive via \\?\ (R11). */
    CLASSIFY_EXPECT_KIND_("\\\\?\\C:\\", 0, winstl_C_PathType_DriveLetterRooted, 1, 1);
    CLASSIFY_EXPECT_KIND_("\\\\?\\C:\\a", 0, winstl_C_PathType_DriveLetterRooted, 1, 1);
    CLASSIFY_EXPECT_KIND_W_(L"\\\\?\\C:\\a", 0, winstl_C_PathType_DriveLetterRooted, 1, 1);

    /* L-q-drive-bare / L-q-drive-rel: "\\?\" disables normalisation, so
     * drive-relative forms are not valid long paths → Invalid.
     */
    CLASSIFY_EXPECT_KIND_("\\\\?\\C:", 0, winstl_C_PathType_Invalid, 0, 0);
    CLASSIFY_EXPECT_KIND_W_(L"\\\\?\\C:", 0, winstl_C_PathType_Invalid, 0, 0);
    CLASSIFY_EXPECT_KIND_("\\\\?\\C:foo", 0, winstl_C_PathType_Invalid, 0, 0);
    CLASSIFY_EXPECT_KIND_W_(L"\\\\?\\C:foo", 0, winstl_C_PathType_Invalid, 0, 0);

    /* L-q-unc: extended UNC; no trailing sep required (R11 / R8). */
    CLASSIFY_EXPECT_KIND_("\\\\?\\UNC\\h\\s", 0, winstl_C_PathType_UncRooted, 1, 1);
    CLASSIFY_EXPECT_KIND_("\\\\?\\UNC\\h\\s\\", 0, winstl_C_PathType_UncRooted, 1, 1);
    CLASSIFY_EXPECT_KIND_("\\\\?\\UNC\\h\\s\\a", 0, winstl_C_PathType_UncRooted, 1, 1);

    /* "UNC" token is ASCII-case-insensitive (R11 policy). */
    CLASSIFY_EXPECT_KIND_("\\\\?\\unc\\h\\s", 0, winstl_C_PathType_UncRooted, 1, 1);
    CLASSIFY_EXPECT_KIND_("\\\\?\\Unc\\h\\s", 0, winstl_C_PathType_UncRooted, 1, 1);

    /* Incomplete extended UNC (prefix complete; host/share missing). */
    CLASSIFY_EXPECT_KIND_("\\\\?\\UNC\\", 0, winstl_C_PathType_UncIncomplete, 0, 0);
    CLASSIFY_EXPECT_KIND_W_(L"\\\\?\\UNC\\", 0, winstl_C_PathType_UncIncomplete, 0, 0);
    CLASSIFY_EXPECT_KIND_("\\\\?\\UNC\\h", 0, winstl_C_PathType_UncIncomplete, 0, 0);
    CLASSIFY_EXPECT_KIND_W_(L"\\\\?\\UNC\\h", 0, winstl_C_PathType_UncIncomplete, 0, 0);

    /* "\\?\UNC" lacks the trailing '\\' that opens the UNC long-path
     * dialect — remainder is the token "UNC", same class as "\\?\foo".
     */
    CLASSIFY_EXPECT_KIND_("\\\\?\\UNC", 0, winstl_C_PathType_Invalid, 0, 0);
    CLASSIFY_EXPECT_KIND_W_(L"\\\\?\\UNC", 0, winstl_C_PathType_Invalid, 0, 0);

    /* Unknown \\?\ namespace must not become UncRooted (R11). */
    CLASSIFY_EXPECT_KIND_("\\\\?\\foo\\bar", 0, winstl_C_PathType_Invalid, 0, 0);
    CLASSIFY_EXPECT_KIND_("\\\\?\\Volume{00000000-0000-0000-0000-000000000000}\\", 0, winstl_C_PathType_Invalid, 0, 0);

    /* L-device: \\.\ device / pipe namespace — unsupported → Invalid (R12). */
    CLASSIFY_EXPECT_KIND_("\\\\.\\", 0, winstl_C_PathType_Invalid, 0, 0);
    CLASSIFY_EXPECT_KIND_("\\\\.\\A:", 0, winstl_C_PathType_Invalid, 0, 0);
    CLASSIFY_EXPECT_KIND_("\\\\.\\PhysicalDrive0", 0, winstl_C_PathType_Invalid, 0, 0);
    CLASSIFY_EXPECT_KIND_("\\\\.\\pipe\\name", 0, winstl_C_PathType_Invalid, 0, 0);
    CLASSIFY_EXPECT_KIND_W_(L"\\\\.\\PhysicalDrive0", 0, winstl_C_PathType_Invalid, 0, 0);
}

static void TEST_matrix_WINDOWS_SLASH_ROOTED()
{
    CLASSIFY_EXPECT_KIND_("\\foo", 0, winstl_C_PathType_SlashRooted, 1, 0);
}

/* Result slices for sealed kinds (Finding 5).
 *
 * Conventions (WinSTL):
 * - fullPath is unused (always empty);
 * - prefix is the leading long-path / UNC marker span (0, 2, 4, or 8);
 * - root starts at input and excludes a trailing separator before the
 *   remainder (e.g. "C:" not "C:\"; "\\svr\share" not "\\svr\share\");
 * - SlashRooted leaves root empty (leading separator stays in directory);
 * - location = input without entry; directory = location without root.
 */

static void TEST_slices_SEALED_KINDS()
{
    /* Relative */
    CLASSIFY_EXPECT_SLICES_(
        "file.txt", 0, winstl_C_PathType_Relative, 0, 0
    ,   "", "", "", "", "file.txt", "file", ".txt"
    );
    CLASSIFY_EXPECT_SLICES_(
        "a/b/c", 0, winstl_C_PathType_Relative, 0, 0
    ,   "", "", "a/b/", "a/b/", "c", "c", ""
    );

    /* SlashRooted — root slice empty */
    CLASSIFY_EXPECT_SLICES_(
        "/a/b", 0, winstl_C_PathType_SlashRooted, 1, 0
    ,   "", "", "/a/", "/a/", "b", "b", ""
    );
    CLASSIFY_EXPECT_SLICES_(
        "\\foo", 0, winstl_C_PathType_SlashRooted, 1, 0
    ,   "", "", "\\", "\\", "foo", "foo", ""
    );

    /* HomeRooted */
    CLASSIFY_EXPECT_SLICES_(
        "~"
    ,   WINSTL_PATH_CLASSIFY_F_RECOGNISETILDEHOME
    ,   winstl_C_PathType_HomeRooted
    ,   1
    ,   1
    ,   "", "~", "~", "", "", "", ""
    );
    CLASSIFY_EXPECT_SLICES_(
        "~/a"
    ,   WINSTL_PATH_CLASSIFY_F_RECOGNISETILDEHOME
    ,   winstl_C_PathType_HomeRooted
    ,   1
    ,   1
    ,   "", "~", "~/", "/", "a", "a", ""
    );

    /* DriveLetterRelative / DriveLetterRooted */
    CLASSIFY_EXPECT_SLICES_(
        "C:", 0, winstl_C_PathType_DriveLetterRelative, 0, 0
    ,   "", "C:", "C:", "", "", "", ""
    );
    CLASSIFY_EXPECT_SLICES_(
        "C:foo", 0, winstl_C_PathType_DriveLetterRelative, 0, 0
    ,   "", "C:", "C:", "", "foo", "foo", ""
    );
    CLASSIFY_EXPECT_SLICES_(
        "C:\\", 0, winstl_C_PathType_DriveLetterRooted, 1, 1
    ,   "", "C:", "C:\\", "\\", "", "", ""
    );
    CLASSIFY_EXPECT_SLICES_(
        "C:\\a\\b", 0, winstl_C_PathType_DriveLetterRooted, 1, 1
    ,   "", "C:", "C:\\a\\", "\\a\\", "b", "b", ""
    );
    CLASSIFY_EXPECT_SLICES_(
        "C:\\a\\b.txt", 0, winstl_C_PathType_DriveLetterRooted, 1, 1
    ,   "", "C:", "C:\\a\\", "\\a\\", "b.txt", "b", ".txt"
    );

    /* Classic UNC */
    CLASSIFY_EXPECT_SLICES_(
        "\\\\svr\\share", 0, winstl_C_PathType_UncRooted, 1, 1
    ,   "\\\\", "\\\\svr\\share", "\\\\svr\\share", "", "", "", ""
    );
    CLASSIFY_EXPECT_SLICES_(
        "\\\\svr\\share\\", 0, winstl_C_PathType_UncRooted, 1, 1
    ,   "\\\\", "\\\\svr\\share", "\\\\svr\\share\\", "\\", "", "", ""
    );
    CLASSIFY_EXPECT_SLICES_(
        "\\\\svr\\share\\a", 0, winstl_C_PathType_UncRooted, 1, 1
    ,   "\\\\", "\\\\svr\\share", "\\\\svr\\share\\", "\\", "a", "a", ""
    );
    CLASSIFY_EXPECT_SLICES_(
        "\\\\a\\b", 0, winstl_C_PathType_UncRooted, 1, 1
    ,   "\\\\", "\\\\a\\b", "\\\\a\\b", "", "", "", ""
    );

    /* Long-path drive */
    CLASSIFY_EXPECT_SLICES_(
        "\\\\?\\C:\\", 0, winstl_C_PathType_DriveLetterRooted, 1, 1
    ,   "\\\\?\\", "\\\\?\\C:", "\\\\?\\C:\\", "\\", "", "", ""
    );
    CLASSIFY_EXPECT_SLICES_(
        "\\\\?\\C:\\a", 0, winstl_C_PathType_DriveLetterRooted, 1, 1
    ,   "\\\\?\\", "\\\\?\\C:", "\\\\?\\C:\\", "\\", "a", "a", ""
    );

    /* Long-path UNC */
    CLASSIFY_EXPECT_SLICES_(
        "\\\\?\\UNC\\h\\s", 0, winstl_C_PathType_UncRooted, 1, 1
    ,   "\\\\?\\UNC\\", "\\\\?\\UNC\\h\\s", "\\\\?\\UNC\\h\\s", "", "", "", ""
    );
    CLASSIFY_EXPECT_SLICES_(
        "\\\\?\\UNC\\h\\s\\a", 0, winstl_C_PathType_UncRooted, 1, 1
    ,   "\\\\?\\UNC\\", "\\\\?\\UNC\\h\\s", "\\\\?\\UNC\\h\\s\\", "\\", "a", "a", ""
    );
}

static void TEST_slices_SEALED_KINDS_wchar()
{
    CLASSIFY_EXPECT_SLICES_W_(
        L"C:\\a\\b", 0, winstl_C_PathType_DriveLetterRooted, 1, 1
    ,   L"", L"C:", L"C:\\a\\", L"\\a\\", L"b", L"b", L""
    );
    CLASSIFY_EXPECT_SLICES_W_(
        L"\\\\svr\\share\\a", 0, winstl_C_PathType_UncRooted, 1, 1
    ,   L"\\\\", L"\\\\svr\\share", L"\\\\svr\\share\\", L"\\", L"a", L"a", L""
    );
    CLASSIFY_EXPECT_SLICES_W_(
        L"\\\\?\\C:\\a", 0, winstl_C_PathType_DriveLetterRooted, 1, 1
    ,   L"\\\\?\\", L"\\\\?\\C:", L"\\\\?\\C:\\", L"\\", L"a", L"a", L""
    );
    CLASSIFY_EXPECT_SLICES_W_(
        L"\\\\?\\UNC\\h\\s\\a", 0, winstl_C_PathType_UncRooted, 1, 1
    ,   L"\\\\?\\UNC\\", L"\\\\?\\UNC\\h\\s", L"\\\\?\\UNC\\h\\s\\", L"\\", L"a", L"a", L""
    );
    CLASSIFY_EXPECT_SLICES_W_(
        L"file.txt", 0, winstl_C_PathType_Relative, 0, 0
    ,   L"", L"", L"", L"", L"file.txt", L"file", L".txt"
    );
}

static void TEST_slices_EARLY_RETURN_BLANK()
{
    /* Finding 6a: early-return kinds leave structural slices blank. */
    CLASSIFY_EXPECT_SLICES_BLANK_("", 0, winstl_C_PathType_Empty);
    CLASSIFY_EXPECT_SLICES_BLANK_("\\\\", 0, winstl_C_PathType_Invalid);
    CLASSIFY_EXPECT_SLICES_BLANK_("\\\\svr", 0, winstl_C_PathType_UncIncomplete);
    CLASSIFY_EXPECT_SLICES_BLANK_("\\\\a", 0, winstl_C_PathType_UncIncomplete);
    CLASSIFY_EXPECT_SLICES_BLANK_("\\\\?\\C:", 0, winstl_C_PathType_Invalid);
    CLASSIFY_EXPECT_SLICES_BLANK_("\\\\?\\UNC", 0, winstl_C_PathType_Invalid);
    CLASSIFY_EXPECT_SLICES_BLANK_("\\\\?\\UNC\\", 0, winstl_C_PathType_UncIncomplete);
    CLASSIFY_EXPECT_SLICES_BLANK_("\\\\.\\A:", 0, winstl_C_PathType_Invalid);
    CLASSIFY_EXPECT_SLICES_BLANK_("\\\\sv|r\\share", 0, winstl_C_PathType_InvalidChars);
    CLASSIFY_EXPECT_SLICES_BLANK_("a//b", 0, winstl_C_PathType_InvalidSlashRuns);
}

/* Matrix section B — dots / parts (Bite 3). */

static void TEST_numDotsDirectoryParts_EMPTY_AND_ENTRY_ONLY()
{
    CLASSIFY_EXPECT_DOTS_("", 0u, 0u);
    CLASSIFY_EXPECT_DOTS_("file.txt", 0u, 0u);
    CLASSIFY_EXPECT_DOTS_("a/b/c", 0u, 2u);
}

static void TEST_numDotsDirectoryParts_DOT_AND_DOTDOT_AS_ENTRY()
{
    CLASSIFY_EXPECT_DOTS_(".", 0u, 0u);
    CLASSIFY_EXPECT_DOTS_("..", 0u, 0u);
    CLASSIFY_EXPECT_DOTS_("foo/.", 0u, 1u);
    CLASSIFY_EXPECT_DOTS_("foo/..", 0u, 1u);
}

static void TEST_numDotsDirectoryParts_DOT_AND_DOTDOT_AS_DIRECTORY()
{
    CLASSIFY_EXPECT_DOTS_("./file", 1u, 1u);
    CLASSIFY_EXPECT_DOTS_("../file", 1u, 1u);
    CLASSIFY_EXPECT_DOTS_("a/./", 1u, 2u);
    CLASSIFY_EXPECT_DOTS_("a/../", 1u, 2u);
}

static void TEST_numDotsDirectoryParts_MIXED_DIRECTORY_PARTS()
{
    CLASSIFY_EXPECT_DOTS_("a/./b", 1u, 2u);
    CLASSIFY_EXPECT_DOTS_("a/../b", 1u, 2u);
    CLASSIFY_EXPECT_DOTS_("a/./../b", 2u, 3u);
    CLASSIFY_EXPECT_DOTS_("./.././file", 3u, 3u);
}

static void TEST_numDotsDirectoryParts_NON_EXACT_DOT_NAMES()
{
    CLASSIFY_EXPECT_DOTS_(".hidden/file", 0u, 1u);
    CLASSIFY_EXPECT_DOTS_(".../file", 0u, 1u);
    CLASSIFY_EXPECT_DOTS_("a/.b/c", 0u, 2u);
    CLASSIFY_EXPECT_DOTS_("a/..b/c", 0u, 2u);
}

static void TEST_numDotsDirectoryParts_BACKSLASH_SEPARATORS()
{
    CLASSIFY_EXPECT_DOTS_("a\\.\\b", 1u, 2u);
    CLASSIFY_EXPECT_DOTS_("a\\..\\b", 1u, 2u);
    CLASSIFY_EXPECT_DOTS_(".\\..\\.\\file", 3u, 3u);
    CLASSIFY_EXPECT_DOTS_("foo\\.", 0u, 1u);
}

static void TEST_numDotsDirectoryParts_DRIVE_ROOTED()
{
    CLASSIFY_EXPECT_DOTS_("C:\\a\\b", 0u, 2u);
    CLASSIFY_EXPECT_DOTS_("C:\\a\\.\\b", 1u, 3u);
    CLASSIFY_EXPECT_DOTS_("C:/a/./b", 1u, 3u);
    CLASSIFY_EXPECT_DOTS_("C:a\\.\\b", 1u, 2u);
}

/* Finding 9: wchar parity for matrix section B (same rows as char suite). */
static void TEST_numDotsDirectoryParts_wchar()
{
    CLASSIFY_EXPECT_DOTS_W_(L"", 0u, 0u);
    CLASSIFY_EXPECT_DOTS_W_(L"file.txt", 0u, 0u);
    CLASSIFY_EXPECT_DOTS_W_(L"a/b/c", 0u, 2u);

    CLASSIFY_EXPECT_DOTS_W_(L".", 0u, 0u);
    CLASSIFY_EXPECT_DOTS_W_(L"..", 0u, 0u);
    CLASSIFY_EXPECT_DOTS_W_(L"foo/.", 0u, 1u);
    CLASSIFY_EXPECT_DOTS_W_(L"foo/..", 0u, 1u);

    CLASSIFY_EXPECT_DOTS_W_(L"./file", 1u, 1u);
    CLASSIFY_EXPECT_DOTS_W_(L"../file", 1u, 1u);
    CLASSIFY_EXPECT_DOTS_W_(L"a/./", 1u, 2u);
    CLASSIFY_EXPECT_DOTS_W_(L"a/../", 1u, 2u);

    CLASSIFY_EXPECT_DOTS_W_(L"a/./b", 1u, 2u);
    CLASSIFY_EXPECT_DOTS_W_(L"a/../b", 1u, 2u);
    CLASSIFY_EXPECT_DOTS_W_(L"a/./../b", 2u, 3u);
    CLASSIFY_EXPECT_DOTS_W_(L"./.././file", 3u, 3u);

    CLASSIFY_EXPECT_DOTS_W_(L".hidden/file", 0u, 1u);
    CLASSIFY_EXPECT_DOTS_W_(L".../file", 0u, 1u);
    CLASSIFY_EXPECT_DOTS_W_(L"a/.b/c", 0u, 2u);
    CLASSIFY_EXPECT_DOTS_W_(L"a/..b/c", 0u, 2u);

    CLASSIFY_EXPECT_DOTS_W_(L"a\\.\\b", 1u, 2u);
    CLASSIFY_EXPECT_DOTS_W_(L"a\\..\\b", 1u, 2u);
    CLASSIFY_EXPECT_DOTS_W_(L".\\..\\.\\file", 3u, 3u);
    CLASSIFY_EXPECT_DOTS_W_(L"foo\\.", 0u, 1u);

    CLASSIFY_EXPECT_DOTS_W_(L"C:\\a\\b", 0u, 2u);
    CLASSIFY_EXPECT_DOTS_W_(L"C:\\a\\.\\b", 1u, 3u);
    CLASSIFY_EXPECT_DOTS_W_(L"C:/a/./b", 1u, 3u);
    CLASSIFY_EXPECT_DOTS_W_(L"C:a\\.\\b", 1u, 2u);
}

} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */
