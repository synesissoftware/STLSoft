/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/filesystem/io_functions.read_line/entry.cpp
 *
 * Purpose: Unit-test
 *
 * Created: 11th August 2008
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <stlsoft/filesystem/io_functions/read_line.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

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

    // LF-only
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_EMPTY();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_SINGLE_CHAR();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_ALPHABET();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_LF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_CRLF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_CR_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl();

    // CR-only
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_EMPTY();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_SINGLE_CHAR();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_ALPHABET();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_CR();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_LF_CR();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_LF_LF_CR();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_LF_LF_LF_CR();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_LF_LF_LF_LF_LF_LF_LF_LF_LF_LF_CR();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_LF_LF_LF_LF_LF_CRLF_LF_LF_LF_LF_CR();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_abc_CR_def_LF_ghi_CRLF_jkl();

    // CRLF-only
    static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_EMPTY();
    static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_SINGLE_CHAR();
    static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_ALPHABET();
    static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_CRLF();
    static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_CR_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_CR_CR_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF();
    static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl();

    // LF or CR (but not CRLF)
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_EMPTY();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_SINGLE_CHAR();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_ALPHABET();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_LF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_CRLF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_abc_CR_def_LF_ghi_CRLF_jkl();

    // LF or CRLF
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_EMPTY();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_SINGLE_CHAR();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_ALPHABET();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_LF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CRLF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CRLF_LF_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF();
    static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl();

    // CR or CRLF
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_EMPTY();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_SINGLE_CHAR();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_ALPHABET();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_LF();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CRLF();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CRLF_LF_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF();
    static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl();

    // 0 === (LF or CR or CRLF)
    static void TEST_read_from_char_buffer_flags_t_0_EMPTY();
    static void TEST_read_from_char_buffer_flags_t_0_SINGLE_CHAR();
    static void TEST_read_from_char_buffer_flags_t_0_ALPHABET();
    static void TEST_read_from_char_buffer_flags_t_0_LF();
    static void TEST_read_from_char_buffer_flags_t_0_CRLF();
    static void TEST_read_from_char_buffer_flags_t_0_CR_CRLF();
    static void TEST_read_from_char_buffer_flags_t_0_CRLF_LF_CR_CRLF();
    static void TEST_read_from_char_buffer_flags_t_0_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_char_buffer_flags_t_0_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_char_buffer_flags_t_0_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF();
    static void TEST_read_from_char_buffer_flags_t_0_abc_CR_def_LF_ghi_CRLF_jkl();


    // LF-only
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_EMPTY();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_SINGLE_CHAR();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_ALPHABET();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_LF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_CRLF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_CR_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl();

    // CR-only
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_EMPTY();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_SINGLE_CHAR();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_ALPHABET();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_CR();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_LF_CR();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_LF_LF_CR();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_LF_LF_LF_CR();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_LF_LF_LF_LF_LF_LF_LF_LF_LF_LF_CR();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_LF_LF_LF_LF_LF_CRLF_LF_LF_LF_LF_CR();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_abc_CR_def_LF_ghi_CRLF_jkl();

    // CRLF-only
    static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_EMPTY();
    static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_SINGLE_CHAR();
    static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_ALPHABET();
    static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_CRLF();
    static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_CR_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_CR_CR_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF();
    static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl();

    // LF or CR (but not CRLF)
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_EMPTY();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_SINGLE_CHAR();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_ALPHABET();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_LF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_CRLF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_abc_CR_def_LF_ghi_CRLF_jkl();

    // LF or CRLF
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_EMPTY();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_SINGLE_CHAR();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_ALPHABET();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_LF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CRLF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CRLF_LF_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF();
    static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl();

    // CR or CRLF
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_EMPTY();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_SINGLE_CHAR();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_ALPHABET();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_LF();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CRLF();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CRLF_LF_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF();
    static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl();

    // 0 === (LF or CR or CRLF)
    static void TEST_read_from_iterator_range_flags_t_0_EMPTY();
    static void TEST_read_from_iterator_range_flags_t_0_SINGLE_CHAR();
    static void TEST_read_from_iterator_range_flags_t_0_ALPHABET();
    static void TEST_read_from_iterator_range_flags_t_0_LF();
    static void TEST_read_from_iterator_range_flags_t_0_CRLF();
    static void TEST_read_from_iterator_range_flags_t_0_CR_CRLF();
    static void TEST_read_from_iterator_range_flags_t_0_CRLF_LF_CR_CRLF();
    static void TEST_read_from_iterator_range_flags_t_0_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_iterator_range_flags_t_0_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF();
    static void TEST_read_from_iterator_range_flags_t_0_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF();
    static void TEST_read_from_iterator_range_flags_t_0_abc_CR_def_LF_ghi_CRLF_jkl();
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char *argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("test.unit.stlsoft.filesystem.io_functions.read_line", verbosity))
    {
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_EMPTY);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_SINGLE_CHAR);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_ALPHABET);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_LF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl);

        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_EMPTY);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_SINGLE_CHAR);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_ALPHABET);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_CR);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_LF_CR);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_LF_LF_CR);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_LF_LF_LF_CR);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_LF_LF_LF_LF_LF_LF_LF_LF_LF_LF_CR);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_LF_LF_LF_LF_LF_CRLF_LF_LF_LF_LF_CR);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_abc_CR_def_LF_ghi_CRLF_jkl);

        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrLfAsEOL_EMPTY);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrLfAsEOL_SINGLE_CHAR);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrLfAsEOL_ALPHABET);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrLfAsEOL_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrLfAsEOL_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrLfAsEOL_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrLfAsEOL_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl);

        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_EMPTY);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_SINGLE_CHAR);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_ALPHABET);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_LF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_abc_CR_def_LF_ghi_CRLF_jkl);

        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_EMPTY);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_SINGLE_CHAR);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_ALPHABET);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_LF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CRLF_LF_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl);

        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_EMPTY);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_SINGLE_CHAR);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_ALPHABET);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_LF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CRLF_LF_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl);

        XTESTS_RUN_CASE(TEST_read_from_char_buffer_flags_t_0_EMPTY);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_flags_t_0_SINGLE_CHAR);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_flags_t_0_ALPHABET);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_flags_t_0_LF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_flags_t_0_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_flags_t_0_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_flags_t_0_CRLF_LF_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_flags_t_0_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_flags_t_0_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_flags_t_0_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_char_buffer_flags_t_0_abc_CR_def_LF_ghi_CRLF_jkl);

        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_EMPTY);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_SINGLE_CHAR);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_ALPHABET);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_LF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl);

        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_EMPTY);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_SINGLE_CHAR);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_ALPHABET);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_CR);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_LF_CR);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_LF_LF_CR);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_LF_LF_LF_CR);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_LF_LF_LF_LF_LF_LF_LF_LF_LF_LF_CR);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_LF_LF_LF_LF_LF_CRLF_LF_LF_LF_LF_CR);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_abc_CR_def_LF_ghi_CRLF_jkl);

        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrLfAsEOL_EMPTY);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrLfAsEOL_SINGLE_CHAR);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrLfAsEOL_ALPHABET);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrLfAsEOL_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrLfAsEOL_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrLfAsEOL_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrLfAsEOL_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl);

        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_EMPTY);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_SINGLE_CHAR);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_ALPHABET);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_LF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_abc_CR_def_LF_ghi_CRLF_jkl);

        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_EMPTY);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_SINGLE_CHAR);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_ALPHABET);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_LF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CRLF_LF_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl);

        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_EMPTY);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_SINGLE_CHAR);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_ALPHABET);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_LF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CRLF_LF_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl);

        XTESTS_RUN_CASE(TEST_read_from_iterator_range_flags_t_0_EMPTY);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_flags_t_0_SINGLE_CHAR);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_flags_t_0_ALPHABET);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_flags_t_0_LF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_flags_t_0_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_flags_t_0_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_flags_t_0_CRLF_LF_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_flags_t_0_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_flags_t_0_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_flags_t_0_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF);
        XTESTS_RUN_CASE(TEST_read_from_iterator_range_flags_t_0_abc_CR_def_LF_ghi_CRLF_jkl);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    using stlsoft::readers::read_from_char_buffer;
    using stlsoft::readers::read_from_iterator_range;
    using stlsoft::read_line_flags;

