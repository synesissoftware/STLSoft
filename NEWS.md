# STLSoft - News <!-- omit in toc -->


| Date                | News Item                           | Details |
| ------------------- | ----------------------------------- | ------- |
| 7th January 2027    | Release of [**STLSoft** 1.12.0-alpha7](https://github.com/synesissoftware/STLSoft/releases/tag/1.12.0-alpha7) | `stlsoft::ljust()`, `stlsoft::mjust()`, and `stlsoft::rjust()` stream inserters; unit suites **test.unit.stlsoft.inserters.ljust**, **.mjust**, and **.rjust**; |
| 6th January 2027    | Release of [**STLSoft** 1.12.0-alpha6](https://github.com/synesissoftware/STLSoft/releases/tag/1.12.0-alpha6) | complete `path_is_*` and PlatformSTL intersecting `path_classify`; `get_root_len_` removed; **PlatformSTL**, **UNIXSTL**, and **WinSTL** root headers require **STLSoft** 1.12.0-alpha6; |
| 5th January 2027    | Release of [**STLSoft** 1.12.0-alpha5](https://github.com/synesissoftware/STLSoft/releases/tag/1.12.0-alpha5) | current-release stamps and **_STLSOFT_VER** moved to **1.12.0-alpha5**; |
| 4th January 2027    | Release of [**STLSoft** 1.12.0-alpha4](https://github.com/synesissoftware/STLSoft/releases/tag/1.12.0-alpha4) | C slice trim: `stlsoft_C_string_trim_{left,right,all}_{m,w}()` and `_chars_` forms in **trim_functions.h**; empty result is `""` / `L""` |
| 3rd January 2027    | Release of [**STLSoft** 1.12.0-alpha3](https://github.com/synesissoftware/STLSoft/releases/tag/1.12.0-alpha3) | remaining `std::swap` specialisations gated behind `STLSOFT_ALLOW_std_swap_SPECIALISATIONS`; free `winstl::swap()` for `reg_key`; **memory_mapped_file** tests use the gold swap form; **COMSTL**, **UNIXSTL**, and **WinSTL** root headers require **STLSoft** 1.12.0-alpha3; |
| 2nd January 2027    | Release of [**STLSoft** 1.12.0-alpha2](https://github.com/synesissoftware/STLSoft/releases/tag/1.12.0-alpha2) | `exception_string::swap()` and `stlsoft::swap()`; `std::swap` specialisations gated behind `STLSOFT_ALLOW_std_swap_SPECIALISATIONS`; ADL and `stlsoft::swap()` unit tests; **swap** gold note **strategy/concepts/swap.md**; subproject headers require **STLSoft** 1.12.0-alpha2; |
| 1st January 2027    | Release of [**STLSoft** 1.12.0-alpha1](https://github.com/synesissoftware/STLSoft/releases/tag/1.12.0-alpha1) | Clang `STLSOFT_ASSERT()` capability macros; subproject headers require **STLSoft** 1.12.0-alpha1; `get_root_len_()` `#error` deferred to **1.12.0-beta1**; **exception_string** swap tests remain gated until **1.13**; **Resizeable Buffer** gold note moved to **strategy/concepts/resizable_buffer.md**; |
| 31st December 2026  | Release of [**STLSoft** 1.11.14](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.14) | `ppFile` addresses the path basename; `get_full_path_name` size-probe and trailing-separator `ppFile`; `BSTR_policy::clear()` nulls the freed pointer; `clipboard_scope::owner()` clears last-error; `basic_resource_id` zeros 64-bit storage; `basic_path::pop()` removes a trailing-separator last part; Visual C++ zero-count `vsnprintf` / `vsnwprintf` uses `_vscprintf()` / `_vscwprintf()`; Windows `.cmd` runners report failing programs; environment-variable names verified case-insensitive on Windows; **generate_doxygen.sh** converts the tree once; |
| 28th December 2026  | Release of [**STLSoft** 1.11.13](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.13) | unit- and component-test case function names canonicalised; comment and Doxygen **filesystem** / **nonmutating** house forms; Doxygen generator, front-page group links, and public file-level API markup; **strategy/COMPONENTS-INVENTORY.md** and **README.md** refreshed to **1.11.13**, with a **Developer Experience** section; internal-repo runtime unit and component coverage restored; `stlsoft::split()` GCC fall-through annotated; `findfile_sequence` directory multi-pattern constructor initialises `m_directory`; `path_squeeze` zero-capacity tests no longer pass `NULL` to `TEST_MS_EQ`; `method_cast` VARIANT helper defined in `comstl_project`; MSVC `/WX` residuals in restored tests; `integral_limits` member constants defined for MinGW odr-use; **wait_functions** avoids `TEST_INT_EQ_ANY_OF2` under MSVC `/WX`; **os_version** mock structs omit `{ 0 }` under MinGW `-Wmissing-field-initializers`; `end of file` tails normalised across **include/**, **examples/**, and **test/**; auto-generated `Note:` removed from test programs that exercise their component; |
| 14th December 2026  | Release of [**STLSoft** 1.11.12](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.12) | `format_bytes()` line-separator and overflow residuals; **COMSTL** C-API defect cluster (`olestring`, error-info, task memory, refcount, stream) and **1.10.5**; **WinSTL** controls / shell memory / window message / GDI cluster and **1.13.1**; **InetSTL** UDS helper docs; |
| 12th December 2026  | Release of [STLSoft 1.11.11](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.11) | `stlsoft::fast_strftime()` / `fast_wcsftime()` defect hardening (unsupported/unknown codes, `%#%`, `%#j`, `cchDest == 0`, years ≥ 10000, hashed exact-fit); unit and performance suites; **TODO.md** **1.12** tracks GNU `%-` and remaining stubs |
| 10th December 2026  | Release of [**STLSoft** 1.11.11](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.11) | `stlsoft::fast_strftime()` / `fast_wcsftime()` defect hardening (unsupported/unknown codes, `%#%`, `%#j`, `cchDest == 0`, years ≥ 10000, hashed exact-fit); scan until the format NUL, one dispatch per conversion, unhashed `%Y-%m-%d` and `%H:%M:%S` fused to `%F` and `%T`; unit and performance suites (MSVC skips `strftime()` for year ≥ 10000); **TODO.md** **1.12** tracks GNU `%-` and remaining stubs; unit and performance suites; const `cbegin()` / `cend()` and, where reverse iterators exist, `crbegin()` / `crend()`; |
| 8th December 2026   | Release of [**STLSoft** 1.11.10](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.10) | Windows MSVC **UNIXem** CI cell (`USE_UNIXEM` + **PThreads4W**); failed `unixstl::pipe` invalidates both handles before the exception policy; POSIX `environ` stays on native UNIX hosts; `pid_sequence` is skipped under `USE_UNIXEM`; UNIXSTL component tests tolerate **UNIXem** gaps (`PATH_MAX`, `S_ISDIR`, `MAP_SHARED`, `ssize_t`); canonicalisation of test-case function names; comment spelling **"file-system"** is now **"filesystem"**; input-parameter precondition checks documented as `\pre`, and unchecked `\pre` clauses enforced by debug-only asserts; stream-inserter fixes and unit coverage; `current_directory_scope::get_previous()` returns `auto_buffer::data()`; `LSA_UNICODE_STRING::Length` treated as a byte count; field and method properties deprecated |
| 14th November 2026  | Release of [**STLSoft** 1.11.9](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.9) | exception messages normalised (`"failed to …"` for runtime conditions, bare lowercase phrases for programmer errors); programmer-error exception types documented; **strategy/EXCEPTION_MESSAGES.md**; header-block and version-number indents canonicalised; SGF member groups (**strategy/DOXYGEN_GROUPS.md**, **.dev/bin/convert-doxy-groups.rb** as the **Doxyfile** `INPUT_FILTER`); 1.10 Doxygen catalogues restored under **doc/src/** |
| 10th November 2026  | Release of [STLSoft 1.11.8](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.8) | shared ASCII case-fold helpers; `STLSOFT_PPF_pragma_once_SUPPORT`; `vsnprintf` routed through **include/stlsoft/api/internal/stdio.h**; **woad** on **test.scratch.versions.format**; subproject headers require **STLSoft** 1.11.8 |
| 8th November 2026   | Release of [STLSoft 1.11.7](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.7) | substantial test-coverage expansion; path-classification fixes (UNC roots, long-path prefixes, ASCII drive letters) |
| 6th November 2026   | Release of [STLSoft 1.11.6](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.6) | CI installs **woad** before **xTests**; `// namespace` closer in **test/unit/stlsoft/string/special_string_instance/entry.cpp** |
| 2nd November 2026   | Release of [STLSoft 1.11.5](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.5) | `stlsoft_C_strdup()`, `stlsoft_C_strerror()`, `stlsoft_C_wcscpy()` / `stlsoft_C_wcsncpy()` hide the secure-CRT split (`error_desc`, `FILE_stream`, **comstl** call sites); `errno_exception(ENOMEM)` does not allocate; **comstl** / **inetstl** / **winstl** C functions renamed to `<subproject>_C_`, old names deprecated until 1.13; `STLSOFT_PPF_pragma_once_SUPPORT`; `format_hex_uint128()` / `format_hex_uint256()` byte order and `format_bytes()` NUL fixes; empty-range `pod_*`, `char_traits`, and `strnchr` calls skip the CRT; minimum **xTests** 0.28.2, **UNIXem** 1.14.2, **woad** 0.2.1, **shwild** 0.12.15, **cstring** 4.0.19; `time.h` Annex K gating and `EINVAL` on failure; `STLSOFT_API_EXTERNAL_memfns_memchr` / `wmemchr` / `wmemmove`; documented internal API adaptations; `string_concatenation_flags` enumerators arrayed to avoid a trailing comma; **.dev/bin/generate_cmakelists.rb** 0.2.0 names programs by the xTests `__FILE__` rule (`--mode modern`, `--dry-run`); new and extended unit tests |
| 29th October 2026   | Release of [STLSoft 1.11.4](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.4) | `stlsoft_C_mbstowcs()` / `stlsoft_C_wcstombs()` and the wide call sites; wide ACE `invoke_ACE_OS_snprintf()` writes at `s2`; **test.scratch.versions.stdio** **woad** colours; `string_concatenation_flags` `None`; `invalid_integral_range_policy` formats `std::out_of_range` with `stlsoft_C_snprintf()`; 64-bit formats come from `printf_traits<>::decimal_format_a()`; **test.unit.rangelib.invalid_integral_range_policy**; output-iterator `deref_proxy` copy constructors so C++11 and C++14 `-Wdeprecated-copy` is not an error; **.dev/bin/batch_compile_check** syntax-only sweep, separate `--c-language-version` / `--cxx-language-version`, `-j`, and a `FAIL:` list; **.dev/bin/check_unit_test_names.rb** checks project-relative `File:` labels and `XTESTS_START_RUNNER*` names (`--project-root`), and CI runs it once; helper scripts moved from **dev/bin** to **.dev/bin**; `stlsoft_C_count_functions_get_8bit_table()` and `unixstl_C_path_classify_alwaysInvalidChars_X_()` are prototyped `(void)` |
| 27th October 2026   | Release of [STLSoft 1.11.3](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.3) | `HAS_<Pkg>` / `HAS_<PKG>` for detected Synesis packages (no `STLSOFT_HAS_CSTRING` / `STLSOFT_HAS_UNIXEM`); opt-in **woad** colours **test.scratch.versions.iostreams**; ASCII case-fold and `memchr` / `memcmp` in the counted-string functions; **strategy/performance/C_STRING.md**; subproject headers require **STLSoft** 1.11.2 |
| 25th October 2026   | Release of [STLSoft 1.11.2](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.2) | `auto_buffer` GCC 12+ `-Wfree-nonheap-object` on the external-buffer `delete`; `strnistrn` first-character-only match fix; new **c_string** unit tests; xTests' null-ptr macros and **xTests** 0.28; alpha/beta/rc nomenclature; **ACE** / **ATL** / **MFC** cells build fully and run only their extra programs |
| 21st October 2026   | Release of [STLSoft 1.11.1](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.1) | **1.11.1-alpha1** through **1.11.1-rc10**: process and path APIs; Resizeable Buffer concept; `module` renamed `dl_module`; CI and docs |
| 20th October 2026   | Release of [STLSoft 1.11.1-rc10](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.1-rc10) | Resizeable Buffer concept & traits `rb` hardening; **CONCEPTS.md**; `get_module_directory(rb)`; `resizeable_buffer_resize` docs; example **by_concept/resizeable_buffer**; C1–C5 `rb` / `dir_end` fixes; unixstl strip-all `remove_dir_end`; `readdir_sequence` no-exception soft-fail; full-path OOB size fix; `resizeable_buffer_resize` default-arg `resize` (G5); scratch **test.scratch.versions.format** (`std::format`) |
| 18th October 2026   | Release of [STLSoft 1.11.1-rc9](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.1-rc9) | `get_current_process_path()` (+ resizeable-buffer overloads) on **unixstl** / **winstl** `system_traits` with component tests; zero-first optional buffers; **unixstl** `wchar_t` path classification and separators; `path_str_*`; wide `get_home_directory()` and `get_environment_variable()`; `\pre` normalised to bare exprs with `nullptr`; subproject version bumps |
| 10th October 2026   | Release of [STLSoft 1.11.1-rc8](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.1-rc8) | environment_variable_strtoll()`; `unixstl::filesystem_traits<>::rewind_dir()`; `class_type` and `getenv_s()` empty-variable fixes; component tests; `cmake --build` helper scripts; **run_all_component_tests.sh** / **run_all_automated_tests.sh**; **generate_doxygen.sh**; Linguist classification |
| 4th October 2026    | 1.11.2-alpha1                       | comprehensive unit/component test coverage across all sub-projects |
| 30th September 2026 | Release of [STLSoft 1.11.1-rc7](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.1-rc7) | counted NULs; `wchar_t` `string_begins_with`; bit intrinsics; `write_binary()`; `file_lines` mmap (~10–20× vs `fgetc`); compare and allocator units; MinGW static runtime; short test directories; nested **test/performance** |
| 21st September 2026 | Release of [STLSoft 1.11.1-rc6](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.1-rc6) | ACE/ATL/MFC CI; Clang/macOS `stricmp` aliases |
| 4th August 2026     | Release of [STLSoft 1.11.1-rc5](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.1-rc5) | `basic_simple_string<>#resize()`; **CHANGES.md**; docs |
| 29th July 2026      | Release of [STLSoft 1.11.1-rc4](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.1-rc4) | GitHub Actions CI; VC++ 18.x; MinGW |
| 23rd August 2025    | Release of [STLSoft 1.11.1-rc3](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.1-rc3) | `pid_sequence`; `codepage_sequence` |
| 31st May 2025       | Release of [STLSoft 1.11.1-rc2](https://github.com/synesissoftware/STLSoft/releases/tag/1.11.1-rc2) | `member_selector_view<>`; `auto_buffer<>#resize()` |
| 6th May 2025        | Release of STLSoft 1.11.1-rc1       | CMake; MinGW; **UNIXem** |
| 5th May 2025        | Release of STLSoft 1.11.1-beta9     | `basic_string_view` comparison |
| 3rd May 2025        | Release of STLSoft 1.11.1-beta8     | hidden-file skip in `glob_sequence` / `readdir_sequence` |
| 30th April 2025     | Release of STLSoft 1.11.1-beta7     | device search in `glob_sequence` / `readdir_sequence` |
| 28th April 2025     | Release of STLSoft 1.11.1-beta6     | home-directory; `CMAKE_NO_SHWILD` |
| 26th April 2025     | Release of STLSoft 1.11.1-beta5     | `platformstl::environment_variable_scope` |
| 22nd April 2025     | Release of STLSoft 1.11.1-beta4     | `glob_sequence` sockets; `cmdargs` member types |
| 16th April 2025     | Release of STLSoft 1.11.1-beta3     | `integral_traits<>` / `true_typedef<>`; `path_squeeze<>()` |
| 23rd February 2025  | Release of STLSoft 1.11.1-beta2     | `readdir_sequence` sockets; UDS helpers |
| 31st December 2024  | Release of STLSoft 1.11.1-beta1     | command-line handling; VC++ / MinGW |
| 28th December 2024  | Release of STLSoft 1.11.1-alpha28   | memory-function abstraction; `auto_buffer<>` |
| 19th December 2024  | Release of STLSoft 1.11.1-alpha27   | `doomgram`; stopwatch `#pause()` / `#unpause()` |
| 23rd November 2024  | Release of STLSoft 1.11.1-alpha26   | `integral_traits<>`; `unicode_point_map` |
| 18th November 2024  | Release of STLSoft 1.11.1-alpha25   | MSVC MT; `STLSOFT_IS_CONSTANT_EVALUATED()` |
| 4th November 2024   | Release of STLSoft 1.11.1-alpha24   | `frequency_map` unordered default (C++11+) |
| 28th October 2024   | Release of STLSoft 1.11.1-alpha23   | `basic_file_lines<>` move; `STLSOFT_MESSAGE_ASSERT()` |
| 28th October 2024   | Release of STLSoft 1.10.12          | project boilerplate (aligned with 1.11) |
| 26th October 2024   | Release of STLSoft 1.11.1-alpha22   | `STLSOFT_FALLTHROUGH()` default |
| 25th October 2024   | Release of STLSoft 1.11.1-alpha21   | `STLSOFT_FALLTHROUGH()`; allocator tests |
| 23rd October 2024   | Release of STLSoft 1.11.1-alpha20   | version change only |
| 23rd October 2024   | Release of STLSoft 1.11.1-alpha19   | `auto_buffer<>`; `basic_path<>`; `basic_reg_key<>` |
| 15th October 2024   | Release of STLSoft 1.11.1-alpha18   | legacy Visual C++; Win32 |
| 13th October 2024   | Release of STLSoft 1.11.1-alpha17   | `module` renamed `dl_module`; GCC 11/14 |
| 1st October 2024    | Release of STLSoft 1.11.1-alpha16   | `auto_buffer`; `constexpr`; CMake |
| 2nd September 2024  | Release of STLSoft 1.11.1-alpha15   | Windows ARM64; Windows 10/11 detection |
| 21st August 2024    | Release of STLSoft 1.11.1-alpha14   | VC++ 17 (`_MSC_VER` 1941) |
| 4th August 2024     | Release of STLSoft 1.11.1-alpha13   | `platformstl::isatty()` / UNIXSTL / WinSTL |
| 3rd August 2024     | Release of STLSoft 1.11.1-alpha12   | `readdir_sequence`; **xTests** 0.24+ |
| 16th July 2024      | Release of STLSoft 1.11.1-alpha11   | CMake compatibility |
| 14th July 2024      | Release of STLSoft 1.11.1-alpha10   | **xTests** <0.23; VC++ 17 |
| 9th July 2024       | Release of STLSoft 1.11.1-alpha9    | `basic_simple_string` `#assign()` |
| 9th July 2024       | Release of STLSoft 1.11.1-alpha8    | `platformstl::get_home_directory()` |
| 5th May 2024        | Release of STLSoft 1.11.1-alpha7    | VC++ 17; CMake Windows |
| 29th March 2024     | Release of STLSoft 1.11.1-alpha6    | grouping tests; `simple_string` null-object |
| 29th March 2024     | Release of STLSoft 1.11.1-alpha5    | GCC 11 compatibility |
| 18th March 2024     | Release of STLSoft 1.11.1-alpha4    | `#equal()`; `std_chrono_hrc_stopwatch` |
| 16th March 2024     | Release of STLSoft 1.11.1-alpha3    | `#contains()`; layout canonicalisation |
| 1st March 2024      | Release of STLSoft 1.11.1-alpha2    | True-Typedef `operator <<()`; `write_string<>()` |
| 20th February 2024  | Release of STLSoft 1.11.1-alpha1    | Base-32/36 conversion; `#starts_with()` / `#ends_with()` |
| 16th February 2024  | Release of STLSoft 1.10.11          | boilerplate; `ss_typename_param_k` |
| 16th February 2024  | Release of STLSoft 1.10.10          | stream insertion; `hash_sentry` |
| 12th February 2024  | Release of STLSoft 1.10.9           | `frequency_map` ordered/unordered traits |
| 6th February 2024   | Release of STLSoft 1.10.8           | `batch_compile_check`; C++17 iterators |
| 30th January 2024   | Release of STLSoft 1.10.7           | stream insertion width; `printf()` abstractions |
| 28th January 2024   | Release of STLSoft 1.10.6           | CMake; optional **xTests**; `pod_vector` |
| 18th January 2024   | Release of STLSoft 1.10.5           | C++20/C17; `pod_vector` default-init |
| 16th January 2024   | Release of STLSoft 1.10.4           | C++17; `unixstl::semaphore` on OS X |
| 12th January 2024   | Release of STLSoft 1.10.3           | warnings (Issue 14); sub-project versions |
| 3rd January 2024    | Release of STLSoft 1.10.2           | `safearray_sequence.empty()`; `readdir_sequence` path |
| 16th December 2023  | Release of [STLSoft 1.9.136](https://github.com/synesissoftware/STLSoft-1.9) | boilerplate; 1.10 backports |
| 13th December 2023  | Release of [STLSoft 1.10.1](https://github.com/synesissoftware/STLSoft-1.10) | CMake support |
| 26th April 2021     | Release of STLSoft 1.10.1-beta33    | Clang compatibility |
| 26th April 2021     | Release of STLSoft 1.10.1-beta32    | GCC/Clang compatibility |
| 2nd April 2021      | Release of STLSoft 1.10.1-beta31    | Clang; C inline customisation |
| 29th March 2021     | Release of STLSoft 1.10.1-beta30    | Clang compatibility; warnings |
| 16th February 2021  | Release of STLSoft 1.10.1-beta29    | Clang and GCC compatibility |
| 18th January 2021   | Release of STLSoft 1.10.1-beta28    | `fast_strftime()`; directory hard links |
| 10th January 2021   | Release of STLSoft 1.10.1-beta27    | `std::chrono` string-access shims |
| 4th January 2021    | Release of STLSoft 1.10.1-beta26    | Path Classification API; `get_file()` / `get_ext()` slices |
| 14th December 2020  | Release of STLSoft 1.10.1-beta25    | missing files from beta 23 |
| 13th December 2020  | Release of STLSoft 1.10.1-beta24    | **path_buffer.hpp** missing from beta 23 |
| 13th December 2020  | Release of STLSoft 1.10.1-beta23    | `basic_path_buffer<>`; `environment_variable<>` |
| 29th November 2020  | Release of STLSoft 1.10.1-beta22    | `string_to_integer_range()`; move constructors |
| 27th July 2020      | Release of STLSoft 1.10.1-beta21    | VC++ 15/16; `readdir_sequence::empty()` |
| 27th July 2020      | Release of STLSoft 1.9.135          | VC++ 15/16; `readdir_sequence::empty()` |
| 4th July 2020       | Release of STLSoft 1.10.1-beta20    | `shared_ptr` / `unique_ptr` detection |
| 4th July 2020       | Release of STLSoft 1.10.1-beta19    | `t2w` / `w2t` / `t2a` / `a2t`; ARM |
| 4th July 2020       | Release of STLSoft 1.9.134          | VC++ 15/16; `t2w` / `w2t` / `t2a` / `a2t` |
| 13th June 2020      | Release of STLSoft 1.9.133          | ARM Android NDK GCC |
| 31st October 2019   | Release of STLSoft 1.10.1-beta18    | `environment_variable_exists()` shims |
| 24th October 2019   | Release of STLSoft 1.10.1-beta17    | GCC 8/9; `SECURITY_DESCRIPTOR` helpers |
| 13th October 2019   | Release of STLSoft 1.10.1-beta16    | `environment_variable_exists()`; WinSTL security |
| 11th October 2019   | Release of STLSoft 1.9.132          | GCC 4.8/4.9; macOS as UNIX |
| 13th September 2019 | Release of STLSoft 1.10.1-beta15    | `fast_strftime()`; `get_ptr()` for smart pointers |
| 4th August 2019     | Release of STLSoft 1.10.1-beta14    | `SECURITY_DESCRIPTOR` helpers; `w2m` / `m2w` |
| 16th April 2019     | Release of STLSoft 1.10.1-beta13    | `STLSOFT_ALWAYS_FALSE()` / `TRUE()`; `FILE_stream` |
| 26th December 2018  | Release of STLSoft 1.10.1-beta12    | `sas_to_string()`; `errno_exception`; `locale_scope` |
| 22nd December 2018  | Release of STLSoft 1.10.1-beta11    | `ref_ptr` `borrow()` / `own()`; `environment_variable` |
| 20th December 2018  | Release of STLSoft 1.10.1-beta10    | `process_mutex()` abandoned EVENT; `try_parse_to_bool()` |
| 12th June 2018      | Release of STLSoft 1.10.1-beta9     | Borland compatibility |
| 11th June 2018      | Release of STLSoft 1.10.1-beta8     | UNIX compatibility (beta 6/7 regression) |
| 9th June 2018       | Release of STLSoft 1.10.1-beta7     | `auto_buffer<>` pointer arithmetic; VC++ 14.1x |
| 9th June 2018       | Release of STLSoft 1.10.1-beta6     | external API refactor; 1.12 prep |
| 15th May 2017       | Release of STLSoft 1.10.1-beta5     | `STLSOFT_SUPPRESS_UNUSED()` rvalues |
| 19th February 2017  | Release of STLSoft 1.10.1-beta3     | `get_FILE_ptr()`; `token_information` |
| 28th January 2017   | Release of STLSoft 1.10.1-beta2     | `integer_to_string`; UNIX/Clang/GCC/MinGW |
| 14th January 2017   | Release of STLSoft 1.10.1-beta1     | exceptions hierarchy; special-string-instance types |
| 2nd November 2016   | Release of STLSoft 1.9.131          | `ss_typename_void_k` |
| 1st October 2016    | Release of STLSoft 1.9.130          | minor tidyings |
| 17th July 2016      | Release of STLSoft 1.9.129          | `STLSOFT_CF_FUNC_SYMBOL_SUPPORT`; `file_path_buffer` `capacity()` |
| 13th July 2016      | Release of STLSoft 1.9.128          | `string_tokeniser`; `file_path_buffer` |
| 6th May 2016        | Release of STLSoft 1.9.127          | Clang compatibility |
| 4th May 2016        | Release of STLSoft 1.9.126          | Windows Registry library |
| 14th February 2016  | Release of STLSoft 1.9.125          | warnings; compiler compatibility |
| 15th November 2015  | Release of STLSoft 1.9.124          | MSVC++ does not support `__func__` |
| 15th November 2015  | Release of STLSoft 1.9.123          | `STLSOFT_NOEXCEPT`; keyword-support macros |
| 1st November 2015   | Release of STLSoft 1.9.122          | `STLSOFT_PRETTY_FUNCTION_SYMBOL`; `nullptr`; `static_assert` |
| 25th September 2015 | Release of STLSoft 1.9.121          | Clang compatibility |
| 9th September 2015  | Release of STLSoft 1.9.120          | `auto_buffer` `swap()`; `get_console_width()` |
| 26th August 2015    | Release of STLSoft 1.9.119          | VC++ 14; GCC LLVM; C-compatible `.h` |
| 31st May 2014       | Release of STLSoft 1.9.118          | VC++ 12; synchronisation exceptions |
| 16th February 2013  | Release of STLSoft 1.9.117          | VC++ 11 compatibility |
| 19th August 2012    | Release of STLSoft 1.9.116          | `winstl::pipe::close_write()` |
| 31st July 2012      | Release of STLSoft 1.9.115          | `integer_to_string()` pointer overloads; Windows 7 |
| 4th June 2012       | Release of STLSoft 1.9.114          | `is_socket()` / `is_link()`; `get_full_path_name()` |
| 4th June 2012       | Release of STLSoft 1.9.113          | Intel C/C++ 12; `filesystem_traits` fixes |
| 7th February 2012   | Release of STLSoft 1.9.112          | `winstl_C_format_message_strerror_a()` |
| 30th November 2011  | Release of STLSoft 1.9.111          | GCC 4.5+ `create_directory()` |
| 25th November 2011  | Release of STLSoft 1.9.110          | `result_code_type`; `PLATFORMSTL_NO_PLATFORM_NAMESPACE` |
| 13th August 2011    | Release of STLSoft 1.9.109          | `frequency_map` `rbegin()` / `push_n()`; `STLSOFT_THROW_X()` |
| 31st January 2011   | Release of STLSoft 1.9.108          | `invalid_file_handle_value()`; `frequency_map` predicate |
| 30th January 2011   | Release of STLSoft 1.9.107          | `data()` on conversions; `memory_mapped_file` equality |
| 28th December 2010  | Release of STLSoft 1.9.106          | Intel compile error workaround |
| 27th December 2010  | Release of STLSoft 1.9.105          | `frequency_map` facilities; Win64 `_WIN64` |
| 22nd November 2010  | Release of STLSoft 1.9.104          | exception string-access shims; VC++ deprecated functions |
| 21st November 2010  | Release of STLSoft 1.9.103          | Dinkumware discriminator; `path_a` / `path_w` |
| 8th November 2010   | Release of STLSoft 1.9.102          | `std::exception` wide shims; infinite-recursion |
| 30th September 2010 | Release of STLSoft 1.9.101          | `transform_iterator`; `basic_file_lines` |
| 12th August 2010    | Release of STLSoft 1.9.100          | `string_concatenator_iterator` flags; `minimum()` / `maximum()` |
| 21st June 2010      | Release of STLSoft 1.9.99           | `str_fs_compare()`; `associative_select_iterator` |
| 7th June 2010       | Release of STLSoft 1.9.98           | `read_line()` range; `nullptr` for VC++ 10 |
| 4th April 2010      | Release of STLSoft 1.9.97           | `copy_preinc()` / `copy_postinc()`; `str_set()` |
| 10th March 2010     | Release of STLSoft 1.9.96           | Visual C++ 10 compatibility |
| 7th March 2010      | Release of STLSoft 1.9.95           | `com_exception` `get_hr()` |
| 5th March 2010      | Release of STLSoft 1.9.94           | `swap` `inline` for `memory_mapped_file` |
| 15th February 2010  | Release of STLSoft 1.9.93           | `STLSOFT_CF_NAMESPACE_SUPPORT` C++-only; `WINSTL_CONST_MAX_PATH` |
| 11th February 2010  | Release of STLSoft 1.9.92           | `is_path_name_separator()` (InetSTL) |
| 2nd February 2010   | Release of STLSoft 1.9.91           | `remove_directory_recurse()`; unsafe-string removal |
| 21st January 2010   | Release of STLSoft 1.9.90           | `get_full_path_name(".")`; GCC 3.4 COM headers |
| 19th January 2010   | Release of STLSoft 1.9.89           | `error_desc` stream inserter; UNIXSTL filesystem |
| 12th January 2010   | Release of STLSoft 1.9.88           | `truncation_test` function template; reverse iterators |
| 11th August 2009    | Release of STLSoft 1.9.87           | trivial formatting |
| 24th July 2009      | Release of STLSoft 1.9.86           | sub-project header updates |
| 16th June 2009      | Release of STLSoft 1.9.85           | `frequency_map` `merge()` / `swap()` |
| 23rd May 2009       | Release of STLSoft 1.9.84           | `set_value()` `REG_MULTI_SZ`; `basic_error_desc` widestring |
| 19th May 2009       | Release of STLSoft 1.9.83           | `basic_reg_value` `value_sz()` / `value_multi_sz()` |
| 15th May 2009       | Release of STLSoft 1.9.82           | `reg_delete_tree()`; `findfile_sequence` IOStreams |
| 7th May 2009        | Release of STLSoft 1.9.81           | `__func__`; `STLSOFT_FUNCTION_SYMBOL` |
| 6th May 2009        | Release of STLSoft 1.9.80           | Borland variadic macros; `at()` / `compare()` |
| 2nd May 2009        | Release of STLSoft 1.9.79           | InetSTL UNIX / Safe String |
| 27th Apr 2009       | Release of STLSoft 1.9.78           | `copy_enumerator_impl::Reset()`; `shared_ptr` without EH |
| 9th Mar 2009        | Release of STLSoft 1.10.1-alpha10   | no surviving **CHANGES.md** entry |
| 9th Mar 2009        | Release of STLSoft 1.9.77           | `memory_mapped_file` invariants |
| 6th Mar 2009        | Release of STLSoft 1.10.1-alpha9    | no surviving **CHANGES.md** entry |
| 6th Mar 2009        | Release of STLSoft 1.9.76           | `memory_mapped_file` `swap()`; VC++ `bad_alloc` |
| 26th Feb 2009       | Release of STLSoft 1.10.1-alpha8    | no surviving **CHANGES.md** entry |
| 26th Feb 2009       | Release of STLSoft 1.9.75           | `value_sz()` nul-terminator; `basic_path` `max_size()` |
| 13th Feb 2009       | Release of STLSoft 1.9.74           | Borland `scoped_handle`; `basic_simple_string` |
| 3rd Feb 2009        | Release of STLSoft 1.9.73           | Borland 5.9.x/6.1.x; VC++ 7.1 workaround |
| 1st Feb 2009        | Release of STLSoft 1.9.72           | `char_copy()`; `squeeze_path()` |
| 28th Jan 2009       | Release of STLSoft 1.9.71           | DMC++ `CO_E_PATHTOOLONG` |
| 25th Jan 2009       | Release of STLSoft 1.9.70           | `find_next_token()`; unsafe-string removal |
| 23rd Jan 2009       | Release of STLSoft 1.9.69           | `path_squeeze`; Safe String |
| 19th Jan 2009       | Release of STLSoft 1.9.68           | `must_init` `operator +()` |
| 17th Jan 2009       | Release of STLSoft 1.9.67           | GCC Fedora PPC; `null_allocator` |
| 4th Jan 2009        | Release of STLSoft 1.9.66           | GCC 4.3; SunPro `limit_traits` |
| 1st Jan 2009        | Release of STLSoft 1.10.1-alpha7    | no surviving **CHANGES.md** entry |
| 1st Jan 2009        | Release of STLSoft 1.9.65           | Safe String; `filesystem_traits` |
| 28th Dec 2008       | Release of STLSoft 1.9.64           | VARIANT string-access shims |
| 19th Dec 2008       | Release of STLSoft 1.10.1-alpha6    | no surviving **CHANGES.md** entry |
| 9th Dec 2008        | Release of STLSoft 1.10.1-alpha5    | no surviving **CHANGES.md** entry |
| 9th Dec 2008        | Release of STLSoft 1.9.63           | `basic_string_view::reserve()`; `fixed_array` `/Za` |
| 1st Dec 2008        | Release of STLSoft 1.9.62           | `interface_cast<>`; VC++ 9; Intel 11.0 |
| 19th Nov 2008       | Release of STLSoft 1.10.1-alpha4    | no surviving **CHANGES.md** entry |
| 19th Nov 2008       | Release of STLSoft 1.9.61           | SAPI.h; documentation markup |
| 29th Oct 2008       | Release of STLSoft 1.10.1-alpha3    | no surviving **CHANGES.md** entry |
| 27th Oct 2008       | Release of STLSoft 1.10.1-alpha2    | no surviving **CHANGES.md** entry |
| 27th Oct 2008       | Release of STLSoft 1.9.60           | `apply_const()`; **m2w.hpp** |
| 26th Oct 2008       | Release of STLSoft 1.10.1-alpha1    | no surviving **CHANGES.md** entry |
| 25th Oct 2008       | Release of STLSoft 1.9.59           | ATLSTL property puts; VARIANT in C |
| 16th Oct 2008       | Release of STLSoft 1.9.58           | WinSTL time string-access shims (1.9.52 regression) |
| 10th Oct 2008       | Release of STLSoft 1.9.57           | `const_reference` on Windows controls; COMSTL C/C++ |
| 1st Oct 2008        | Release of STLSoft 1.9.56           | documentation markup; UNIXSTL include guards |
| 29th Sep 2008       | STLSoft website moves over to SourceForge | - |
| 27th Sep 2008       | Release of STLSoft 1.9.55           | `wide2multibyte` / `multibyte2wide`; x64 `dl_call` |
| 15th Sep 2008       | Release of STLSoft 1.9.54           | `exception_string::truncate()`; DATE shims without UDATE |
| 14th Sep 2008       | Release of STLSoft 1.9.53           | `STLSOFT_STATIC_ASSERT()` GCC; `expand_environment_strings()` |
| 11th Sep 2008       | Release of STLSoft 1.9.52           | SYSTEMTIME string-access shims; 64-bit |
| 7th Sep 2008        | Release of STLSoft 1.9.51           | `conversion_error` VC6; SYSTEMTIME invalid time |
| 3rd Sep 2008        | Release of STLSoft 1.9.50           | `m2w` / `w2m` / `t2m` / `m2t` |
| 2nd Sep 2008        | Release of STLSoft 1.9.49           | DMC++ `reg_value`; WinSTL `m2w` / `w2m` |
| 23rd Aug 2008       | Release of STLSoft 1.9.48           | `CY` / `DECIMAL` / `VARIANT` functions; `trim_all()` |
| 12th Aug 2008       | Release of STLSoft 1.9.47           | `read_line()` line-termination; GCC 4.3 pedantic |
| 11th Aug 2008       | Release of STLSoft 1.9.46           | `pod_vector`; `format_bytes()` |
| 8th June 2008       | Release of STLSoft 1.9.45           | `to_uint64` `ULARGE_INTEGER`; Win-64; `basic_path` |
| 1st June 2008       | Release of STLSoft 1.9.44           | `LSA_UNICODE_STRING` shims |
| 31st May 2008       | Release of STLSoft 1.9.43           | Win64; Safe String; `get_FILE_ptr` for `CStdioFile` |
| 17th May 2008       | Release of STLSoft 1.9.42           | Win64; Safe String; `GetWindowLong()` |
| 13th May 2008       | Release of STLSoft 1.9.41           | GCC PowerPC (1.9.40 regression) |
| 13th May 2008       | Release of STLSoft 1.9.40           | GCC/VC++ cccap; SunPro; `integral_printf_traits` |
| 11th May 2008       | Release of STLSoft 1.9.39           | Win64; `STLSOFT_WARN_64` |
| 4th May 2008        | Release of STLSoft 1.9.38           | Win64; `PLATFORMSTL_ARCH_IS_*` |
| 3rd May 2008        | Release of STLSoft 1.9.37           | Win64; `cs_sptrint_t` / `cs_uptrint_t` |
| 30th April 2008     | Release of STLSoft 1.9.36           | FreeBSD |
| 29th April 2008     | Release of STLSoft 1.9.35           | `value_multi_sz()`; `reg_class()` exceptions |
| 25th April 2008     | Release of STLSoft 1.9.34           | `get_HWND`; Registry error handling |
| 25th April 2008     | Release of STLSoft 1.9.33           | SunPro C/C++; lean-and-mean headers |
| 22nd April 2008     | Release of STLSoft 1.9.32           | `allocator_selector` VC++ 8/9; string-access shims |
| 13th April 2008     | Release of STLSoft 1.9.31           | `project_exception`; `must_init` |
| 3rd April 2008      | Release of STLSoft 1.9.30           | distribution tidy |
| 3rd April 2008      | Release of STLSoft 1.9.29           | Safe String preparation |
| 24th March 2008     | Release of STLSoft 1.9.28           | `reg_key` `has_sub_key()` / `has_value()`; Safe String |
| 17th March 2008     | Release of STLSoft 1.9.27           | VC++ 9; list-/combo-box item-data |
| 15th March 2008     | Release of STLSoft 1.9.26           | `STLSOFT_CF_FUNCTION_SYMBOL_SUPPORT` |
| 9th March 2008      | Release of STLSoft 1.9.25           | forward include guards |
| 8th March 2008      | Release of STLSoft 1.9.24           | `std_swap` refactoring |
| 20th February 2008  | Release of STLSoft 1.9.23           | Metrowerks C `STLSOFT_CF_EXCEPTION_SUPPORT` |
| 8th February 2008   | Release of STLSoft 1.9.22           | UNIXSTL PThreads discrimination |
| 5th February 2008   | Release of STLSoft 1.9.21           | `features.h` include path |
| 3rd February 2008   | Release of STLSoft 1.9.20           | `singlethreaded_tss_index` |
| 2nd February 2008   | Release of STLSoft 1.9.19           | SAPI `SPEAKFLAGS` |
| 27th January 2008   | Release of STLSoft 1.9.18           | `integral_printf_traits` `hex_format_*()`; SAPI |
| 5th January 2008    | Release of STLSoft 1.9.17           | UNIXSTL Leopard/GCC 4.0.1 |
| 29th December 2007  | Release of STLSoft 1.9.16           | `integral_printf_traits`; `GetTimeFormat_msA/W` |
| 24th December 2007  | Release of STLSoft 1.9.15           | C compilation `EXCEPTION` / `RTTI` macros |
| 23rd December 2007  | Release of STLSoft 1.9.14           | `_STLSOFT_VER` (missing in 1.9.13) |
| 20th December 2007  | Release of STLSoft 1.9.13           | `fixed_array` allocator overloads |
| 19th December 2007  | Release of STLSoft 1.9.12           | `fixed_array` `data()` / `swap()` |
| 17th December 2007  | Release of STLSoft 1.9.11           | `STLSOFT_CF_RTTI_SUPPORT`; `cmdargs` breaking changes |
| 10th December 2007  | Release of STLSoft 1.9.10           | **recls**; `basic_static_string::pop_back()` |
| 19th November 2007  | Release of STLSoft 1.9.9            | UNIXSTL string-access shims |
| 18th November 2007  | Release of STLSoft 1.9.8            | Borland 5.82; VOLE |
| 16th November 2007  | Release of STLSoft 1.9.7            | x64 Windows; `file_lines`; `to_DATE` |
| 25th September 2007 | Release of STLSoft 1.9.6            | `ccombstr_veneer` reverse iterators; `frequency_map` `find()` / `count()` |
| 4th August 2007     | Release of STLSoft 1.9.5            | `STLSOFT_CF_CDECL_SUPPORTED`; `comstl::bstr::attach()` |
| 2nd August 2007     | Release of STLSoft 1.9.4            | `STLSOFT_CF_SUPPORTS_VARIADIC_MACROS` |
| 29th July 2007      | Release of STLSoft 1.9.3            | `all_of` / `any_of`; `to_uint64` |
| 2nd June 2007       | Release of STLSoft 1.9.2            | `HICON2LRESULT`; `create_key()`; `get_HKEY` |
| 30th April 2007     | Release of STLSoft 1.9.1 (for Extended STL; vol 1: CD) | `fixed_array` `operator()`; `comstl::bstr` range ctor; rangelib |
| 29th March 2002     | STLSoft project created             | - |

<!-- ########################### end of file ########################### -->