#if 0
    template <typename S>
    bool read_line(char const* buffer, int cchBuffer, S& line, stlsoft::read_line_flags::flags_t flags)
    {
        stlsoft::read_line_impl::read_from_char_buffer  policy(buffer, (cchBuffer < 0) ? ::strlen(buffer) : cchBuffer);

        return stlsoft::read_line_impl::read_line(policy, line, flags);
    }
#endif /* 0 */

    template<   typename P
            ,   typename S
            >
    bool read_line_from_policy(P& policy, S& line, stlsoft::read_line_flags::flags_t flags)
    {
        return stlsoft::read_line_impl::read_line(policy, line, flags);
    }


static void TEST_read_from_char_buffer_recogniseLfAsEOL_EMPTY()
{
    read_from_char_buffer   policy("", 0);
    std::string             line0;

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_SINGLE_CHAR()
{
    read_from_char_buffer   policy("a", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_ALPHABET()
{
    read_from_char_buffer   policy("abcdefghijklmnopqrstuvwxyz", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(26u, line0.size());
    TEST_MS_EQ_APPROX("abcdefghijklmnopqrstuvwxyz", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_LF()
{
    read_from_char_buffer   policy("\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_CRLF()
{
    read_from_char_buffer   policy("\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_CR_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\r\r\r\r\r\r\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(10u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r\r\r\r\r\r\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\r\r\r\n\r\r\r\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r\r\r", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF()
{
    read_from_char_buffer   policy("a\rb\nc\r\nd\re\nf\r\ng\rh\ni\r\nj\rk\nl\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("a\rb", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("c\r", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("d\re", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("f\r", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("g\rh", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("i\r", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("j\rk", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("l\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl()
{
    read_from_char_buffer   policy("abc\rdef\nghi\r\njkl", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(7u, line0.size());
    TEST_MS_EQ_APPROX("abc\rdef", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(4u, line0.size());
    TEST_MS_EQ_APPROX("ghi\r", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("jkl", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_EMPTY()
{
    read_from_char_buffer   policy("", 0);
    std::string             line0;

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_SINGLE_CHAR()
{
    read_from_char_buffer   policy("a", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_ALPHABET()
{
    read_from_char_buffer   policy("abcdefghijklmnopqrstuvwxyz", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(26u, line0.size());
    TEST_MS_EQ_APPROX("abcdefghijklmnopqrstuvwxyz", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_CR()
{
    read_from_char_buffer   policy("\r", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_LF_CR()
{
    read_from_char_buffer   policy("\n\r", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("\n", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_LF_LF_CR()
{
    read_from_char_buffer   policy("\n\n\r", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("\n\n", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_LF_LF_LF_CR()
{
    read_from_char_buffer   policy("\n\n\n\r", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("\n\n\n", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_LF_LF_LF_LF_LF_LF_LF_LF_LF_LF_CR()
{
    read_from_char_buffer   policy("\n\n\n\n\n\n\n\n\n\n\r", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(10u, line0.size());
    TEST_MS_EQ_APPROX("\n\n\n\n\n\n\n\n\n\n", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_LF_LF_LF_LF_LF_CRLF_LF_LF_LF_LF_CR()
{
    read_from_char_buffer   policy("\n\n\n\n\n\r\n\n\n\n\n\r", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("\n\n\n\n\n", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("\n\n\n\n\n", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF()
{
    read_from_char_buffer   policy("a\rb\nc\r\nd\re\nf\r\ng\rh\ni\r\nj\rk\nl\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("b\nc", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("\nd", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("e\nf", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("\ng", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("h\ni", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("\nj", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("k\nl", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("\n", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_abc_CR_def_LF_ghi_CRLF_jkl()
{
    read_from_char_buffer   policy("abc\rdef\nghi\r\njkl", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("abc", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(7u, line0.size());
    TEST_MS_EQ_APPROX("def\nghi", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(4u, line0.size());
    TEST_MS_EQ_APPROX("\njkl", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_EMPTY()
{
    read_from_char_buffer   policy("", 0);
    std::string             line0;

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_SINGLE_CHAR()
{
    read_from_char_buffer   policy("a", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_ALPHABET()
{
    read_from_char_buffer   policy("abcdefghijklmnopqrstuvwxyz", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(26u, line0.size());
    TEST_MS_EQ_APPROX("abcdefghijklmnopqrstuvwxyz", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_CRLF()
{
    read_from_char_buffer   policy("\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_CR_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_CR_CR_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\r\r\r\r\r\r\r\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(10u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r\r\r\r\r\r\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\r\r\r\r\n\r\r\r\r\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r\r\r", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF()
{
    read_from_char_buffer   policy("a\rb\nc\r\nd\re\nf\r\ng\rh\ni\r\nj\rk\nl\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("a\rb\nc", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("d\re\nf", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("g\rh\ni", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("j\rk\nl", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl()
{
    read_from_char_buffer   policy("abc\rdef\nghi\r\njkl", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(11u, line0.size());
    TEST_MS_EQ_APPROX("abc\rdef\nghi", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("jkl", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_EMPTY()
{
    read_from_char_buffer   policy("", 0);
    std::string             line0;

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_SINGLE_CHAR()
{
    read_from_char_buffer   policy("a", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_ALPHABET()
{
    read_from_char_buffer   policy("abcdefghijklmnopqrstuvwxyz", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(26u, line0.size());
    TEST_MS_EQ_APPROX("abcdefghijklmnopqrstuvwxyz", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_LF()
{
    read_from_char_buffer   policy("\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_CRLF()
{
    read_from_char_buffer   policy("\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\r\r\r\r\r\r\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\r\r\r\n\r\r\r\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF()
{
    read_from_char_buffer   policy("a\rb\nc\r\nd\re\nf\r\ng\rh\ni\r\nj\rk\nl\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("b", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("c", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("d", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("e", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("f", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("g", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("h", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("i", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("j", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("k", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("l", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrAsEOL_abc_CR_def_LF_ghi_CRLF_jkl()
{
    read_from_char_buffer   policy("abc\rdef\nghi\r\njkl", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("abc", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("def", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("ghi", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("jkl", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_EMPTY()
{
    read_from_char_buffer   policy("", 0);
    std::string             line0;

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_SINGLE_CHAR()
{
    read_from_char_buffer   policy("a", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_ALPHABET()
{
    read_from_char_buffer   policy("abcdefghijklmnopqrstuvwxyz", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(26u, line0.size());
    TEST_MS_EQ_APPROX("abcdefghijklmnopqrstuvwxyz", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_LF()
{
    read_from_char_buffer   policy("\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CRLF()
{
    read_from_char_buffer   policy("\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CRLF_LF_CR_CRLF()
{
    read_from_char_buffer   policy("\r\n\n\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\r\r\r\r\r\r\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(9u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r\r\r\r\r\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\r\r\r\n\r\r\r\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(4u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r\r", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(4u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF()
{
    read_from_char_buffer   policy("a\rb\nc\r\nd\re\nf\r\ng\rh\ni\r\nj\rk\nl\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("a\rb", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("c", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("d\re", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("f", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("g\rh", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("i", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("j\rk", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("l", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl()
{
    read_from_char_buffer   policy("abc\rdef\nghi\r\njkl", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(7u, line0.size());
    TEST_MS_EQ_APPROX("abc\rdef", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("ghi", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("jkl", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_EMPTY()
{
    read_from_char_buffer   policy("", 0);
    std::string             line0;

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_SINGLE_CHAR()
{
    read_from_char_buffer   policy("a", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_ALPHABET()
{
    read_from_char_buffer   policy("abcdefghijklmnopqrstuvwxyz", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(26u, line0.size());
    TEST_MS_EQ_APPROX("abcdefghijklmnopqrstuvwxyz", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_LF()
{
    read_from_char_buffer   policy("\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("\n", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CRLF()
{
    read_from_char_buffer   policy("\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CRLF_LF_CR_CRLF()
{
    read_from_char_buffer   policy("\r\n\n\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("\n", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\r\r\r\r\r\r\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\r\r\r\n\r\r\r\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF()
{
    read_from_char_buffer   policy("a\rb\nc\r\nd\re\nf\r\ng\rh\ni\r\nj\rk\nl\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("b\nc", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("d", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("e\nf", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("g", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("h\ni", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("j", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("k\nl", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl()
{
    read_from_char_buffer   policy("abc\rdef\nghi\r\njkl", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("abc", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(7u, line0.size());
    TEST_MS_EQ_APPROX("def\nghi", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("jkl", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_flags_t_0_EMPTY()
{
    read_from_char_buffer   policy("", 0);
    std::string             line0;

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_flags_t_0_SINGLE_CHAR()
{
    read_from_char_buffer   policy("a", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_flags_t_0_ALPHABET()
{
    read_from_char_buffer   policy("abcdefghijklmnopqrstuvwxyz", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(26u, line0.size());
    TEST_MS_EQ_APPROX("abcdefghijklmnopqrstuvwxyz", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_flags_t_0_LF()
{
    read_from_char_buffer   policy("\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_flags_t_0_CRLF()
{
    read_from_char_buffer   policy("\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_flags_t_0_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_flags_t_0_CRLF_LF_CR_CRLF()
{
    read_from_char_buffer   policy("\r\n\n\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_flags_t_0_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\r\r\r\r\r\r\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_flags_t_0_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF()
{
    read_from_char_buffer   policy("\r\r\r\r\r\n\r\r\r\r\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_flags_t_0_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF()
{
    read_from_char_buffer   policy("a\rb\nc\r\nd\re\nf\r\ng\rh\ni\r\nj\rk\nl\r\n", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("b", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("c", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("d", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("e", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("f", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("g", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("h", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("i", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("j", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("k", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("l", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_char_buffer_flags_t_0_abc_CR_def_LF_ghi_CRLF_jkl()
{
    read_from_char_buffer   policy("abc\rdef\nghi\r\njkl", -1);
    std::string             line0;

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("abc", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("def", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("ghi", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("jkl", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_EMPTY()
{
    std::string const   input("");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_SINGLE_CHAR()
{
    std::string const   input("a");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_ALPHABET()
{
    std::string const   input("abcdefghijklmnopqrstuvwxyz");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(26u, line0.size());
    TEST_MS_EQ_APPROX("abcdefghijklmnopqrstuvwxyz", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_LF()
{
    std::string const   input("\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_CRLF()
{
    std::string const   input("\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_CR_CRLF()
{
    std::string const   input("\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_CR_CR_CRLF()
{
    std::string const   input("\r\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF()
{
    std::string const   input("\r\r\r\r\r\r\r\r\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(10u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r\r\r\r\r\r\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF()
{
    std::string const   input("\r\r\r\r\r\n\r\r\r\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r\r\r", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF()
{
    std::string const   input("a\rb\nc\r\nd\re\nf\r\ng\rh\ni\r\nj\rk\nl\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("a\rb", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("c\r", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("d\re", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("f\r", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("g\rh", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("i\r", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("j\rk", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("l\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl()
{
    std::string const   input("abc\rdef\nghi\r\njkl");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(7u, line0.size());
    TEST_MS_EQ_APPROX("abc\rdef", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(4u, line0.size());
    TEST_MS_EQ_APPROX("ghi\r", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("jkl", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_EMPTY()
{
    std::string const   input("");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_SINGLE_CHAR()
{
    std::string const   input("a");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_ALPHABET()
{
    std::string const   input("abcdefghijklmnopqrstuvwxyz");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(26u, line0.size());
    TEST_MS_EQ_APPROX("abcdefghijklmnopqrstuvwxyz", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_CR()
{
    std::string const   input("\r");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_LF_CR()
{
    std::string const   input("\n\r");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("\n", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_LF_LF_CR()
{
    std::string const   input("\n\n\r");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("\n\n", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_LF_LF_LF_CR()
{
    std::string const   input("\n\n\n\r");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("\n\n\n", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_LF_LF_LF_LF_LF_LF_LF_LF_LF_LF_CR()
{
    std::string const   input("\n\n\n\n\n\n\n\n\n\n\r");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(10u, line0.size());
    TEST_MS_EQ_APPROX("\n\n\n\n\n\n\n\n\n\n", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_LF_LF_LF_LF_LF_CRLF_LF_LF_LF_LF_CR()
{
    std::string const   input("\n\n\n\n\n\r\n\n\n\n\n\r");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("\n\n\n\n\n", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("\n\n\n\n\n", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF()
{
    std::string const   input("a\rb\nc\r\nd\re\nf\r\ng\rh\ni\r\nj\rk\nl\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("b\nc", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("\nd", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("e\nf", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("\ng", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("h\ni", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("\nj", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("k\nl", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("\n", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_abc_CR_def_LF_ghi_CRLF_jkl()
{
    std::string const   input("abc\rdef\nghi\r\njkl");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("abc", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(7u, line0.size());
    TEST_MS_EQ_APPROX("def\nghi", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(4u, line0.size());
    TEST_MS_EQ_APPROX("\njkl", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_EMPTY()
{
    std::string const   input("");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_SINGLE_CHAR()
{
    std::string const   input("a");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_ALPHABET()
{
    std::string const   input("abcdefghijklmnopqrstuvwxyz");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(26u, line0.size());
    TEST_MS_EQ_APPROX("abcdefghijklmnopqrstuvwxyz", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_CRLF()
{
    std::string const   input("\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_CR_CRLF()
{
    std::string const   input("\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_CR_CR_CRLF()
{
    std::string const   input("\r\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(2u, line0.size());
    TEST_MS_EQ_APPROX("\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_CR_CR_CR_CRLF()
{
    std::string const   input("\r\r\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF()
{
    std::string const   input("\r\r\r\r\r\r\r\r\r\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(10u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r\r\r\r\r\r\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CR_CRLF()
{
    std::string const   input("\r\r\r\r\r\r\n\r\r\r\r\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r\r\r", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF()
{
    std::string const   input("a\rb\nc\r\nd\re\nf\r\ng\rh\ni\r\nj\rk\nl\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("a\rb\nc", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("d\re\nf", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("g\rh\ni", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(5u, line0.size());
    TEST_MS_EQ_APPROX("j\rk\nl", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl()
{
    std::string const   input("abc\rdef\nghi\r\njkl");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(11u, line0.size());
    TEST_MS_EQ_APPROX("abc\rdef\nghi", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("jkl", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_EMPTY()
{
    std::string const   input("");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_SINGLE_CHAR()
{
    std::string const   input("a");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_ALPHABET()
{
    std::string const   input("abcdefghijklmnopqrstuvwxyz");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(26u, line0.size());
    TEST_MS_EQ_APPROX("abcdefghijklmnopqrstuvwxyz", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_LF()
{
    std::string const   input("\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_CRLF()
{
    std::string const   input("\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CRLF()
{
    std::string const   input("\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CR_CRLF()
{
    std::string const   input("\r\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF()
{
    std::string const   input("\r\r\r\r\r\r\r\r\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF()
{
    std::string const   input("\r\r\r\r\r\n\r\r\r\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF()
{
    std::string const   input("a\rb\nc\r\nd\re\nf\r\ng\rh\ni\r\nj\rk\nl\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("b", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("c", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("d", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("e", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("f", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("g", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("h", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("i", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("j", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("k", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("l", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrAsEOL_abc_CR_def_LF_ghi_CRLF_jkl()
{
    std::string const   input("abc\rdef\nghi\r\njkl");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("abc", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("def", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("ghi", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("jkl", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_EMPTY()
{
    std::string const   input("");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_SINGLE_CHAR()
{
    std::string const   input("a");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_ALPHABET()
{
    std::string const   input("abcdefghijklmnopqrstuvwxyz");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(26u, line0.size());
    TEST_MS_EQ_APPROX("abcdefghijklmnopqrstuvwxyz", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_LF()
{
    std::string const   input("\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CRLF()
{
    std::string const   input("\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CR_CRLF()
{
    std::string const   input("\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CRLF_LF_CR_CRLF()
{
    std::string const   input("\r\n\n\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF()
{
    std::string const   input("\r\r\r\r\r\r\r\r\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(9u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r\r\r\r\r\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF()
{
    std::string const   input("\r\r\r\r\r\n\r\r\r\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(4u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r\r", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(4u, line0.size());
    TEST_MS_EQ_APPROX("\r\r\r\r", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF()
{
    std::string const   input("a\rb\nc\r\nd\re\nf\r\ng\rh\ni\r\nj\rk\nl\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("a\rb", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("c", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("d\re", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("f", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("g\rh", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("i", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("j\rk", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("l", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseLfAsEOL_OR_recogniseCrLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl()
{
    std::string const   input("abc\rdef\nghi\r\njkl");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(7u, line0.size());
    TEST_MS_EQ_APPROX("abc\rdef", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("ghi", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("jkl", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseLfAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_EMPTY()
{
    std::string const   input("");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_SINGLE_CHAR()
{
    std::string const   input("a");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_ALPHABET()
{
    std::string const   input("abcdefghijklmnopqrstuvwxyz");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(26u, line0.size());
    TEST_MS_EQ_APPROX("abcdefghijklmnopqrstuvwxyz", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_LF()
{
    std::string const   input("\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("\n", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CRLF()
{
    std::string const   input("\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CR_CRLF()
{
    std::string const   input("\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CRLF_LF_CR_CRLF()
{
    std::string const   input("\r\n\n\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("\n", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF()
{
    std::string const   input("\r\r\r\r\r\r\r\r\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF()
{
    std::string const   input("\r\r\r\r\r\n\r\r\r\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF()
{
    std::string const   input("a\rb\nc\r\nd\re\nf\r\ng\rh\ni\r\nj\rk\nl\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("b\nc", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("d", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("e\nf", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("g", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("h\ni", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("j", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("k\nl", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_recogniseCrAsEOL_OR_recogniseCrLfAsEOL_abc_CR_def_LF_ghi_CRLF_jkl()
{
    std::string const   input("abc\rdef\nghi\r\njkl");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("abc", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(7u, line0.size());
    TEST_MS_EQ_APPROX("def\nghi", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("jkl", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::recogniseCrAsEOL | read_line_flags::recogniseCrLfAsEOL));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_flags_t_0_EMPTY()
{
    std::string const   input("");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_flags_t_0_SINGLE_CHAR()
{
    std::string const   input("a");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_flags_t_0_ALPHABET()
{
    std::string const   input("abcdefghijklmnopqrstuvwxyz");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(26u, line0.size());
    TEST_MS_EQ_APPROX("abcdefghijklmnopqrstuvwxyz", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_flags_t_0_LF()
{
    std::string const   input("\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_flags_t_0_CRLF()
{
    std::string const   input("\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_flags_t_0_CR_CRLF()
{
    std::string const   input("\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_flags_t_0_CRLF_LF_CR_CRLF()
{
    std::string const   input("\r\n\n\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_flags_t_0_CR_CR_CR_CR_CR_CR_CR_CR_CR_CRLF()
{
    std::string const   input("\r\r\r\r\r\r\r\r\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_flags_t_0_CR_CR_CR_CR_CRLF_CR_CR_CR_CR_CRLF()
{
    std::string const   input("\r\r\r\r\r\n\r\r\r\r\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_flags_t_0_a_CR_b_LF_c_CRLF_d_CR_e_LF_f_CRLF_g_CR_h_LF_i_CRLF_j_CR_k_LF_l_CRLF()
{
    std::string const   input("a\rb\nc\r\nd\re\nf\r\ng\rh\ni\r\nj\rk\nl\r\n");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("a", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("b", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("c", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("d", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("e", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("f", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("g", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("h", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("i", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("j", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("k", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(1u, line0.size());
    TEST_MS_EQ_APPROX("l", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}

static void TEST_read_from_iterator_range_flags_t_0_abc_CR_def_LF_ghi_CRLF_jkl()
{
    std::string const   input("abc\rdef\nghi\r\njkl");
    std::string         line0;

    read_from_iterator_range<std::string::const_iterator> policy(input.begin(), input.end());

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("abc", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("def", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("ghi", line0);

    TEST_BOOLEAN_EQ(true, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(3u, line0.size());
    TEST_MS_EQ_APPROX("jkl", line0);

    TEST_BOOLEAN_EQ(false, read_line_from_policy(policy, line0, read_line_flags::flags_t(0)));
    TEST_INT_EQ(0u, line0.size());
    TEST_MS_EQ_APPROX("", line0);
}
} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */

