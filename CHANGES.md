# STLSoft - CHANGES <!-- omit in toc -->


## 1.12.0-alpha7 - 7th January 2027

* additions:
  * **include/stlsoft/inserters/ljust.hpp**, **include/stlsoft/inserters/mjust.hpp**, and **include/stlsoft/inserters/rjust.hpp** — `stlsoft::ljust()`, `stlsoft::mjust()`, and `stlsoft::rjust()` stream inserters that pad a value to a requested width; **include/stlsoft/inserters.hpp** includes the three headers;
* testing:
  * **test.unit.stlsoft.inserters.ljust**, **test.unit.stlsoft.inserters.mjust**, and **test.unit.stlsoft.inserters.rjust** — unit suites for padding, exact width, overlong values, empty values, fill character, and wide strings;
* documentation:
  * **README.md** lists **ljust**, **mjust**, and **rjust** under **New in 1.12**;
  * Current-release stamps moved to **1.12.0-alpha7** (7th January 2027): **INSTALL.md** archive and install paths, **README.md** “current release”, **Doxyfile** `PROJECT_NUMBER`, **strategy/COMPONENTS-INVENTORY.md** **Version** cell;
* version:
  * **_STLSOFT_VER** is **1.12.0-alpha7** (**_STLSOFT_VER_1_12_0_A07** = `0x010C0047`); **test.unit.versions** asserts it. No subproject composite version changed;


## 1.12.0-alpha6 - 6th January 2027

* additions:
  * **platformstl** — `platformstl/filesystem/path_classify_functions.h`: intersecting path-classify façade (portable kinds / flags / predicates; host-only inputs → `platformstl_C_PathType_Invalid`);
  * **unixstl** — `path_classify_root` and `path_is_absolute` / related helpers aligned with complete classification semantics; UNIXem `\` as slash-rooted where applicable;
  * **unixstl** / **winstl** `filesystem_traits` — dual predicates: deprecated coarse `is_path_*` (historical orthography) and complete-classification `path_is_*`;
* fixes:
  * **unixstl** — removed defective `filesystem_traits::get_root_len_` (and its `#error` tripwire); under `_WIN32`/UNIXem, `basic_path::pop` mirrors WinSTL via `path_classify` and `get_full_path_name` `..` uses `path_classify_root` → `root.len`; on native Unix both keep the cheap slash-root (0/1) path (R24);
  * **unixstl** — `glob_sequence` `absolutePath` treats Win-hosted drive-rooted directories as already full; previously complete `path_is_rooted` rejected **UNIXem** `get_full_path_name` results and re-entered conversion;
* docs:
  * **CONCEPTS.md** — Path classification (dual model; PlatformSTL intersecting rules; root length via classify, not a private helper);
  * Doxygen `\file` briefs on **platformstl** / **unixstl** / **winstl** `path_classify_functions.h` point at that CONCEPTS section;
* testing:
  * Unit suites `test.unit.unixstl.filesystem.path_classify`, `test.unit.winstl.filesystem.path_classify`, `test.unit.platformstl.filesystem.path_classify`;
  * **test.unit.unixstl.filesystem.filesystem_traits** — complete `path_is_absolute` / `path_is_UNC` expects on Win-hosted builds; **test.component.winstl.filesystem.findfile_sequence** uses `path_is_absolute`; **test.component.unixstl.filesystem.glob_sequence** accepts drive-rooted `absolutePath` results under **UNIXem**;
  * **test.unit.winstl.filesystem.filesystem_traits** — `TEST_path_is_string_vs_pc` expects complete string `path_is_absolute` / `path_is_rooted` to agree with `path_is_*(pc)` on incomplete / Invalid `\\`-prefixed forms; coarse `is_path_UNC` still over-accepts those prefixes;
* compatibility:
  * **PlatformSTL**, **UNIXSTL**, and **WinSTL** root headers require **STLSoft** **1.12.0-alpha6**; unchanged subproject root headers keep their previous **STLSoft** floor;
* documentation:
  * Current-release stamps moved to **1.12.0-alpha6** (6th January 2027): **INSTALL.md** archive and install paths, **README.md** “current release”, **Doxyfile** `PROJECT_NUMBER`, **strategy/COMPONENTS-INVENTORY.md** **Version** cell;
* version:
  * **_STLSOFT_VER** is **1.12.0-alpha6** (**_STLSOFT_VER_1_12_0_A06** = `0x010C0046`); **test.unit.versions** asserts it. No subproject composite version changed;


## 1.12.0-alpha5 - 5th January 2027

* documentation:
  * Current-release stamps moved to **1.12.0-alpha5** (5th January 2027): **INSTALL.md** archive and install paths, **README.md** “current release”, **Doxyfile** `PROJECT_NUMBER`, **strategy/COMPONENTS-INVENTORY.md** **Version** cell;
* version:
  * **_STLSOFT_VER** is **1.12.0-alpha5** (**_STLSOFT_VER_1_12_0_A05** = `0x010C0045`); **test.unit.versions** asserts it. No subproject composite version changed;


## 1.12.0-alpha4 - 4th January 2027

* additions:
  * **include/stlsoft/string/trim_functions.h** — C slice-trimming API: `stlsoft_C_string_trim_left_m()`, `stlsoft_C_string_trim_right_m()`, `stlsoft_C_string_trim_all_m()`, the `_chars_` forms, and wide counterparts (`_w`). Each returns a non-owning `stlsoft_C_string_slice_m_t` / `stlsoft_C_string_slice_w_t`. An empty result has `ptr` of `""` / `L""`, never `NULL`. Default whitespace is space, newline, carriage return, tab, and vertical tab;
* testing:
  * **test.unit.stlsoft.string.trim_functions.C** — new C suite for the multibyte and wide trim functions, including empty slices, each default whitespace character, custom character sets, bounded slices, and the empty-result C-string contract;
  * **test.unit.stlsoft.string.trim_functions** — C++ suite for `stlsoft::trim_left()`, `trim_right()`, `trim_all()`, and `remove_all()` retained;
* build:
  * **.github/workflows/ci-cell.yml** installs **woad** before **xTests** (xTests 0.29 requires **woad** 0.2);
* documentation and boilerplate:
  * **INSTALL.md** archive examples name **STLSoft-1.12.0-alpha1**;
  * **Doxyfile** `PROJECT_NUMBER` is **1.12.0-alpha1**;
  * **README.md** records the **1.12** line and lists **trim_functions.h** under **New in 1.12**;
* version:
  * **_STLSOFT_VER** is **1.12.0-alpha1** (**_STLSOFT_VER_1_12_0_A1** = `0x010C0041`); **test.unit.versions** asserts it. No subproject composite version changed;


## 1.12.0-alpha3 - 3rd January 2027

* enhancements:
  * **include/winstl/registry/reg_key.hpp** — added a free `winstl::swap()` for `basic_reg_key` that forwards to the member `swap()`, so the gold call form works after the `std::swap` specialisation is gated;
* fixes:
  * the remaining `std::swap` specialisations in **include/comstl/smartptr/interface_ptr.hpp**, **include/stlsoft/memory/auto_buffer.hpp**, **include/stlsoft/util/exception_string.hpp**, **include/stlsoft/containers/pod_vector.hpp**, **include/stlsoft/smartptr/ref_ptr.hpp**, **include/stlsoft/smartptr/scoped_handle/scoped_handle_cc.hpp**, **include/unixstl/filesystem/path.hpp**, **include/winstl/filesystem/path.hpp**, **include/unixstl/filesystem/file_path_buffer.hpp**, **include/winstl/filesystem/file_path_buffer.hpp**, **include/unixstl/filesystem/memory_mapped_file.hpp**, **include/winstl/filesystem/memory_mapped_file.hpp**, and **include/winstl/registry/reg_key.hpp** are now gated behind `STLSOFT_ALLOW_std_swap_SPECIALISATIONS`; existing Intel / VC++ 7.0 guards, and the Borland omission on `reg_key`, are retained;
* testing:
  * **test.component.unixstl.filesystem.memory_mapped_file**, **test.component.winstl.filesystem.memory_mapped_file**, and **test.component.platformstl.filesystem.memory_mapped_file** — replaced qualified `std::swap()` with the `using std::swap; swap(x, y);` idiom;
* compatibility:
  * **COMSTL**, **UNIXSTL**, and **WinSTL** root headers require **STLSoft** **1.12.0-alpha3**; unchanged subproject root headers keep their previous **STLSoft** floor;
* documentation:
  * **TODO.md** — remaining `std::swap` gating item marked done;
  * **strategy/concepts/swap.md**, **CONCEPTS.md**, and **FAQ.md** Q7 record the **1.12.0-alpha3** gating, the `reg_key` free `swap()`, and the **memory_mapped_file** tests using the gold idiom;
  * Current-release stamps moved to **1.12.0-alpha3** (3rd January 2027): **INSTALL.md** archive and install paths, **README.md** “current release”, **Doxyfile** `PROJECT_NUMBER`, **strategy/COMPONENTS-INVENTORY.md** **Version** cell;
* version:
  * **_STLSOFT_VER** is **1.12.0-alpha3** (**_STLSOFT_VER_1_12_0_A03** = `0x010C0043`); **test.unit.versions** asserts it. No subproject composite version changed;


## 1.12.0-alpha2 - 2nd January 2027

* enhancements:
  * **include/stlsoft/util/exception_string.hpp** — added a `noexcept` `exception_string::swap()` member and a free `stlsoft::swap()` overload, so unqualified (ADL) `swap()` works even though copy assignment is proscribed; a legacy `std::swap` forwarder is kept for Intel behaving as VC++ 7.0 or earlier;
* fixes:
  * `swap()` usage standardised to the pattern `{ using std::swap; swap(x, y); }`, so Argument-Dependent Lookup finds a type's free `swap()`; qualified `std::swap()` does not use ADL;
  * the `std::swap` specialisations in **include/stlsoft/containers/frequency_map.hpp**, **include/stlsoft/containers/unicode_point_map.hpp**, **include/stlsoft/smartptr/shared_ptr.hpp**, **include/stlsoft/string/simple_string.hpp**, **include/stlsoft/string/static_string.hpp**, and **include/stlsoft/string/string_view.hpp** are now gated behind `STLSOFT_ALLOW_std_swap_SPECIALISATIONS`, replacing the legacy compiler-specific checks;
* testing:
  * **test.unit.stlsoft.containers.frequency_map**, **test.unit.stlsoft.containers.unicode_point_map**, **test.unit.stlsoft.smartptr.shared_ptr**, **test.unit.stlsoft.string.simple_string**, **test.unit.stlsoft.string.static_string**, and **test.unit.stlsoft.string.string_view** — added ADL `swap()` (`TEST_SWAP_BY_ADL`) and `stlsoft::swap()` (`TEST_SWAP_stlsoft_swap`) cases, and replaced qualified `std::swap()` calls with the `using std::swap; swap(x, y);` idiom (`TEST_SWAP_USING_std_swap`);
  * **test.unit.stlsoft.string.exception_string** — enabled the previously 1.13-gated swap cases and `TEST_CTOR_CHAR_THEN_APPEND_DISABLED`, and moved the former `std::swap()` case to the `using std::swap; swap(x, y);` idiom;
* compatibility:
  * subproject root headers require **STLSoft** **1.12.0-alpha2** (**ACESTL**, **ATLSTL**, **COMSTL**, **InetSTL**, **MFCSTL**, **PlatformSTL**, **RangeLib**, **UNIXSTL**, **WinSTL**, **WTLSTL**);
* documentation:
  * **TODO.md** — **1.12** `1_12.std-swap` item marked done, with a follow-up for the remaining ungated `std::swap` specialisations;
  * **swap** gold note added as **strategy/concepts/swap.md**; **CONCEPTS.md** keeps a short summary; **FAQ.md** Q7 and **README.md** point at that note;
  * Current-release stamps moved to **1.12.0-alpha2** (2nd January 2027): **INSTALL.md** archive and install paths, **README.md** “current release”, **Doxyfile** `PROJECT_NUMBER`, **strategy/COMPONENTS-INVENTORY.md** **Version** cell;
* version:
  * **_STLSOFT_VER** is **1.12.0-alpha2** (**_STLSOFT_VER_1_12_0_A02** = `0x010C0042`); **test.unit.versions** asserts it. No subproject composite version changed;


## 1.12.0-alpha1 - 1st January 2027

* fixes:
  * **include/stlsoft/internal/cccap/clang.h** now defines `STLSOFT_ASSERT()` and `__STLSOFT_CF_ASSERT_INCLUDE_NAME` for **1.12** and later, matching the other compiler-capability headers; the previous `STLSOFT_STOCK_ASSERT_()` forms left Clang without those macros once `STLSOFT_HEAD_VER` reached **1.12**, and **stlsoft.h** then `#error`ed;
  * **include/unixstl/unixstl.h** no longer defines `_UNIXSTL_VER_1_8_3` twice;
* testing:
  * **test.unit.stlsoft.string.exception_string** swap cases remain gated until **1.13** (`_STLSOFT_VER` >= `0x010D0000`); **exception_string** still has no `swap`;
* layout:
  * **include/unixstl/filesystem/filesystem_traits.hpp** keeps the `get_root_len_()` `#error` for **1.12.0-beta1** (`0x010C0081`) and later, so **1.12.0-alpha1** still compiles;
* compatibility:
  * subproject root headers require **STLSoft** **1.12.0-alpha1** (**ACESTL**, **ATLSTL**, **COMSTL**, **InetSTL**, **MFCSTL**, **PlatformSTL**, **RangeLib**, **UNIXSTL**, **WinSTL**, **WTLSTL**);
* documentation:
  * **Resizeable Buffer** gold note moved from **CONCEPTS.md** to **strategy/concepts/resizable_buffer.md**; **CONCEPTS.md** keeps a short summary and points at that file;
  * Current-release stamps moved to **1.12.0-alpha1** (1st January 2027): **INSTALL.md** archive and install paths, **README.md** “current release”, **Doxyfile** `PROJECT_NUMBER`, **strategy/COMPONENTS-INVENTORY.md** **Version** cell;
* version:
  * **_STLSOFT_VER** is **1.12.0-alpha1** (**_STLSOFT_VER_1_12_0_A01** = `0x010C0041`); **test.unit.versions** asserts it. No subproject composite version changed;


## 1.11.14 - 31st December 2026

* fixes:
  * **include/comstl/util/value_policies.hpp** — `BSTR_policy::clear()` now sets the `BSTR` to `nullptr` after `SysFreeString()`; previously the freed pointer was left in place;
  * **include/inetstl/filesystem/filesystem_traits.hpp** — `filesystem_traits<char>::get_full_path_name(..., ppFile)` and the `wchar_t` specialisation now leave `*ppFile` as `nullptr` unless the complete path is written, and then set it to the basename; previously a size probe left `*ppFile` unchanged and a short buffer set it from the truncated path;
  * **include/unixstl/filesystem/filesystem_traits.hpp** — `filesystem_traits<char>::get_full_path_name(..., ppFile)` now sets `*ppFile` to the basename when the complete path is written; previously it was always `nullptr`, because the returned length (excluding the `NUL`) was compared with the required size (including the `NUL`);
  * **include/unixstl/system/system_traits.hpp** — `system_traits<char>::get_current_process_path()` (raw and resizeable-buffer overloads) now sets `*ppFile` to the basename, rather than to the last path-name separator;
  * **include/stlsoft/api/internal/stdio.h** — a zero-count `vsnprintf` / `vsnwprintf` length query on Visual C++ 8.0 and later now uses `_vscprintf()` / `_vscwprintf()`; previously `_vsnprintf_s(..., _TRUNCATE, ...)` treated a `NULL` buffer as an invalid parameter and the default handler terminated the process;
  * **include/winstl/clipboard/clipboard_scope.hpp** — `clipboard_scope::owner()` now clears the last error before `GetClipboardOwner()`, so a clipboard with no owner is not reported as a failure because of a stale error code;
  * **include/winstl/conversion/resource_id.hpp** — `basic_resource_id(int)` now zeros the pointer-sized union storage before storing the identifier; previously a 64-bit conversion to the name form could keep unrelated high bits, so the pointer was not equal to `MAKEINTRESOURCE`;
  * **include/winstl/filesystem/filesystem_traits.hpp** — `filesystem_traits<char>::get_full_path_name(..., ppFile)` and the `wchar_t` specialisation now leave `*ppFile` as `nullptr` unless the complete path is written, and then set it to the basename; previously `GetFullPathName` could leave `*ppFile` unchanged on a size probe and could return a null file-part for a trailing separator;
  * **include/winstl/filesystem/path.hpp** — `basic_path::pop()` now removes the last part of a path that ends in a separator; previously `"H:\\abc\\"` became `"H:\\abc"` and `"H:\\xyz\\"` was left unchanged;
  * **include/winstl/system/system_traits.hpp** — `system_traits<char>::get_current_process_path()` and `system_traits<wchar_t>::get_current_process_path()` (raw and resizeable-buffer overloads) now set `*ppFile` to the basename, rather than to the last path-name separator;
* testing:
  * **unixstl** / **winstl** / **inetstl** `ppFile` out-parameters — unit tests (and the existing **process_paths** component cases) now require that a non-`nullptr` `*ppFile` addresses the basename of the written path, not the last path-name separator;
  * **unixstl** / **winstl** / **inetstl** `filesystem_traits::get_full_path_name(..., ppFile)` — unit tests now require that a path with a trailing separator yields a non-`nullptr` `*ppFile` that addresses the terminating `NUL` (the empty basename) or, for a quoted path with **winstl** multibyte, the closing quote; and that `*ppFile` is `nullptr` when the complete path is not written;
  * **run_all_unit_tests.cmd** / **run_all_component_tests.cmd** / **run_all_performance_tests.cmd** / **run_all_automated_tests.cmd** — a failing program now yields a non-zero exit status; previously `%ERRORLEVEL%` was expanded before the enclosing block was executed, so the runner stopped at the first failure but reported success. These runners and **run_all_examples.cmd** now also detect negative exit statuses (e.g. crashes);
  * **test.unit.comstl.security.security_initialisers** — COM is now initialised before `CoInitSecurity()` is called, and an unexpected `HRESULT` is reported by value;
  * **test.unit.comstl.shims.access.string.VARIANT** — the `VT_VARIANT | VT_BYREF` case now expects the text of the referenced `VARIANT`, which `VariantChangeTypeEx()` dereferences, rather than the empty string;
  * Unit and component tests that look up environment variables by name now verify that names are case-insensitive on Windows, by setting a variable under one case and using it under another. `winstl::searchpath_sequence` is not yet covered. No library behaviour changed;
  * **WinSTL** — `environment_variable`, `environment_sequence` (which matches only the exact name when `ignoreCase` is not specified), `get_home_directory()`, `home_directory`, `path_compare_env` / `path_exists_env`, `reg_value::value_expand_sz()`, `system_traits` (`expand_environment_strings()`, `get_environment_variable()`, `get_home_directory()`), and the internal `GetEnvironmentVariableA()` / `GetEnvironmentVariableW()` wrappers;
  * **PlatformSTL** and **STLSoft** — `environment_variable`, `environment_variable_scope`, `environment_variable_traits`, `environment_map`, `system_traits`, `get_home_directory()`, `home_directory`, `cwd_stack`, and `stlsoft_C_environment_variable_exists_m()`. All but the `cwd_stack` and home-directory cases also verify that names are case-sensitive on UNIX;
  * **UNIXSTL** — `environment_variable`, `system_traits`, `get_home_directory()`, and `home_directory` are verified as case-insensitive under **UNIXem**, and all but `home_directory` as case-sensitive on UNIX;
  * **test.component.winstl.system.environment_block** and **test.component.winstl.filesystem.functionals** — placeholder cases replaced with runtime coverage; the former passes the block to a child process, which looks up the variable;
  * **test.component.platformstl.system.environment_map** — the `PATH` enumeration case compares the name without regard to case on Windows, where it is usually spelled `Path`;
  * **test.component.platformstl.dl.module** — under **UNIXem** the case loads `kernel32.dll` and looks up `GetCurrentProcessId`; previously it requested `libc.so` and `malloc`, and **UNIXem** `dlopen()` failed with "Module not found";
  * **test.component.platformstl.filesystem.current_directory_scope** — under **UNIXem** the case resolves both the temporary directory and the current directory with `realpath()` before comparing them; previously it required the two strings to match, and **UNIXem** `getcwd()` returns a drive-rooted path while the temporary directory is named with a leading `/`;
  * **test.component.unixstl.dl.module** — under **UNIXem** the cases load `kernel32.dll` and look up `GetCurrentProcessId`; previously they requested `dlopen(NULL)`, `libc.so`, and `malloc`, and **UNIXem** `dlopen()` failed;
  * **UNIXem** test and example programs — the **PThreads4W** runtime DLL (`pthreadVC3.dll`) is copied beside each executable, so a downloaded build tree can load it; previously the **UNIXem** unit job stopped at `test.unit.platformstl.synch.semaphore` with no runner output, because that job does not put the vcpkg `bin` directory on `PATH`;
  * **test.unit.comstl.util.creation_functions** — COM is now initialised before `co_create_instance()` creates `Scripting.FileSystemObject`; previously the call ran with COM uninitialised;
  * **test.component.winstl.filesystem.path** — `canonicalise()` is expected to write `\`, and `pop()` is expected to leave the root, including the trailing separator of a drive, UNC share, or slash root;
  * **test.unit.inetstl.filesystem.filesystem_traits** — `TEST_ensure_dir_end` now gives each growing path one spare slot for the separator; previously `"abc"` had no room for `"abc/"`, and MSVC `/GS` aborted the process with no runner output;
  * **test.component.platformstl.system.system_traits** — under **UNIXem**, `TEST_get_home_directory` sizes the buffer from the library and compares against `HOME`, or against `HOMEDRIVE`+`HOMEPATH` when `HOME` is absent; previously it sized the buffer from raw `HOME` and compared against that empty name;
  * **test.component.unixstl.system.system_traits** — the resizeable home-directory cases use the same **UNIXem** `HOME` synthesis oracle;
  * **test.unit.winstl.controls.creation_functions** — `TEST_CreateEditA_PRESERVES_HIGH_WORD_STYLES` now checks `WS_GROUP`; `GetWindowLong(GWL_STYLE)` always reports `WS_BORDER` clear on an `EDIT` control;
  * **test.unit.winstl.controls.creation_functions.C** — the C lock-in uses the same `WS_GROUP` check;
  * **test.component.unixstl.system.directory_functions** and **test.component.unixstl.system.home_directory** — under **UNIXem**, a synthesised home path may be drive-rooted; the cases no longer require a leading `/`;
  * **test.unit.stlsoft.string.c_string.wcscpy** and **test.unit.stlsoft.string.c_string.wcsncpy** — the secure short-buffer cases install an invalid-parameter handler that returns, so `wcscpy_s` / `wcsncpy_s` can report `ERANGE`; previously the default MSVC handler terminated the process with no runner output;
  * **test.unit.winstl.shims.access.string.time** — the milliseconds shim cases now expect `GetTimeFormat_msA()` output; previously they required the plain `GetTimeFormatA()` time, which is not a contiguous substring once milliseconds are inserted;
* layout:
  * The environment-variable test programs follow the canonical layout: grouped and sorted includes, file headers, section banners, anonymous namespaces, and `char* argv[]`;
* documentation:
  * **generate_doxygen.sh** converts **doc/** and **include/** once, in a single Ruby process, to a line-preserving Full Group Form tree under `<build-dir>/doxygen/fgf/`, then runs Doxygen on that copy. The **Doxyfile** `INPUT_FILTER` is gone, so generation no longer starts **.dev/bin/convert-doxy-groups.rb** twice per input file. Line numbers stay aligned with the SGF sources; displayed include names stay relative to **include/**; `SOURCE_BROWSER` listings show the FGF copy. **strategy/DOXYGEN_GROUPS.md** describes the new generation path;
  * Completed the partial `\param` lists on the nine **WinSTL** control functions that Doxygen reported as documentation errors: `winstl_C_combobox_gettext()`, `winstl_C_listbox_gettext()`, `winstl_C_edit_getline_a()`, `winstl_C_edit_getline_w()`, `winstl_C_CreateStaticFrame()`, `winstl_C_CreateEditA()`, `winstl_C_CreateEditW()`, `winstl_C_CreateCheckboxA()`, and `winstl_C_CreateCheckboxW()`;
  * **include/stlsoft/stlsoft.h** now defines `STLSOFT_FASTCALL` and `STLSOFT_STDCALL` on the `STLSOFT_DOCUMENTATION_SKIP_SECTION` path, immediately after their `\def` blocks, so Doxygen no longer reports documentation for an unknown define; the compiler-discrimination `#error` path is unchanged;
  * Canonicalised unmapped SGF labels: **include/winstl/system/system_version.hpp** now uses `operating system type` and `operating system version`, with matching **.dev/config/doc/group-section-mappings.PSV** rows, and the empty `public: // accessors` opener is gone; **include/winstl/system/version_info.hpp** nested `const_iterator` groups now use `operators`;
  * **.dev/bin/convert-doxy-groups.rb** leaves SGF-like sample text unchanged inside `\htmlonly`, `\verbatim`, `\code`, and `<pre>` regions, so catalogue examples are no longer converted or reported as unmapped groups;
  * Current-release stamps moved to **1.11.14** (31st December 2026): **INSTALL.md** archive and install paths, **README.md** “current release”, **Doxyfile** `PROJECT_NUMBER`, **strategy/COMPONENTS-INVENTORY.md** **Version** cell;
  * **TODO.md** — **1.11.14** Doxygen-generation speed-up marked done; open Resizeable Buffer follow-ups (**G1**, **G4**, **C6**, **C7**, **P1**–**P3**) deferred to **1.12**, with the **KNOWN_ISSUES.md** **G1** pointer retargeted;
* version:
  * **_STLSOFT_VER** is **1.11.14** (**_STLSOFT_VER_1_11_14** = `0x010B0EFF`); **test.unit.versions** asserts it. No subproject composite version changed;


## 1.11.13 - 28th December 2026

* fixes:
  * **include/stlsoft/string/split_functions.hpp** — annotated the intentional Duff-device fall-through in the vector `split()` overloads with `STLSOFT_FALLTHROUGH()` so GCC `-Wimplicit-fallthrough` is not treated as an error once the restored unit tests instantiate those overloads;
  * **include/winstl/filesystem/findfile_sequence.hpp** — the `(directory, patterns, delim, flags)` constructor now initialises `m_directory` with size 1, matching the other constructors; `auto_buffer` has no default constructor, so the restored multi-pattern directory tests could not compile that overload;
  * **include/stlsoft/string/view_slice_functions.hpp** — MSVC now includes **simple_string.hpp** before the `left_view` / `right_view` / `mid_view` templates, matching the existing Clang / GCC workaround, so qualified `c_str_len()` sees the `basic_simple_string` overload;
  * **include/stlsoft/limits/integral_limits.hpp** — C++17 inline definitions for the `minimum_value` / `maximum_value` member constants, so odr-use (including **xTests** `const&` assertions in the restored **limit_traits** unit) links on MinGW;
* testing:
  * unit- and component-test case function names brought to the house `TEST_` form: construct names keep exact case, leftover prose is shouted, numbered scaffolding is replaced with descriptive names, and signatures are C `(void)` / C++ `()`;
  * Restored runtime unit and component coverage from the internal **1.9-rel** / **1.10** / **1.12** archive testers, replacing compile-only, smoke, and numbered `TEST_1_N` scaffolds. Cases use house `TEST_` names. Empty numbered archive stubs were dropped. Dropped APIs stay unrestored (`sorted_eraser()`, `unsorted_eraser()`, `filter_end()`, and archive `util/resource_id` parse / format / compare);
  * **STLSoft** string — `split()` (including the vector-returning form), `trim_*()`, `left_view` / `right_view` / `mid_view` and `left` / `right` / `mid`, both `find_next_token()` overloads, and `replace()` (`std::string` and `wchar_t`);
  * **STLSoft** conversion — `string_to_integer_range()` / `try_parse_range_of()` for `int`, `sint64_t`, and `uint64_t`; `integer_to_decimal_string()` / `integer_to_hexadecimal_string()` / `integer_to_octal_string()` / `integer_to_zeropadded_decimal_string()` across native and fixed-width types; `sas_to_string`; `union_cast`;
  * **STLSoft** iterators — `eraser()`, `assoc_eraser()`, `string_inserter()`, `string_concatenator()`, `transformer()`, associative select, `filter()`, `push_inserter()`, and `FILE_iterator` integer / double / string writes;
  * **STLSoft** traits, meta, and util — `is_printf_type`, `limit_traits`, `integral_printf_traits`, `integral_format_width_limits`, `must_init`, `std_swap`, `count_decimal_digits()`, and `count_hexadecimal_digits()`;
  * **STLSoft** string-access shims — `std.time` and `std.exception`;
  * **COMSTL** — `method_cast` getter casts, and per-`VT_*` VARIANT string-shim cases (DISPATCH / UNKNOWN skipped: optional CoClass);
  * **WinSTL** — `clipboard_scope` (component: construct, ANSI / Unicode round-trip, counted `set_data`, format availability, `clear()`); `winstl::path` construct / assign / push / pop / canonicalise; `path_squeeze` ladders; memory-mapped-file, readonly map, and view-handle cases; `GetTimeFormat_msA` / `GetTimeFormat_msExA` / `GetTimeFormat_msW`; live-clock SYSTEMTIME / FILETIME elicitation (C and C++); `time_cast` identity, cross-cast, and invalid-value `conversion_error`; `identify_operating_system` mocks plus a live host query (C and C++); `basic_resource_id` integer / `MAKEINTRESOURCE` / name construction; `wait_for_multiple_objects`; FormatMessage-backed `format_message` / `strerror` (C and C++); `findfile_sequence` pattern / files-only / directories-only / multi-pattern against a temporary fixture; FILETIME / SYSTEMTIME string shims;
  * **UNIXSTL** / **PlatformSTL** — memory-mapped-file equality and swap; **test.unit.platformstl.system.str_set** for `system_traits::str_set`;
  * New programs wired into CMake: **test.unit.stlsoft.meta.is_printf_type**, **test.unit.comstl.conversion.method_cast**, **test.component.winstl.clipboard.clipboard_scope**, and **test.unit.platformstl.system.str_set**;
  * Restored programs use the grouped includes layout (component header, **xTests**, **STLSoft**, Standard C++, Standard C);
  * **test.component.winstl.filesystem.path_functions** — the `path_squeeze` zero-capacity cases no longer pass `NULL` through `TEST_MS_EQ`, which MinGW instantiates even behind a runtime buffer-size guard;
  * **test.unit.comstl.conversion.method_cast** — the VARIANT `transfer_resource()` helper is defined in `stlsoft::comstl_project` rather than reopening the `comstl` namespace alias, which MinGW rejects;
  * **test.unit.winstl.system.os_version** — the mock `OSVERSIONINFOEX` / `SYSTEM_INFO` objects rely on namespace-scope zero-initialisation instead of `{ 0 }`, so GCC `-Wmissing-field-initializers` is not treated as an error;
  * MSVC `/WX` residuals in restored tests: **findfile_sequence** copies paths with `memcpy` instead of `strcpy` / `strcat`; VARIANT HRESULT hex literals are cast to `LONG`; **sas_to_string**, **integer_to_string**, and **os_version** (C and C++) suppress C4996 (and **os_version** C4232) via **CMakeLists.txt**; WinSTL time string-shim tests rename the local `string_t` typedef so it does not hide the header typedef; **wait_functions** includes `event` / `process_mutex` / `semaphore` before the component header; **wait_functions** checks the two signalled-event wait results with `TEST_BOOLEAN_TRUE` so MSVC does not instantiate **xTests** `TEST_INT_EQ_ANY_OF2` (C4702 after noreturn `xtests_abend`);
* layout:
  * End-of-file tails across **include/**, **examples/**, and **test/** are normalised with `foss_eof -b 1`: exactly one blank line before the `end of file` marker and one after it, with the marker added where it was missing. Touched files advance **Updated:**, the Synesis Information Systems copyright year, and, in headers, the `_EDIT` counter;
  * The `Note: Auto-generated on 9th August 2026` header line is removed from test programs that exercise their component; it remains on placeholder and generic scaffold programs;
* documentation:
  * Comment and Doxygen prose now spells **filesystem** (the two-word **file system** / **File System** forms are gone; Doxygen library titles use **Filesystem Library**) and **nonmutating** (the hyphenated **non-mutating** form is gone). No identifier or behaviour changed. **Updated:** is **28th December 2026**, and each touched header's EDIT counter advanced. **README.md** heading **Sub-projects** matches the existing **sub-projects** prose;
  * Deeper API documentation on the **1.11.1** Doxygen build: **generate_doxygen.sh** scrapes `PROJECT_NUMBER` from **stlsoft.h** and propagates Doxygen’s exit status; **Doxyfile** excludes `internal/`, `api/`, and `*_X_.h` and sets `QUIET = NO` so progress is shown unless `--quiet` is given; **doc/mainpage.md** links Concepts, Libraries, Patterns, Principles, and Projects; current public headers that lacked file-level markup now carry `\file` / `\brief`; **RangeLib** file briefs filled; listed `\retval` and mixed `@`/`\` introducer defects repaired. Exhaustive per-member documentation remains **1.12**;
  * **strategy/COMPONENTS-INVENTORY.md** refreshed from **1.11.1-rc9** to **1.11.13**: the seven headers added since then, current sub-project versions, **enhanced** badges, includer counts, and changed library and description cells. The citation of the nonexistent **COMPONENTS.md** is dropped, leaving **README.md** as the public catalogue;
  * **README.md** — added the **Developer Experience** section; the component tables follow **strategy/COMPONENTS-INVENTORY.md**, with the **1.11.5** string C-API headers and an *Enhanced* column under **New in 1.11**, refreshed *Enhanced* badges, and `stlsoft/meta/size_of` dropped from the legacy table;
  * Current-release stamps moved to **1.11.13** (28th December 2026): **INSTALL.md** archive and install paths, **README.md** “current release”, **Doxyfile** `PROJECT_NUMBER`;
  * **TODO.md** — **1.11.13** internal-repo unit-test, end-of-file normalisation, and auto-generated `Note:` cleanup items marked done;
  * **TODO.md** — open Resizeable Buffer follow-ups (**G1**, **G4**, **C6**, **C7**, **P1**–**P3**) moved to **1.11.14**, with the **KNOWN_ISSUES.md** **G1** pointer retargeted; completed c-string performance and C API prefix items filed under **1.11.3** and **1.11.5**;
* version:
  * **_STLSOFT_VER** is **1.11.13** (**_STLSOFT_VER_1_11_13** = `0x010B0DFF`); **test.unit.versions** asserts it. No subproject composite version changed;


## 1.11.12 - 14th December 2026

* fixes:
  * **include/stlsoft/conversion/byte_format_functions.hpp** — `format_bytes()`: a null or empty `lineSeparator` disables line wrapping so group separators are still written between every pair of groups (previously the wrap path dropped the group separator and ran groups together, e.g. `"03"`+`"04"` → `"0304"`); size arithmetic uses checked multiplies/adds and returns the maximum `ss_size_t` on overflow; documents the `groupsPerLine` `< 1` / default `-1` convention versus the unsigned wrap check;
  * **include/comstl/string/olestring_functions.h** — `comstl_C_olestring_create_a()` allocates `cch` OLECHARs after a `MultiByteToWideChar(-1)` size query (that count already includes the NUL), matching `comstl_C_olestring_create_w()`; a failed second conversion frees the buffer and returns NULL instead of a leading-NUL stub; `comstl_C_olestring_destroy(NULL)` is a no-op like `CoTaskMemFree(NULL)`; destroy requires `CoTaskMemDidAlloc == 1` (does not treat −1 as ownership);
  * **include/comstl/error/errorinfo_functions.h** — `comstl_C_set_error_info_w_()` keeps the first failing setter `HRESULT` and does not `SetErrorInfo` a partial object; `comstl_C_set_error_info_a_helper_()` frees the `CoTaskMemAlloc` block when `MultiByteToWideChar` fails; added `comstl_C_set_error_info_description_source_and_guid_{a,w}` (C++ three-arg `set_error_info` forwards);
  * **include/comstl/error/excepinfo_functions.h** — `comstl_C_EXCEPINFO_free(NULL)` is a no-op;
  * **include/comstl/memory/functions.h** — `comstl_C_CoTaskMemGetSize()` returns `(cs_size_t)-1` (and sets last-error) when `CoGetMalloc` fails, distinct from a zero-length block; `CoTaskMemDidAlloc` docs require `1` before free/destroy;
  * **include/comstl/util/refcount_functions.h** — `comstl_C_release()` asserts non-NULL like `addref`; file brief is C/C++;
  * **include/comstl/util/stream_functions.h** — `comstl_C_get_stream_size()` returns `E_POINTER` for null `pstm`/`psize` without writing `*psize`; documents pointers; failed `Stat` still leaves `*psize`; file brief is C/C++;
  * **include/winstl/controls/creation_functions.h** — `winstl_C_setchildfont_()` copies the parent font onto the child; `CreateEdit` / `CreateCheckbox` no longer mask styles with `0xFFFF`; C++ `CreateStaticFrame` defaults `id` to `0`; restored the ill-formed `CreateEdit(` overload;
  * **include/winstl/controls/functions.h** — ambient combo/list `gettext` buffers are `LPTSTR`; `insertstring` templates dispatch like `addstring`; `edit_getline` documents the `EM_GETLINE` size contract with a size assert; `getitemdata` documents the `CB_ERR` / `LB_ERR` collision with a stored `0xFFFFFFFF`;
  * **include/winstl/shell/memory/functions.h** — `winstl_C_SHMemGetSize()` returns `(ws_size_t)-1` (and sets last-error) when `SHGetMalloc` fails; `SHMemDidAlloc` docs require `1` before free; Free/Realloc/HeapMinimise briefs name the shell allocator; failed `SHMemRealloc` leaves the original block allocated and valid;
  * **include/winstl/window/gdi_functions.h** — `get_LOGBRUSH` / `get_LOGFONT` parameters are `hbr` / `hfont` (were misnamed `hpal`);
  * **include/winstl/window/menu_functions.h** — menu helpers value-initialise `MENUITEMINFO` before Get/Set;
  * **include/winstl/controls/commctrl_functions.h** — C++ `treeview_getchilditem` / `getrootitem` / `getcaretitem` forward to the matching `winstl_C_treeview_get*` helpers;
* documentation:
  * Retained deprecated C-API wrappers (`comstl__*`, `winstl__*`, and kin) stay in `STLSOFT_DOCUMENTATION_SKIP_SECTION` and are **not** surfaced in generated Doxygen with a documentation-only `\deprecated`; the compiler deprecation message continues to name the `*_C_*` successor; removal remains **1.13**;
  * **include/inetstl/util/uds_helpers.h** — null `path` is documented as empty; exact-fill `sun_path` without a terminating NUL is documented; `EINVAL` “exceeds” markup corrected;
  * **include/winstl/window/message_functions.h** — Doxygen for `winstl_C_SendMessage{,A,W}` and namespaced A/W wrappers; no unsuffixed C++ `SendMessage` (Win32 `TCHAR` macro);
  * **include/winstl/window/creation_functions.h** — file brief is window creation; C docs for all six `CreateWindow*` wrappers; C++ keeps `CreateWindowExA` / `CreateWindowExW` only (`CreateWindowA` / `CreateWindowW` are Win32 macros);
  * **include/winstl/window/font_functions.h**, **gdi_functions.h**, **menu_functions.h**, **scale_functions.h**, **textmetrics_functions.h** — Doxygen for helpers and failure contracts (zero metrics, value-initialised `get_object_helper`, signed inverted `RECT`s, `FALSE` on menu-query failure);
  * Current-release stamps moved to **1.11.12** (14th December 2026): **INSTALL.md** archive and install paths, **README.md** “current release”, **Doxyfile** `PROJECT_NUMBER`;
* testing:
  * **test.unit.stlsoft.conversion.byte_format_functions** — line-separator wrap and overflow lock-ins;
  * **test.unit.comstl.string.olestring_functions.C** — ANSI/wide create content, `create_a` vs `create_w` allocation-size parity, dup parity, and `destroy(NULL)`;
  * **test.unit.comstl.error.errorinfo_functions** / **.C** and **excepinfo_functions** / **.C** — description/source/GUID/help paths, helper NULL input, `description_source_and_guid`, and `EXCEPINFO_free(NULL)`;
  * **test.unit.comstl.memory.functions**, **util/refcount_functions** / **.C**, **util/stream_functions** / **.C** — zero-length/`DidAlloc(NULL)`, C refcount via `IStream`, `get_stream_size` success/failed-`Stat`/NULL contracts;
  * **test.unit.winstl.controls.functions** / **.C**, **creation_functions** / **.C**, **commctrl_functions** / **.C** — combo/list/edit, creation HWND, and treeview lock-ins;
  * **test.unit.winstl.shell.memory.functions** — `SHMemGetSize` sentinel and DidAlloc contract;
  * **test.unit.winstl.window.message_functions.C**, **creation_functions.C**, **gdi_functions** / **.C**, **menu_functions.C**, **scale_functions** / **.C**, **textmetrics_functions.C**, **font_functions.C** — SendMessage/CreateWindow smoke and GDI/menu/scale/text-metrics/font coverage;
* version:
  * **_STLSOFT_VER** is **1.11.12** (**_STLSOFT_VER_1_11_12** = `0x010B0CFF`); **test.unit.versions** asserts it;
  * **comstl** — **1.10.5** (**_COMSTL_VER_1_10_5**), with **STLSoft 1.11.12**;
  * **winstl** — **1.13.1** (**_WINSTL_VER_1_13_1**), with **STLSoft 1.11.12**;
  * No other subproject composite version changed (**inetstl** UDS work was documentation-only; **unixstl** / **platformstl** / **acestl** / **atlstl** / **mfcstl** unchanged);


## 1.11.11 - 10th December 2026

* enhancements:
  * Range, container, string, and sequence components that already provide const `begin()` / `end()` now also provide `cbegin()` / `cend()`, forwarding to those overloads; where const reverse iteration already exists, `crbegin()` / `crend()` forward to `rbegin()` / `rend()`. Components that only expose mutable iterators (for example **winstl** `reg_key_sequence` and `reg_value_sequence`) are unchanged. Per-header version quadruples on the touched headers were bumped;
* fixes:
  * **include/stlsoft/time/fast_strftime.hpp** — `stlsoft::fast_strftime()` / `fast_wcsftime()` defect hardening: unsupported and unknown conversion codes (and `%#%`) consume only the specifier so following text is emitted; `%#j` formats day-of-year values below 100 correctly (including day 10); `cchDest == 0` returns `0` without writing through `dest` (strftime-style; unlike `snprintf()`, a zero or undersized buffer does not report a required length); years ≥ 10000 use variable-width decimal; MSVC `#` (unpadded) fields size the destination by characters actually written so exact-fit buffers succeed; cautious `v >= 10` on the hashed three-digit day path;
  * **include/stlsoft/time/fast_strftime.hpp** — `finish_one_digit` writes `T_char('0' + v)` so MSVC C4244 (`int` → `T_char`) is not treated as an error under `/WX` (char and `wchar_t` instantiations);
* refactoring:
  * **include/stlsoft/time/fast_strftime.hpp** — `stlsoft::fast_strftime()` / `fast_wcsftime()` scans until the format NUL (no length pre-pass) and dispatches each conversion once; unhashed `%Y-%m-%d` is recognised as `%F` and unhashed `%H:%M:%S` as `%T` (a hashed year or hour still formats that field only);
* testing:
  * **test.unit.stlsoft.containers.pod_vector**, **test.unit.stlsoft.containers.fixed_array**, **test.unit.stlsoft.containers.static_array**, **test.unit.stlsoft.containers.unsorted_map**, **test.unit.stlsoft.collections.array_view**, **test.unit.stlsoft.collections.array_proxy**, **test.unit.stlsoft.string.string_view**, **test.unit.stlsoft.string.string_slice**, **test.unit.stlsoft.string.simple_string**, and **test.unit.stlsoft.string.static_string** lock `cbegin()` / `cend()` to the const `begin()` / `end()` range, and `crbegin()` / `crend()` where const reverse iteration exists;
  * **test.unit.stlsoft.time.fast_strftime** — unit lock-ins for supported conversion codes and the hardening cases above (narrow + wide where applicable); **TESTING.md** regenerated;
  * **test.performance.stlsoft.time.fast_strftime** — performance comparison against `strftime()` / `wcsftime()`, including a hashed leading-zero format, a year ≥ 10000, and a 120-character literal format; under MSVC the year ≥ 10000 row does not call `strftime()` because the UCRT invalid-parameter handler terminates when `tm_year` is outside `[-1900, 8099]`;
* documentation:
  * Doxygen for `fast_strftime` / `fast_wcsftime` documents the zero/undersized-buffer return contract versus `snprintf()`, and aligns `#` / `%n` notes with behaviour;
  * **TODO.md** — 1.11 hardening marked done; **1.12** tracks GNU `%-` and the remaining stubbed conversion codes (`%c`, `%g`, `%G`, `%p`, `%r`, `%V`, `%x`, `%X`, `%z`, `%Z`) with example/unit/blog completeness;
  * Current-release stamps moved to **1.11.11** (10th December 2026): **INSTALL.md** archive and install paths, **README.md** “current release”, **Doxyfile** `PROJECT_NUMBER`;
* version:
  * **_STLSOFT_VER** is **1.11.11** (**_STLSOFT_VER_1_11_11** = `0x010B0BFF`); **test.unit.versions** asserts it. No subproject composite version changed;


## 1.11.10 - 8th December 2026

* build:
  * CI job **cell-unixem** (`windows-cl-unixem`, Visual C++ only) builds and runs the full suite with `USE_UNIXEM`, so **UNIXSTL** is exercised under synthesised UNIX on Windows. **.github/workflows/ci-cell.yml** installs **UNIXem** into the shared SIS deps prefix, installs **PThreads4W** (`pthreads:x64-windows` via vcpkg), passes `-DUSE_UNIXEM:BOOL=ON` and `-DPTHREADS4W_ROOT`, and fails the job if `USE_UNIXEM` is not on or `PThreads4W_DIR` is missing. A non-`cl` **UNIXem** request exits 1;
  * **CMakeLists.txt** — on Windows, `USE_UNIXEM` `find_package`s **PThreads4W** without the vcpkg toolchain file: `_VCPKG_INSTALLED_DIR` and `VCPKG_TARGET_TRIPLET` are derived from `PTHREADS4W_ROOT` so `PThreads4WConfig.cmake`'s `NO_DEFAULT_PATH` search succeeds. The build defines `HAS_PThreads4W`, `HAS_PTHREADS4W`, and `UNIXSTL_FORCE_PTHREADS`. **cmake/TargetMacros.cmake** links `PThreads4W::PThreads4W` into test and example programs. The **unixstl** synch component tests (`process_mutex`, `thread_mutex`, `tss_index`) apply GCC `-pthread` when `UNIX` is set;
  * **unixstl::pid_sequence** is Linux/macOS only. Under `USE_UNIXEM`, `PLATFORMSTL_OS_IS_UNIX` would select that header on Windows and it `#error`s. **examples/by_library/system/CMakeLists.txt**, **test/component/unixstl/system/CMakeLists.txt**, and **test/unit/platformstl/system/CMakeLists.txt** drop `# SIS:AUTO_GENERATED` and add the `pid_sequence` subdirectory only when `NOT USE_UNIXEM`;
* fixes:
  * **include/unixstl/filesystem/pipe.hpp** — a failed `::pipe()` sets both handles to `-1` before the exception policy runs, so a noreturn policy is not followed by unreachable assignments;
  * **include/platformstl/system/environment_variable_traits.hpp** — the POSIX `extern "C" char **environ` is declared on native UNIX hosts. Under **UNIXem**, `PLATFORMSTL_OS_IS_UNIX` is set while the CRT is still the Windows UCRT, where `environ` is a macro for `__p__environ`; the bare declaration is MSVC C4273 (inconsistent dll linkage);
  * **include/stlsoft/conversion/integer_to_string/integer_to_octal_string.hpp** — the array overload static-asserts against `maxOctalWidth` rather than `maxDecimalWidth`, so an array long enough for the decimal form but not the octal form (e.g. 21 elements for a signed 64-bit value, which needs 24) no longer compiles and then underruns;
  * documented input-parameter `\pre` clauses that had no check now have a debug-only assert, and release builds are unchanged: the pointer-form `integer_to_decimal_string()`, `integer_to_hexadecimal_string()`, `integer_to_octal_string()`, `integer_to_base32_string()`, and `integer_to_base36_string()` (`buf`, the `cchBuf` width floor, and `numWritten`); `integer_to_lc_string()` (the `cchDest` width floor, documented under that name); `stlsoft_C_environment_variable_exists_m()` (`name`); `unixstl::system_traits<>::get_environment_variable()` (`name`, and `buffer` when `cchBuffer` is non-zero); and the **winstl** C++ `write_console_string()` / `write_console_line()` overloads (`s` when `n` is non-zero);
  * **include/unixstl/filesystem/filesystem_traits.hpp** and **include/winstl/filesystem/filesystem_traits.hpp** — the three-argument `remove_dir_end()` overloads assert `0 == len || NULL != dir`, matching their `\pre`, rather than `NULL != dir`, so a null `dir` with a zero `len` no longer trips a debug assert;
  * **include/unixstl/filesystem/current_directory_scope.hpp** and **include/winstl/filesystem/current_directory_scope.hpp** — `get_previous()` returns `m_previous.data()`, so the previous path is returned as a C string rather than being passed to a non-existent `c_str_ptr()` overload for `auto_buffer`;
  * **include/winstl/shims/access/string/LSA_UNICODE_STRING.hpp** — `LSA_UNICODE_STRING::Length` is treated as a byte count (`Length / sizeof(WCHAR)`) when copying into `cstring_maker` and when `c_str_len` reports the character count;
  * Stream inserters that named the stream parameter `s` and then referred to `stm` (or the reverse) now use `stm` throughout, so those `operator<<` overloads compile (**acestl** `ACE_String_Base`, **comstl** `errorinfo_desc`, and the other touched inserters);
* deprecation:
  * **include/stlsoft/properties/field_properties.hpp** and **include/stlsoft/properties/method_properties.hpp** are marked `STLSOFT:FILE_DEPRECATED` and emit a `#pragma message` that they will be removed from a future version. Their unit tests are removed (they did not build on compilers that lack member-function template parameters);
* testing:
  * **test.unit.unixstl.exception.throw_policies** — `unix_exception_policy` throws are caught inside the `try`, and `TEST_BOOLEAN_TRUE` runs after it, so a noreturn `STLSOFT_THROW_X` is not followed by `TEST_FAIL` (MSVC C4702 under `/WX`);
  * UNIXSTL component tests tolerate **UNIXem** gaps: `PATH_MAX` falls back to 4096 in **test/component/unixstl/filesystem/current_directory_scope/entry.cpp** and **test/component/unixstl/system/directory_functions/entry.cpp**; **test/component/unixstl/filesystem/directory_functions/entry.cpp** zero-initialises `stat` and tests `S_IFDIR == (st.st_mode & S_IFMT)` (`S_ISDIR` is absent under MSVC/**UNIXem**; the zero-init keeps MSVC C4701 off under `/WX`); **test/component/unixstl/filesystem/memory_map_functions/entry.cpp** and **test/component/unixstl/filesystem/handles/memory_mapped_file_view_handle/entry.cpp** map with `MAP_PRIVATE` (`MAP_SHARED` is absent) and compare `write()` as `int` (`ssize_t` is absent); **test/component/unixstl/filesystem/pipe/entry.cpp** does the same for `read()` / `write()`; **test/component/unixstl/system/console_functions/entry.cpp** narrows `get_console_width()` to `int` so the `~0` "no width" sentinel is `-1` (C4267);
  * canonicalisation of test-case function names;
  * Stream-insertion unit coverage for the touched inserters (**acestl**, **atlstl**, **comstl** including `errorinfo_desc`, **mfcstl**, **stlsoft**, **unixstl**, **winstl**), plus MinGW-clean `FILETIME` / `LSA_UNICODE_STRING` fixtures;
* documentation:
  * Comment and Doxygen prose now spells **filesystem** (the hyphenated **file-system** form is gone). No identifier or behaviour changed. **Updated:** is **7th December 2026**, and each file's EDIT counter advanced: **include/inetstl/filesystem/filesystem_traits.hpp**, **include/inetstl/filesystem/findfile_sequence.hpp**, **include/inetstl/filesystem/functionals.hpp**, **include/inetstl/filesystem/searchspec_sequence.hpp**, **include/platformstl/error/error_desc.hpp**, **include/platformstl/filesystem/file_path_buffer.hpp**, **include/platformstl/filesystem/filesystem_traits.hpp**, **include/platformstl/filesystem/path.hpp**, **include/platformstl/filesystem/path_buffer.hpp**, **include/platformstl/filesystem/readdir_sequence.hpp**, **include/stlsoft/filesystem/io_functions.hpp**, **include/stlsoft/filesystem/searchspec_sequence.hpp**, **include/unixstl/filesystem/current_directory_scope.hpp**, **include/unixstl/filesystem/filesystem_traits.hpp**, **include/unixstl/filesystem/functionals.hpp**, **include/unixstl/filesystem/glob_sequence.hpp**, **include/unixstl/filesystem/path.hpp**, **include/winstl/filesystem/current_directory_scope.hpp**, **include/winstl/filesystem/filesystem_traits.hpp**, **include/winstl/filesystem/findfile_sequence.hpp**, **include/winstl/filesystem/functionals.hpp**, **include/winstl/filesystem/path.hpp**, and **include/winstl/winstl.h**;
  * **strategy/COMPONENTS-INVENTORY.md** — the **inetstl/filesystem/functionals.hpp** row says "Filesystem functionals";
  * The **1.9.1-beta12** bullets for `unixstl::system_traits` and `winstl::system_traits` now say "non filesystem related";
  * **include/unixstl/synch/process_mutex.hpp** — member and shim documentation is sentence-cased and reflowed (comment and layout only);
  * Input-parameter precondition checks now have a matching Doxygen `\pre` (comment only; no new asserts). Covered: null and non-empty pointers, subscript and `range_check_` indexes, and ordering relationships (stopwatch epochs, string positions, iterator ranges, case-table indexes) across **comstl**, **inetstl**, **platformstl**, **rangelib**, **stlsoft**, **unixstl**, and **winstl**. Object-state checks (`empty()`, `is_valid()`, member nullness) are not recorded as input-parameter `\pre`. Clauses that had no check are now enforced (see **fixes**);
  * `\pre` clauses that did not describe their function are corrected: `nullptr != pfnAlloc` is removed from `stlsoft_C_auto_buffer_initialise()` and `stlsoft_C_auto_buffer_resize()` (not a parameter); `nullptr != pLenToDecrease` is removed from the **unixstl** and **winstl** `filesystem_traits` `remove_dir_end()` declarations (the pointer is optional); the four parameterless **winstl** `get_*_time_as_*()` overloads no longer state a `\pre` on their local; `localise_local_time_to_UTC_time()` names `localTime`; and a stray `#if 0` `\pre` pair is gone from **include/winstl/filesystem/filesystem_traits.hpp**;
* version:
  * **_STLSOFT_VER** is **1.11.10** (**_STLSOFT_VER_1_11_10** = `0x010B0AFF`); **test.unit.versions** asserts it. No subproject composite version changed;


## 1.11.9 - 14th November 2026

* behaviour:
  * exception messages across **acestl**, **atlstl**, **comstl**, **inetstl**, **mfcstl**, **platformstl**, **rangelib**, **stlsoft**, **unixstl**, and **winstl** use the house forms: `"failed to <verb> <object>"` for runtime conditions, and a bare lowercase noun phrase (e.g. `"index out of range"`) for programmer errors. The `"Cannot …"` / `"Could not …"` / `"Failed to …"` and class-prefix qualifier forms are gone. Notable cases: **unixstl** mutex `"failed to set initialise PTHREADS mutex"` is now grammatical; **winstl** `process_module_sequence` (`"failed to enumerate process modules"`) is distinct from `pid_sequence` (`"failed to enumerate processes"`); **comstl** `variant_type_exception` no longer carries a fixed `"VARIANT type exception"` constructor message (it forwards the `HRESULT` and gains a reason-taking overload);
* layout:
  * wholesale canonicalisation of header-block indents, including the version-number lines;
* documentation:
  * **strategy/DOXYGEN_GROUPS.md** defines the Full Group Form (FGF) and Simplified Group Form (SGF) of member groups in aggregate types;
  * **.dev/bin/convert-doxy-groups.rb** converts between FGF and SGF (`--to-sgf` / `--to-fgf`, with `expansive` and `line-preserving` modes) and validates SGF group names (`--validate`, with optional `--fix`), with `--allow-sgf-triple-exemptions` for unmapped labels written as `/// Title`, and is the **Doxyfile** `INPUT_FILTER` so that Doxygen processes FGF while the source is written in SGF;
  * **.dev/config/doc/group-section-mappings.PSV** maps FGF titles to a canonical SGF name and any SGF aliases;
  * the 1.10 Doxygen `\defgroup` catalogues are restored under **doc/src/** as `*.cxx` (**concepts**, **libraries**, **pages**, **patterns**, **principles**, **projects**, **publishing**). **Doxyfile** `FILE_PATTERNS` includes `*.cxx`. Library group ids are canonical (`group__library__FileSystem`, `group__library__Error`, `group__library__Exception`, `group__library__Iterator`, `group__library__Security`, `group__library__ToolHelp`). `\example` paths point at current **examples/** programs. An `UNC` alias keeps Windows long-path fragments from being read as commands. `\param` names match signatures;
  * programmer-error exception types carry a Doxygen note distinguishing them from a valid runtime condition (`rangelib::empty_range_exception`, `comstl::variant_type_exception`, `winstl::invalid_calling_convention_exception`, and the `wait_failed_logic_exception` derivatives in **include/winstl/synch/exceptions.hpp**);
  * aggregate-type documentation section labels are sentence case;
  * **strategy/EXCEPTION_MESSAGES.md** surveys the messages, with links into the headers;
* testing:
  * **.dev/test/unit/test_convert_doxy_groups.rb** covers **convert-doxy-groups.rb**;
* version:
  * **_STLSOFT_VER** is **1.11.9** (**_STLSOFT_VER_1_11_9** = `0x010B09FF`); **test.unit.versions** asserts it. No subproject composite version changed;


## 1.11.8 - 10th November 2026

* refactoring:
  * **include/stlsoft/api/internal/ctype.h** — shared ASCII case-fold helpers `stlsoft_C_strnicmp_fold_char_m_()` / `stlsoft_C_strnistrn_fold_char_m_()` and `stlsoft_C_strnicmp_fold_char_w_()` / `stlsoft_C_strnistrn_fold_char_w_()`; **include/stlsoft/string/c_string/strnicmp.h** and **include/stlsoft/string/c_string/strnistrn.h** call them;
  * `#pragma once` is gated on `STLSOFT_PPF_pragma_once_SUPPORT` (the obsolete `STLSOFT_CF_PRAGMA_ONCE_SUPPORT` guard is gone);
  * **include/stlsoft/api/internal/stdio.h** — `STLSOFT_API_INTERNAL_stdio_vsnprintf()` and `STLSOFT_API_INTERNAL_stdio_vsnwprintf()`, with `STLSOFT_vsnprintf_SUPPORT` / `STLSOFT_vsnwprintf_SUPPORT` (Visual C++ `_vsnprintf_s` / `_vsnwprintf_s` with `_TRUNCATE` from `_MSC_VER` 1400, otherwise `_vsnprintf` / `_vsnwprintf`; other compilers `vsnprintf`). **include/stlsoft/util/string/vsnprintf.h** calls those internal functions; the public **snprintf.h** / **vsnprintf.h** headers stay;
* documentation:
  * documentation tweak for `comstl_C_BSTR_compare()` and `BSTR_compare()`;
* testing:
  * **test.scratch.versions.format** uses **woad** colours, as **test.scratch.versions.iostreams** does;
  * **test.unit.stlsoft.util.string.snprintf** and **test.unit.stlsoft.util.string.vsnprintf** (C and C++) cover truncation and the `vsnprintf` entry points;
* compatibility:
  * subproject root headers require **STLSoft** 1.11.8 (**ACESTL**, **ATLSTL**, **COMSTL**, **InetSTL**, **MFCSTL**, **PlatformSTL**, **RangeLib**, **UNIXSTL**, **WinSTL**, **WTLSTL**);
* version:
  * **_STLSOFT_VER** is **1.11.8** (**_STLSOFT_VER_1_11_8** = `0x010B08FF`); **test.unit.versions** asserts it. No subproject composite version changed;


## 1.11.7 - 8th November 2026

* fixes and refactoring:
  * path classification (defect fixes from **path-classify**; new functionality withheld for a later release):
    * **WinSTL** — a complete UNC root without a trailing separator (e.g. `"\\\\server\share"`) now classifies as `UncRooted` (was `UncIncomplete`); `"\\?\"` / `"\\?\UNC\"` long-path prefixes hardened (non-UNC, non-drive forms classify as `Invalid`); the `"\\.\"` device namespace classifies as `Invalid`; UNC server/share parsing rewritten; invalid-character rules now applied to the UNC root;
    * **STLSoft / UnixSTL / WinSTL** — Windows drive letters are recognised as ASCII `A`–`Z` / `a`–`z` only, replacing locale-dependent `isalpha()` / `iswalpha()`;
    * **UnixSTL** — Windows invalid-character rules and backslash-as-separator now apply only under `_WIN32` (incl. **UNIXem**); on native UNIX, `\` is an ordinary name character and only NUL is invalid;
    * **STLSoft** — path-classification results now populate `numDotsDirectoryParts` (exact `"."` / `".."` directory parts; entry excluded);
    * documentation — coarse traits string predicates vs `path_classify` completeness documented (**unixstl/filesystem/filesystem_traits.hpp**, **unixstl/filesystem/path_classify_functions.h**);
* boilerplate:
  * consistent descriptive namespace comment separators;
* testing:
  * **Test coverage expansion (1.11.2 increment)** — comprehensive unit- and component-test suites across all sub-projects; **~640 new** test programs (from **86** to **~708** buildable on Unix/macOS);
  * **ACESTL** — full unit + component coverage (`shims`, `memory/message_block_functions`, `collections/message_queue_sequence`, `network/socket_functions`, `reactor/custom_event_handler`, …); gated on **`HAS_ACE`**;
  * **ATLSTL** — **11** unit tests; **`DEFERRED.md`** documents skipped GUI/`module_scope` components;
  * **MFCSTL** — **21** new unit tests (collections, shims, string, util);
  * **COMSTL** — **27** unit + **1** component (`rot_functions`); **`SKIPPED.md`** for SAPI/typelib/cross-apartment cases;
  * **INETSTL** — exception, filesystem traits/functionals, network session/connection (WinInet sequences intentionally excluded);
  * **UnixSTL** — **56** tests (full public API);
  * **PlatformSTL** — **53** tests (full public API);
  * **WinSTL** — **~200** tests (unit + component; GUI/interactive scopes excluded);
  * **STLSoft** — **~300** unit + **~13** component tests for substantive components (`meta/`, `obsolete/`, `internal/` excluded);
  * Test infrastructure scripts under **`test/scripts/`** (`scaffold_missing_tests.py`, `generate_*_tests.py`, `fix_failed_tests.py`, …);
  * **`test.unit.versions`** — aligned with **1.11.1-rc6** (**`_STLSOFT_VER_1_11_1_RC6`**);
  * new suites **test.unit.unixstl.filesystem.path_classify** and **test.unit.winstl.filesystem.path_classify**; R9/R10 cases added to both **`filesystem_traits`** unit suites;
* version:
  * **_STLSOFT_VER** is **1.11.7** (**_STLSOFT_VER_1_11_7** = `0x010B07FF`); **test.unit.versions** asserts it. No subproject composite version changed;


## 1.11.6 - 6th November 2026

* build:
  * CI installs **woad** before **xTests**, which **xTests** 0.29 requires;
* documentation and boilerplate:
  * C++ namespace closer in **test/unit/stlsoft/string/special_string_instance/entry.cpp** is spelled `// namespace`;
  * **INSTALL.md** archive examples name **STLSoft-1.11.6**;
  * **Doxyfile** `PROJECT_NUMBER` is **1.11.6**;
* version:
  * **_STLSOFT_VER** is **1.11.6** (**_STLSOFT_VER_1_11_6** = `0x010B06FF`); **test.unit.versions** asserts it. No subproject composite version changed;


## 1.11.5 - 2nd November 2026

* additions:
  * **include/stlsoft/string/c_string/strdup.h** — `stlsoft_C_strdup()` hides `strdup()` / `_strdup()`; a null source returns null;
  * **include/stlsoft/string/c_string/wcscpy.h** and **include/stlsoft/string/c_string/wcsncpy.h** — `stlsoft_C_wcscpy()` and `stlsoft_C_wcsncpy()` take a destination capacity and hide `wcscpy_s()` / `wcsncpy_s()`. The secure return code is discarded; the classic forms ignore the destination capacity;
  * **include/stlsoft/string/error/strerror.h** — `stlsoft_C_strerror()` takes an error code, a destination capacity, a destination buffer, and an optional pointer to the required length, and hides `strerror()` / `strerror_s()`;
  * **include/stlsoft/api/external/memfns.h** — `STLSOFT_API_EXTERNAL_memfns_memchr`, `STLSOFT_API_EXTERNAL_memfns_wmemchr`, and `STLSOFT_API_EXTERNAL_memfns_wmemmove`;
  * **include/stlsoft/api/internal/stdio.h** — `STLSOFT_API_INTERNAL_stdio_fopen_w()` (Visual C/C++ only), the wide counterpart of `STLSOFT_API_INTERNAL_stdio_fopen_m()`;
* behaviour:
  * **include/stlsoft/api/external/time.h** — `STLSOFT_LF_SUPPORT_STD_asctime_s`, `STLSOFT_LF_SUPPORT_STD_ctime_s`, `STLSOFT_LF_SUPPORT_STD_gmtime_s`, and `STLSOFT_LF_SUPPORT_STD_localtime_s` are defined only when both `__STDC_LIB_EXT1__` and `__STDC_WANT_LIB_EXT1__` are defined (C11 Annex K is optional), in C as well as C++; they had been defined for any C++11 translation unit. The GCC `*_r` block now excludes `__MINGW32__` as well as `__MINGW64__`. The spurious C++23 `STLSOFT_LF_SUPPORT_STD_gmtime_r` / `STLSOFT_LF_SUPPORT_STD_localtime_r` block is removed, and the matching dead conditions are removed from **include/stlsoft/api/internal/time.h**;
  * **include/stlsoft/api/internal/time.h** — the `gmtime` and `localtime` adaptations return `EINVAL` rather than `errno` when the conversion fails and `errno` is 0, so failure is never reported as success;
  * **include/stlsoft/api/internal/memfns.h** — `STLSOFT_API_INTERNAL_memfns_memcpy()`, `_memset()`, `_wmemcpy()`, and `_wmemset()` no longer substitute dummy buffers under GCC when a null pointer is passed with a count of 0; they return `dest`. The precondition is `0 == count || nullptr != ptr`, and each function is now documented;
  * **include/stlsoft/conversion/byte_format_functions.hpp** — `impl::format_hex_uint128()` and `impl::format_hex_uint256()` no longer swap their halves when `highByteFirst` is `true`, so the output is in byte order, like `format_hex_uint16()` to `format_hex_uint64()`. `format_bytes()` with `cb == 0` writes a terminating NUL when `cchBuff` is not 0. The `STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF` path formats into a local buffer and copies the digits, so an exact-sized caller buffer is no longer overrun by `stlsoft_C_snprintf()`'s NUL;
  * **include/stlsoft/algorithms/pod.hpp** — `pod_copy_n()`, `pod_copy()`, `pod_move_n()`, `pod_move()`, and the `pod_fill_n()` forms skip the CRT call for a count of 0, so a null pointer is legal for an empty range. **include/stlsoft/string/char_traits.hpp** — `compare()` returns 0 and `find()` returns null for a count of 0, and assert on a null string only when the count is not 0. **include/stlsoft/string/c_string/strnchr.h** — a count of 0 returns null;
  * **include/stlsoft/exception/special/errno_exception.hpp** — `errno_exception(ENOMEM)` returns a static string and does not allocate: `"Not enough memory"` when `_MSC_VER` is set, otherwise `"Cannot allocate memory"`. `free_context_()` frees only a non-null construction copy;
* refactoring:
  * **include/stlsoft/exception/special/errno_exception.hpp** — `strerror_s` / `_strdup` and `strerror` stay inside `strerror_message_()`. `ENOMEM` still returns the static string and does not call it;
  * **include/stlsoft/error/error_desc.hpp** — the narrow and wide `error_desc` message copies are made through `stlsoft_C_strerror()` (a 241-character buffer, refetched at the reported length when a secure message is longer); the private `strerror_s` / `strerror` invokers are gone;
  * **include/platformstl/filesystem/FILE_stream.hpp** — `FILE_stream_base` opens files through `STLSOFT_API_INTERNAL_stdio_fopen_m()` and `STLSOFT_API_INTERNAL_stdio_fopen_w()` rather than discriminating on `STLSOFT_USING_SAFE_STR_FUNCTIONS` itself;
  * **include/stlsoft/algorithms/std/alt.hpp** — `std_copy()`, `std_fill_n()`, and `std_transform()` keep a handwritten loop when `STLSOFT_USING_SAFE_STR_FUNCTIONS` is set, because the secure CRT deprecates the standard algorithms for character buffers. This is not a `*_s` call;
  * **include/stlsoft/api/external/** and **include/stlsoft/internal/cccap/** — discrimination on `STLSOFT_CF_PRAGMA_ONCE_SUPPORT` moved to `STLSOFT_PPF_pragma_once_SUPPORT`, which each **cccap** header now defines wherever it defines `STLSOFT_CF_PRAGMA_ONCE_SUPPORT`; C++ comments removed from the API external headers, and their documentation markup says "external" rather than "internal". The seventeen **include/winstl/api/external/** headers received the same change;
  * **C API prefixes** — the C functions of **comstl**, **inetstl**, and **winstl** are renamed to the `<subproject>_C_` form (`comstl_C_*`, `inetstl_C_*`, `winstl_C_*`). The old names (`comstl__*`, `comstl_c_*`, `inetstl_c_*`, `winstl__*`) are retained as deprecated, each naming its successor, until at least **1.13**. Headers: **include/comstl/error/errorinfo_functions.h**, **include/comstl/error/excepinfo_functions.h**, **include/comstl/memory/functions.h**, **include/comstl/string/BSTR_functions.h**, **include/comstl/string/olestring_functions.h**, **include/comstl/util/CY_functions.h**, **include/comstl/util/DECIMAL_functions.h**, **include/comstl/util/VARIANT_functions.h**, **include/comstl/util/object_functions.h**, **include/comstl/util/refcount_functions.h**, **include/comstl/util/stream_functions.h**, **include/inetstl/util/uds_helpers.h**, **include/winstl/controls/commctrl_functions.h**, **include/winstl/controls/creation_functions.h**, **include/winstl/controls/functions.h**, **include/winstl/process/functions.h**, **include/winstl/shell/memory/functions.h**, **include/winstl/time/comparison_functions.h**, **include/winstl/window/creation_functions.h**, **include/winstl/window/font_functions.h**, **include/winstl/window/gdi_functions.h**, **include/winstl/window/menu_functions.h**, **include/winstl/window/message_functions.h**, **include/winstl/window/scale_functions.h**, and **include/winstl/window/textmetrics_functions.h**. **strategy/COMPONENTS-INVENTORY.md** lists the new names;
  * **include/stlsoft/string/c_string/strnchr.h**, **include/stlsoft/string/c_string/strnstrn.h**, **include/stlsoft/string/char_traits.hpp**, and **include/unixstl/process/functions.h** call `STLSOFT_API_EXTERNAL_memfns_memchr`, `_wmemchr`, `_memcmp`, `_wmemcmp`, and `_memcpy` rather than the global CRT functions;
  * **include/stlsoft/api/internal/** — **bitfns.h**, **memfns.h**, **stdio.h**, and **time.h** document each adaptation (the `popcount` forms are defined only when an external adaptation is available, so clients test for the macro of the same name), and the **time.h** notes state the non-thread-safe `gmtime()` / `localtime()` fallback;
  * **include/comstl/string/olestring_functions.h** — `comstl_C_olestring_create_w()` calls `stlsoft_C_wcscpy()` with capacity `1 + cch`;
  * **include/comstl/string/bstr.hpp** — the wide constructor calls `stlsoft_C_wcscpy()` with capacity `actualLen`, and `append()` calls `stlsoft_C_wcsncpy()` with capacity `totalLen` and count `len`. Those counts are unchanged;
* compatibility:
  * **include/stlsoft/iterators/common/string_concatenation_flags.hpp** — `string_concatenation_flags` enumerators are arrayed (`None`, then `, AlwaysSeparate`) to avoid a trailing comma;
* testing:
  * **test.unit.stlsoft.conversion.byte_format_functions** — `format_bytes()` and the line-wrapping form: zero bytes, all nibbles, groupings of 1 to 32, partial and exact lines, a zero grouping (defaults to 4), null, empty, and multi-character separators, and non-positive `groupsPerLine`; `impl::format_hex_uint8()` to `impl::format_hex_uint256()` for case and byte order; the exact-fit and `cb == 0` NUL. **test.unit.stlsoft.conversion.byte_format_functions.sprintf** builds the same source with `STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF`;
  * **test.unit.stlsoft.algorithms.pod** — new; `pod_copy_n()`, `pod_copy()`, `pod_move_n()`, `pod_move()`, and `pod_fill_n()`: empty ranges neither read nor write, copies of different element types, and overlapping moves;
  * **test.unit.unixstl.process.functions** and **test.unit.stlsoft.string.c_string.strnchr** (C and C++) — extended;
  * **test.unit.stlsoft.error.error_desc** — the `strerror()` / `stlsoft_C_strerror()` message paths for `error_desc`;
  * **test.unit.stlsoft.exception.special.errno_exception** — new; includes the static, non-allocating `ENOMEM` text;
  * **test.unit.stlsoft.string.c_string.strdup**, **test.unit.stlsoft.string.c_string.wcscpy**, **test.unit.stlsoft.string.c_string.wcsncpy**, and **test.unit.stlsoft.string.error.strerror** — new, for the corresponding `stlsoft_C_*` functions;
  * **test.unit.stlsoft.string.c_string_traits** and **test.unit.stlsoft.string.char_traits** — `char_copy()`, `assign()`, and `copy()` with a count of 0 neither write nor dereference, high-value characters, and narrow and wide forms;
  * **test/component/inetstl/util/uds_helpers** — uses the `inetstl_C_` names;
* build:
  * **CMakeLists.txt** requires **xTests** 0.28.2, **UNIXem** 1.14.2, **woad** 0.2.1, **shwild** 0.12.15, and **cstring** 4.0.19;
  * **.dev/bin/check_unit_test_names.rb** 0.3.1 accepts a `runnerName` argument to `XTESTS_START_RUNNER*` as well as `__FILE__`;
  * **test/unit/stlsoft/conversion/byte_format_functions/CMakeLists.txt** no longer carries `# SIS:AUTO_GENERATED`; it adds the `.sprintf` program;
  * **.dev/bin/generate_cmakelists.rb** 0.2.0. The default `--mode modern` names a generated program the way xTests infers a runner from `__FILE__`: a stem of `entry` or `main` walks up to **test**, **example**, or **examples** (**examples** becomes `example`) and joins that anchor to the leaf with `.`. `--mode legacy` keeps the leaf directory name. `--dry-run` reports each **CMakeLists.txt** that would be created or updated and does not write. Searches skip **.dev/**, **cmake/**, **doc/**, **include/**, and **strategy/**. A **CMakeLists.txt** whose first line is not `# SIS:AUTO_GENERATED` is left untouched;
  * Nineteen **examples** programs now use that dotted name: seventeen `example.by_library.…` targets that had been the leaf directory, **example.by_project.unixstl.filesystem.rewind_dir** (was `example.unixstl.filesystem.rewind_dir`), and **example.by_project.winstl.diagnostics.printf_debug_string** (was `printf_debug_string`);
  * Eleven performance and scratch targets include the directory they omitted: **test.performance.platformstl.diagnostics.stopwatch**, **test.performance.platformstl.filesystem.file_lines**, **test.performance.stlsoft.containers.frequency_map**, **test.performance.stlsoft.diagnostics.doomgram**, **test.performance.stlsoft.diagnostics.gram_utils**, **test.performance.stlsoft.memory.auto_buffer**, **test.performance.stlsoft.string.simple_string.compare**, **test.performance.stlsoft.string.simple_string.op_eq**, **test.performance.stlsoft.util.bit_functions**, **test.performance.stlsoft.util.count_digits**, and **test.scratch.winstl.synch.micro_sleep**;
  * **test/performance/platformstl/filesystem/CMakeLists.txt** no longer carries `# SIS:AUTO_GENERATED`. Its `X_CMAKE_CXX_FULLSTANDARD` guard is hand-written, so the generator leaves the file alone. The **platformstl**, **unixstl**, and **winstl** `process` lists drop a trailing blank line;
* documentation and boilerplate:
  * **INSTALL.md** archive examples name **STLSoft-1.11.5**;
  * **Doxyfile** `PROJECT_NUMBER` is **1.11.5**;
* version:
  * **_STLSOFT_VER** is **1.11.5** (**_STLSOFT_VER_1_11_5** = `0x010B05FF`); **test.unit.versions** asserts it. No subproject composite version changed;


## 1.11.4 - 29th October 2026

* additions:
  * **include/stlsoft/conversion/char_conversions.hpp** — `multibyte2wide` and `wide2multibyte` call `stlsoft_C_mbstowcs()` / `stlsoft_C_wcstombs()`, and still stamp the NUL at `[size]`;
  * **include/stlsoft/error/error_desc.hpp** and **include/acestl/shims/access/string/time_value.hpp** — the wide `error_desc` fallback and both wide `invoke_ACE_OS_snprintf()` overloads call `stlsoft_C_mbstowcs()`;
  * **include/stlsoft/iterators/common/string_concatenation_flags.hpp** — `stlsoft::string_concatenation_flags` gained `None` (`0x0000`);
  * **include/stlsoft/shims/access/string/std/exception.hpp** and **include/stlsoft/shims/access/string/std/type_info.hpp** — the wide shims call `stlsoft_C_mbstowcs()`. The private `mbstowcs_()` and `mbstowcs_len()` helpers are gone;
  * **include/stlsoft/string/encoding/mbstowcs.h** and **include/stlsoft/string/encoding/wcstombs.h** — `stlsoft_C_mbstowcs()` / `stlsoft_C_wcstombs()` take a destination capacity and a source limit, hide `mbstowcs_s()` / `wcstombs_s()`, and return a count that excludes the NUL. A null destination is the length probe;
  * **include/stlsoft/util/exception_string_creator.hpp** — `wide_to_multibyte_or_throw_()` calls `stlsoft_C_wcstombs()`. This is the last call site outside the encoding headers;
  * **include/unixstl/system/system_traits.hpp** and **include/unixstl/system/directory_functions.h** — `system_traits<wchar_t>::get_environment_variable()` and `unixstl_C_get_home_directory_w()` call `stlsoft_C_mbstowcs()` / `stlsoft_C_wcstombs()`. A short home-directory buffer still returns `cchBuffer - 1`;
* refactoring:
  * **include/acestl/shims/access/string/time_value.hpp** — the non-`ACE_USES_WCHAR` wide `invoke_ACE_OS_snprintf()` wrote the `mbstowcs()` result at `&s2[2]`; it now writes at `s2`, matching the wide-ACE overload;
  * **include/rangelib/integral_range.hpp** — `invalid_integral_range_policy::operator()` formats the `std::out_of_range` message with `stlsoft_C_snprintf()`; the 64-bit helpers take the format from `printf_traits<>::decimal_format_a()`. The exception text is unchanged;
* compatibility:
  * Output-iterator `deref_proxy` types declare an explicit copy constructor, so C++11 and C++14 no longer deprecate the implicit one when copy assignment is deleted (`-Wdeprecated-copy` under `-Werror`). Copy assignment stays deleted. **include/stlsoft/iterator/associative_eraser_iterator.hpp**, **include/stlsoft/iterator/eraser_iterator.hpp**, **include/stlsoft/iterator/FILE_iterator.hpp** (the constructor is present in every dialect; it had been guarded on C++11), **include/stlsoft/iterator/push_insert_iterator.hpp**, **include/stlsoft/iterator/string_insert_iterator.hpp**, **include/stlsoft/iterators/c_str_inserter.hpp**, **include/stlsoft/iterators/cstring_concatenator_iterator.hpp**, **include/stlsoft/iterators/null_output_iterator.hpp**, **include/stlsoft/iterators/ostream_iterator.hpp**, **include/stlsoft/iterators/string_concatenator_iterator.hpp**, and **include/stlsoft/iterators/unary_function_output_iterator_adaptor.hpp**;
  * C functions with no parameters are prototyped as `(void)`: `stlsoft_C_count_functions_get_8bit_table()` in **include/stlsoft/util/bits/count_functions.h**, and `unixstl_C_path_classify_alwaysInvalidChars_X_()` in **include/unixstl/filesystem/path_functions/classify_functions_X_.h**;
* testing:
  * **test.scratch.versions.stdio** colours headings (magenta), names (blue), versions and VER values (green), and macro names (cyan) through **woad** when **`--use-woad`** is set, matching **test.scratch.versions.iostreams**; plain text when **woad** is not opted in;
  * **test.unit.acestl.shims.access.string.time_value** — wide shims `c_str_len_w`, `c_str_data_w`, `c_str_ptr_w`, and `c_str_ptr_null_w` match the locale conversion of the narrow text;
  * **test.unit.rangelib.invalid_integral_range_policy** locks those messages, including the 32-bit and 64-bit extremes, and checks that a non-closing `integral_range` throws the same text. The caught result is recorded before the assertion, so a non-returning policy call is not followed by unreachable code under MSVC (C4702);
  * **test.unit.stlsoft.conversion.char_conversions** — `multibyte2wide` / `wide2multibyte`: ASCII, empty, counted, round-trip, a string longer than the internal buffer, and rejection when the C library rejects the input;
  * **test.unit.stlsoft.error.error_desc** — `error_desc_w` matches `mbstowcs()` of the narrow `strerror()` text on the fallback path; a `_wcserror` / `_wcserror_s` build records a pass;
  * **test.unit.stlsoft.std.exception** — the narrow shims are `exception::what()`; `c_str_data_w`, `c_str_len_w`, `c_str_ptr_w`, and `c_str_ptr_null_w` match the ASCII widening of that message, and an empty `what()` yields an empty wide string and a null `c_str_ptr_null_w`;
  * **test.unit.stlsoft.std.type_info** — the narrow shims are `type_info::name()`; `c_str_data_w`, `c_str_len_w`, `c_str_ptr_w`, and `c_str_ptr_null_w` match the ASCII widening of that name;
  * **test.unit.stlsoft.string.encoding** — ASCII success, length probe, exact fit, counted source, zero capacity, short buffer, "count excludes the NUL", and rejection for `stlsoft_C_mbstowcs()` / `stlsoft_C_wcstombs()`;
  * **test.unit.stlsoft.util.exception_string_creator** — wide `append()` (string, character, counted, and after a narrow prefix) and `create()`;
  * The rejection oracles in **test.unit.stlsoft.conversion.char_conversions** and **test.unit.stlsoft.util.exception_string_creator** call `mbstowcs_s()` / `wcstombs_s()` when `STLSOFT_USING_SAFE_STR_FUNCTIONS` is set;
* build:
  * **batch_compile_check**, **check_unit_test_names.rb**, and **generate_cmakelists.rb** moved from **dev/bin** to **.dev/bin**;
  * **.dev/bin/batch_compile_check** (the human-driven bulk smoke-test script):
    * compiles each header with `-fsyntax-only` (no object files). A failed compilation exits 1 and lists `FAIL: <header> (C|C++, <std>)`. A missing include directory, a missing subproject directory, an unknown compiler, a missing option value, an unrecognised language version, or zero matching headers also exits 1. SIGINT exits 130 and stops jobs still running;
    * `--c-language-version` and `--cxx-language-version` are independent. C accepts 89, 90, 99, 11, 17, 20, and 23 (default 17). C++ accepts 98, 03, 11, 14, 17, 20, and 23 (default 98, 03, 11, 14, 17, and 20; 23 is selectable and is not in the default sweep). A version flag for the language excluded by `-C` or `-C++` is an error;
    * `-j` / `--jobs` compiles up to N headers at once (default 1, a positive integer). Failures stay in the order the compilations were started. With one job the compiler's diagnostics stay on the terminal; with more than one they are kept only for failures;
    * Every compile passes `-Wall -Wextra -pedantic`. `-W` / `--werror` adds `-Werror`;
    * Skip markers are whole `/* STLSOFT:… */` comments, read once per header and matched case-insensitively: `STLSOFT:FILE_DEPRECATED`, `STLSOFT:FILE_EXCEPTED`, `STLSOFT:FILE_NOT_SELF_SUFFICIENT`, and per-standard `STLSOFT:<std>:FILE_DEPRECATED` / `FILE_EXCEPTED`. `STLSOFT:Windows:FILE_EXCEPTED` applies only when not on Windows. `--counts` reports files found and skipped separately from compilation attempts, failures, and per-version skips;
    * Headers are discovered with NUL-delimited `find` and listed in `LC_ALL=C` order. **comstl** and **winstl** are rejected when not on Windows, before any verbose configuration is printed. On Windows, **comstl** and **inetstl** are compiled after `windows.h`, and **winstl** also after `ntsecapi.h`;
  * **.dev/bin/check_unit_test_names.rb** (0.3.0) checks `File:` labels and `XTESTS_START_RUNNER*` names. `--mode` selects both, file, or runner (default both). A `File:` label under **examples** or **test** is the project-relative path. A runner name, for `test/unit` and `test/component` programs named `entry.c` or `entry.cpp`, is that directory with `/` replaced by `.`; `__FILE__` is accepted. `--project-root` / `-R` selects the tree (the default is two levels above the script). Either mismatch count exits 1. The **Check test names** job runs the script once on Ubuntu over **examples** and **test**;
  * **Gemfile.lock** records clasp-ruby **0.23.4**, libclimate-ruby **0.17.4**, recls-ruby **2.13.5**, and xqsr3 **0.39.11**, and adds the **arm64-darwin-25** platform;
* documentation and boilerplate:
  * **INSTALL.md** archive examples name **STLSoft-1.11.4**;
  * `File:` labels under **test** and **examples** use the project-relative path;
  * **Doxyfile** `PROJECT_NUMBER` is **1.11.4**;
  * **README.md** **New in 1.11** lists **stlsoft/string/encoding/mbstowcs** and **stlsoft/string/encoding/wcstombs**;
  * **include/unixstl/unixstl.h** — the `_UNIXSTL_VER_1_8_6*` comments name **1.8.6** (they had said **1.8.8**);
* version:
  * **_STLSOFT_VER** is **1.11.4** (**_STLSOFT_VER_1_11_4** = `0x010B04FF`); **test.unit.versions** asserts it. No subproject composite version changed;


## 1.11.3 - 27th October 2026

* compatibility:
  * Subproject root headers require **STLSoft** 1.11.2 or later: **include/acestl/acestl.hpp**, **include/atlstl/atlstl.hpp**, **include/comstl/comstl.h**, **include/inetstl/inetstl.h**, **include/mfcstl/mfcstl.hpp**, **include/platformstl/platformstl.h**, **include/rangelib/rangelib.hpp**, **include/unixstl/unixstl.h**, **include/winstl/winstl.h**, and **include/wtlstl/wtlstl.hpp**;
* behaviour:
  * **include/stlsoft/string/c_string/strnicmp.h** and **include/stlsoft/string/c_string/strnistrn.h** — ASCII letters fold by 32, independent of the C locale, and every other byte is left unchanged; `wchar_t` units outside 0–127 still use `towupper()`. Non-ASCII bytes are no longer folded by the current locale. The needle's first unit in `stlsoft_C_strnistrn()` / `stlsoft_C_wcsnistrn()` is folded once;
  * **include/stlsoft/string/c_string/strnchr.h** — `memchr()` / `wmemchr()` when the search value is in 0–127; any other value stays on the scalar loop, so a high byte still compares as a promoted `char`;
  * **include/stlsoft/string/c_string/strnstrn.h** — the first unit is found with `memchr()` / `wmemchr()` and the remainder compared with `memcmp()` / `wmemcmp()`;
* build:
  * CMake publishes `HAS_<Pkg>` and `HAS_<PKG>` for a detected Synesis package other than **STLSoft** (a dot in the package name becomes an underscore): **cstring**, **shwild**, and **UNIXem** when found, **xTests** when tests are enabled, and **woad** when opted in. `STLSOFT_HAS_CSTRING` and `STLSOFT_HAS_UNIXEM` are no longer defined. **ACE**, **ATL**, **COM**, and **MFC** keep `STLSOFT_HAS_*`; `STLSOFT_HAS_COM` is defined on Windows so **COMSTL** is reported;
  * **woad** 0.2.0 is opt-in. **`--use-woad`** on **prepare_cmake.sh** sets `USE_WOAD`, `find_package`s **woad**, defines `HAS_woad` / `HAS_WOAD`, and links `woad::woad` into the scratch version programs;
* testing:
  * **test/performance/stlsoft/conversion/integer_to_string/main.cpp** uses one shared schedule of 2 warmups, 1 loop, and 1,000,000 iterations (the previous 4 × 100 × 1,000,000 schedule, repeated in every section, took about ten minutes);
  * **test.performance.stlsoft.string.c_string** times the counted-string functions; the measurements and the choice of `memchr` / ASCII fold are recorded in **strategy/performance/C_STRING.md**;
  * **test.scratch.versions.stdio** and **test.scratch.versions.iostreams** share a layout: compiler lines, a **Subprojects** block, and an **Efferent dependencies** block for whichever of **cstring**, **Diagnosticism**, **shwild**, **UNIXem**, **woad**, and **xTests** is visible (the version string is rendered by **Diagnosticism** when `HAS_Diagnosticism` is set). **versions.iostreams** colours headings (magenta), names (blue), versions and VER values (green), and macro names (cyan) through **woad** when **`--use-woad`** is set, and is plain text otherwise. **versions.format** and **versions.iostreams** report **ACESTL**, **ATLSTL**, **COMSTL**, and **MFCSTL** when those libraries are enabled; **versions.stdio** reports **COMSTL** on Windows. The scratch targets link **xTests**, and **versions.iostreams** / **versions.format** receive the same per-target MFC settings as **test.unit.versions**;
* documentation and boilerplate:
  * **Doxyfile** `PROJECT_NUMBER` is **1.11.3**; **INSTALL.md** archive examples name **STLSoft-1.11.3** and document **`--use-woad`**;
  * File-header fields on the touched headers align to column 13, including the declaration layout of **include/platformstl/filesystem/path.hpp**;


## 1.11.2 - 25th October 2026

* fixes:
  * **stlsoft/memory/auto_buffer.hpp** — on GCC 12+, marked `deallocate_()` `STLSOFT_NOINLINE` and suppressed `-Wfree-nonheap-object` around the external-buffer `delete`, which GCC misattributes to the internal buffer;
  * **stlsoft/string/c_string/strnistrn.h** — `stlsoft_C_strnistrn()` and `stlsoft_C_wcsnistrn()` compared only the first character of each string in the match loop (`*s1` / `*s2` rather than `s1[i]` / `s2[i]`), so a match could be reported for a non-matching needle; the wide form also now uses `towupper()`;
* testing:
  * applies xTests' null-ptr macros;
  * new unit tests (C and C++) for `stlsoft_C_strnchr()`, `stlsoft_C_strnrchr()`, `stlsoft_C_strnstrn()`, `stlsoft_C_strnistrn()`, and `stlsoft_C_strnpbrkn()`, and expanded `strnicmp` tests, now under **test/unit/stlsoft/string/c_string/**;
  * requires **xTests** 0.28 or later;
* documentation and boilerplate:
  * standardised use of alpha/beta/rc nomenclature throughout the repo;
  * GitHub Actions **ACE**, **ATL**, and **MFC** cells still build the whole tree and execute only the programs those libraries add (`test.unit.acestl.*`, `test.unit.mfcstl.*`, `test.unit.versions`, and the scratch version reporters **test.scratch.versions.stdio**, **test.scratch.versions.iostreams**, and **test.scratch.versions.format** when `std::format` is available); examples, component tests, the rest of the scratch suite, and performance tests stay on the lean cell of the same compiler and OS;


## 1.11.1 - 21st October 2026

* Consolidates **1.11.1-alpha1** through **1.11.1-rc10** (20th February 2024 – 20th October 2026);
* additions:
  * **Resizeable Buffer** concept (**CONCEPTS.md**): requirements, models, and the probe-then-fill contract for traits `rb` overloads; `stlsoft::resizeable_buffer_resize` (SFINAE for one-argument `resize`, including a pre-C++11 defaulted fill argument); example **examples/by_concept/resizeable_buffer**; **FAQ.md** Q6;
  * **unixstl** / **winstl** `system_traits` — `get_current_process_path()` (multibyte and wide, optional basename separator out-parameter) and resizeable-buffer overloads; **winstl** `get_module_directory(hModule, rb)`;
  * **unixstl::system_traits<wchar_t>** — `path_str_compare()` / `path_str_n_compare()`, `get_environment_variable()` (raw and `rb`), and `get_home_directory(rb)`; **unixstl_C_get_home_directory_w()** reads `HOME` and converts with `mbstowcs()`;
  * **unixstl::filesystem_traits<wchar_t>** — separator finding and path classification (`is_path_rooted()` / `is_path_absolute()` / `is_path_UNC()`, including Windows drive-letter and UNC forms); path-resolve, current-directory, and directory-enumeration members, together with `load_library()` / `free_library()` / `expand_environment_strings()`, remain declared pending one conversion policy;
  * `platformstl::get_home_directory()` and related functions; on Windows the lookup tries `"USERPROFILE"`, then `"HOMEDRIVE"` and `"HOMEPATH"`;
  * `stlsoft_C_environment_variable_strtoll_m()` / `stlsoft::environment_variable_strtoll()`; renamed `stlsoft_C_environment_variable_exists_a()` to `stlsoft_C_environment_variable_exists_m()` (the `_a` form remains a deprecated forwarder); `platformstl::environment_variable_scope`;
  * `unixstl_C_get_current_process_id()`, `winstl_C_get_current_process_id()`, and `platformstl_C_get_current_process_id()`;
  * **unixstl::filesystem_traits** — `rewind_dir()` (wrapping `rewinddir()`);
  * `platformstl::pid_sequence` / `unixstl::pid_sequence`; `winstl::codepage_sequence`; `winstl_C_printf_debug_string()`; Window write-to-console functions;
  * `platformstl::FILE_stream::write_binary()` (writes every byte, including embedded NULs); `write(void const*, size_t)` deprecated in its favour;
  * `platformstl::basic_file_lines<>` — move semantics, and parsing directly from the memory-mapped view (the full-file heap copy is gone; an embedded NUL is rejected in the parse loop); on the new harness (1000×64 LF), view-based forms are about **10–20×** faster than `fgetc` accumulation and typically comparable to or slightly ahead of `std::getline`;
  * `stlsoft::member_selector_view<>` (alpha, for span-compatibility in **recls**);
  * `stlsoft::doomgram` and `stlsoft::gram_scope`; **stlsoft/diagnostics/gram_utils.hpp** (`stlsoft::gram_to_strip()`);
  * `stlsoft::count_decimal_digits()` (formerly `count_digits()`) and `stlsoft::count_hexadecimal_digits()`; unselected-by-default `count_bits_by_intrinsic()` and `find_highest_bit_by_intrinsic()`, with detection in **stlsoft/api/external/bitfns.h** and **stlsoft/api/internal/bitfns.h** (GCC/Clang builtins preferred over MSVC when both are visible); measurements and the default choice recorded in **strategy/BIT_FUNCTIONS.md** (table for `count_bits()`; scan for `find_highest_bit()`);
  * **unixstl/time/comparison_functions.h** (`unixstl_C_compare_timevals()` / `unixstl::compare()`); `winstl_C_difference_in_microseconds_QPC()` and `winstl_C_absolute_difference_in_microseconds_QPC()`; `winstl::micro_sleep()` uses an active wait for short delays (`0 < delay_us <= 250000`);
  * Stopwatch `pause()` / `unpause()` on `stlsoft::std_chrono_hrc_stopwatch`, **unixstl**, and **winstl**; **unixstl** stopwatch `get_kernel_nanoseconds()` / `get_user_nanoseconds()` / `get_nanoseconds()`; added `stlsoft::std_chrono_hrc_stopwatch`;
  * `stlsoft::integral_traits<>` (**stlsoft/traits/integral_traits.hpp**), including specialisations for integer `true_typedef<>`; `stlsoft::unicode_point_map`;
  * `stlsoft::integer_to_base32_string<>()` and `stlsoft::integer_to_base36_string<>()`; `stlsoft::write_string<>()`; true-typedef stream insertion (`operator <<()`);
  * String API — `basic_simple_string` and `basic_static_string` gained `starts_with()` / `ends_with()` and `contains()`; `basic_simple_string` gained `equal()`; `basic_static_string` gained `substr()`, `front()`, and `back()`, and throws when an operation would exceed internal storage;
  * `stlsoft::auto_buffer<>` — `cbegin()` / `cend()` / `crbegin()` / `crend()`; `resize()` keeps the external allocation so a shrink followed by a regrow can reuse it; memory-function abstraction, with performance improvements across components that use it; `STLSOFT_IS_CONSTANT_EVALUATED()` applied here in particular;
  * `unixstl::glob_sequence` and `unixstl::readdir_sequence` can search for sockets and for devices, and can skip hidden directories and files; `readdir_sequence` no longer uses `basic_static_string`; the Windows `platformstl::readdir_sequence` is now `winstl::readdir_sequence`;
  * `frequency_map` enhancements, including a default specialisation on `frequency_map_traits_unordered` when compiling as C++11 or later;
  * **inetstl/util/uds_helpers.h** — Unix Domain Socket helper functions;
  * `platformstl::isatty()`, `unixstl::isatty()`, and `winstl::isatty()`, with the corresponding `*_C_isatty_fd()` / `*_C_isatty_stm()` functions;
  * Macros `STLSOFT_FALLTHROUGH()` and `STLSOFT_IS_CONSTANT_EVALUATED()`; `printf()` format attributes applied throughout; Clang cccap `STLSOFT_CLANG_VER`, and the shared `STLSOFT_GCC_VER` documented;
  * **ACESTL** — `invoke_ACE_OS_snprintf` implemented in terms of `stlsoft_C_snprintf()`;
  * Command-line handling components — minor improvements, including missing member types on `stlsoft::cmdargs`;
* breaking changes:
  * Renamed the UNIXSTL and WinSTL `module` class to `dl_module`, for prospective compatibility with the C++20 keyword `module`;
* fixes:
  * **unixstl** / **winstl** filesystem and system `rb` overloads follow the gold probe-then-fill pattern: early-out when the probe returns `0` (no resize-then-`&rb[0]` on an empty buffer); resize failure sets `ENOMEM` / `ERROR_OUTOFMEMORY` and is reported for every `resizeable_buffer_resize` failure on those paths, including **winstl** `ensure_dir_end(rb)` and the UnixSTL full-path cwd scratch grow; environment `rb` demand includes the trailing NUL (`cchValue + 1`);
  * **unixstl::filesystem_traits** — `ensure_dir_end(rb)` leaves a lone-NUL `""` unchanged (`n > 1`, matching WinSTL); `remove_dir_end` (C-string and `rb`, A and W) strips all trailing path separators, matching WinSTL; **winstl** `remove_dir_end(rb)` shrinks `size()` to the post-strip length so a later `ensure_dir_end(rb)` cannot write past the NUL;
  * **unixstl** / **winstl** `get_full_path_name_impl` sizes the scratch for a non-NUL-terminated counted slice as `1 + len` (WinSTL quoted-path handling takes this branch);
  * **unixstl::readdir_sequence** — the non-exception `absolutePath` failure path soft-fails with an empty string (parallel to the throw when exceptions are enabled);
  * **unixstl::filesystem_traits** — `class_type` is defined in terms of `char_type` (the wide specialisation previously named the narrow specialisation);
  * `stlsoft::basic_simple_string<>` — `resize()` no longer over-reads when expanding a non-empty string; `assign()` defect fixed; counted construction, `assign`, `append`, `push_back`, and concatenation keep an embedded NUL, including assignment of a single `'\0'`;
  * `stlsoft::basic_string_view` comparison defect fixed; `string_begins_with` compares a `wchar_t` prefix with `char_traits<C>::compare_max`; `char_traits_safe` treats a count of 0 as equal, and orders a null pointer before a live pointer when the count is non-zero;
  * `stlsoft::string_to_integer_range<>()` calls the renamed `try_string_to_integer_4slre_` helper, with further string-to-integer compatibility corrections; `string_insert()` works with stream types that do and do not provide `sentry`;
  * `stlsoft::unused_return_value_monitor<>` copy constructor clears `m_bUsed` on the source object; added `stlsoft::sinteger64` copy constructor;
  * `stlsoft_C_environment_variable_exists_m()` treats an existing empty variable as present when `getenv_s()` reports one;
  * `count_bits()` fixed when `STLSOFT_BIT_COUNT_BY_Kernighan` is defined;
  * `unixstl::path_squeeze<>()` / `winstl::path_squeeze<>()` defects; compile defect in `winstl::basic_path<>`; defect in `winstl::basic_reg_key<>`; `winstl::codepage_sequence::data()` returns `m_cpids.data()`; `winstl_C_printf_debug_string()` compares the buffer length as a signed `int`; **winstl::netapi_allocator** passes a `DWORD` byte count to `NetApiBufferAllocate`;
  * `STLSOFT_MESSAGE_ASSERT()` definition fixed for Clang; default definition of `STLSOFT_FALLTHROUGH()` fixed; minor defects in language-version detection corrected;
  * Allocators reject element counts above `max_size()` before `n * sizeof(T)`; `pid_sequence` avoids a `size() - 1` underflow when eliding PIDs;
  * **stlsoft/api/external/string.h** — case-insensitive aliases (`STLSOFT_API_EXTERNAL_string_stricmp` and kin) for Clang as well as GCC, and for macOS; **stlsoft/std/cstring.hpp** suppresses CRT deprecation around the `strcpy`, `strcat`, and `strdup` wrappers;
  * **execute_performance_tests.sh** preserves the child exit code across optional `expand` piping;
  * `dl_call<>()` fixes and enhancements (UNIXSTL and WinSTL); minor fix to `basic_static_string`; minor fix to **example.platformstl.filesystem.readdir_sequence**; further defect fixes in the new `auto_buffer` behaviour; warning suppressions (including `basic_simple_string` and `winstl::readonly_memory_mapped_file`);
* compatibility:
  * Language coverage across C90, C99, C11, C17, and C23, and across C++98, C++11, C++14, C++17, C++20, and C++23, including `constexpr` application and C90 corrections; GCC 11 (`__builtin_is_constant_evaluated` when the dialect is not C++20) and GCC 14;
  * Visual C++, from a partial restoration of v10 through current toolsets (`_MSC_VER` 1941–1944 and 18.x in **stlsoft.h**), including MSVC `/MT` and pre-VS-2022; Clang cccap uses `long long` for 64-bit sized types so they stay distinct from `long` on Linux LP64;
  * MinGW and MinGW-w64, including omitted byte-comparers in **winstl/util/struct_comparers.hpp** (`NETWORK_APP_INSTANCE_EA`, `POWER_LIMIT_VALUE`, `SHUFFLE_FILE_DATA`) and compatibility in **winstl/internal/windows_version_.h** and **winstl/system/console_functions.h**; Windows ARM64; Windows 10/11 operating-system detection; **UNIXem**;
  * **InetSTL** on macOS and Linux (including **test.component.inetstl.util.uds_helpers**); architecture discrimination in **InetSTL**, **UNIXSTL**, and **WinSTL** canonicalised; substantial refactoring of `winstl::filesystem_traits<>`;
  * On Windows GNU (**MinGW**), CMake static-links **libgcc** and **libstdc++** into test and example programs so the images load when the runner **PATH** does not match the build toolchain;
* testing:
  * Unit tests extended for string comparison (`strnicmp`, `c_string_traits`, `char_traits` / `char_traits_safe`, `strcmp` / `strncmp`, BSTR, `string_begins_with`, and compare edges on `simple_string`, `static_string`, `string_view`, and `string_slice`), bit functions (including intrinsic helpers), the nine allocator suites (round-trip sizes, `max_size()`, and `std::list` / `std::vector` use; `null_allocator` throws `out_of_memory_exception`), integral traits and limits, doomgram and gram scope, decimal and hexadecimal digit counting, **unixstl** path and wide filesystem-traits classification, wide `path_str_compare`, `resizeable_buffer_resize`, and `ensure_dir_end` / `remove_dir_end`;
  * Component tests added or extended for environment-variable existence and `strtoll`, home directory and environment `rb` overloads, process paths (**unixstl** and **winstl**), filesystem path `rb` overloads, `open_dir()` / `read_dir()` / `rewind_dir()` / `close_dir()`, **winstl** `get_module_directory(rb)`, `platformstl::file_lines` (LF, CR, and CRLF, including an empty line, and rejection of an embedded NUL), **winstl** directory functions, and **ACESTL** `ACE_String_Base` / `ACE_Time_Value` string-access shims;
  * Performance suites for bit functions, `file_lines` (against `fgetc` and `std::getline`), digit counting, doomgram, gram utils, and `frequency_map`; scratch programs include `rewind_dir`, `micro_sleep`, and **test.scratch.versions.format** (library versions via `std::format`, built only for toolchains that provide it — MSVC 19.29+, GCC 13+, Clang 17+, AppleClang 16+, C++20 or later — and a stub when `__cpp_lib_format` is absent);
  * Example **examples/by_project/unixstl/filesystem/rewind_dir**; previously unreleased example and test programs brought into the repository, including C-API suites; every unit and component assertion uses the **xTests** Terse API; empty placeholder cases removed; C-language test and example programs use the **subject.C** form;
  * Leaf directories under **test/component**, **test/unit**, **test/scratch**, and **test/performance** renamed from `test.<kind>.…` to the subject name (executable names stay `test.<kind>.*`); performance programs nested by sub-project and area;
* documentation and boilerplate:
  * Documentation set modernised — **README.md** (components, CI badge on **ci.yml**), **FAQ.md**, **INSTALL.md**, **EXAMPLES.md**, **KNOWN_ISSUES.md**, **TODO.md** (1.11 / 1.12 roadmap), **HOW_YOU_CAN_HELP.md**, and **AUTHORS.md**; **CHANGES.txt** converted to **CHANGES.md** and **HISTORY.md** removed once subsumed; Doxygen generation via **generate_doxygen.sh**, **Doxyfile**, and **doc/mainpage.md** (HTML under **_build/doxygen/html**); resizeable-buffer helper comments enriched; `\pre` comments normalised to bare boolean expressions, preferring `nullptr`;
  * Repository drop-ins aligned with **misc-dev-scripts** **0.6.0** (editor settings, Git attributes, **.sis/project_name.txt**, and a sorted union **.gitignore**); **.gitattributes** Linguist policy classifies public C headers and sources as C, C++ as C++, and `*.cmake` as CMake, and excludes helper scripts, IDE files, **CMakeLists.txt**, and **makefile** from the language bar; repeated per-release boilerplate, include-order canonicalisation, and layout tidying across the alpha/beta/rc line, including the boilerplate-only **1.10.12** release, are absorbed here;
  * CMake minimum **3.20**, with **BUILD_TESTING**, tree headers preferred over an installed **STLSoft** (`NO_SYSTEM_FROM_IMPORTED`), **CMP0177** on CMake 3.31 or later, and optional **shwild** / **ACE** / **ATL** / **MFC** discovery (`--no-shwild` / `CMAKE_NO_SHWILD`, `--no-ace`, **cmake/FindACE.cmake**, **cmake/FindATL.cmake**, `stlsoft_prepare_mfc_target`); depends on **xTests** 0.24+;
  * Helper scripts rewritten to the common Synesis layout (`cmake --build`, coloured output, **.sis/project_name.txt** in status messages): **prepare_cmake.sh** (including `--build-shared-libs`, `--stlsoft-root-dir`, `SIS_CMAKE_GENERATOR`, and `SIS_CMAKE_MINGW`, with every `-D` passed on all generator paths), **build_cmake.sh**, **clean_cmake.sh**, **ctest_cmake.sh**, **remove_cmake_artefacts.sh** (no longer removes **docs** or **Doxyfile**), **run_all_unit_tests.sh** / **.cmd** (unit programs only; honours `XTESTS_VERBOSITY` and `TEST_VERBOSITY`), **run_all_component_tests.sh** / **.cmd**, **run_all_performance_tests.sh** / **.cmd** (`--gap-groups`), **run_all_automated_tests.sh** / **.cmd**, **run_all_examples.sh** (`--skip-interactive` via **.github/ci_skip_interactive_examples.txt**, and `SIS_EXAMPLE_SMOKE=1`), **run_all_scratch_tests.sh** / **.cmd**, and **execute_performance_tests.sh**; **dev/bin/batch_compile_check** accepts `--counts`;
  * GitHub Actions **ci.yml** and **ci-cell.yml** on macOS, Linux, and Windows (**clang**, **gcc**, **MinGW**, **Visual C++**), with install-smoke, concurrency cancel-in-progress, component tests, a performance job (`SIS_PERFTESTS_GROUPGAPS=1`), and dedicated **ACE**, **ATL**, and **MFC** cells (the default MSVC cell does not require MFC); after an artifact download, non-Windows cells restore execute bits on test and example binaries and do not treat CMake artefacts as programs; a cell fails when it discovers zero unit tests;
* version:
  * **comstl** — **1.10.4** (**_COMSTL_VER_1_10_4**);
  * **inetstl** — **1.5.0** (**_INETSTL_VER_1_5_0**);
  * **platformstl** — **1.10.0** (**_PLATFORMSTL_VER_1_10_0**);
  * **unixstl** — **1.8.6** (**_UNIXSTL_VER_1_8_6**);
  * **winstl** — **1.13.0** (**_WINSTL_VER_1_13_0**);


## 1.11.1-rc10 - 20th October 2026

* additions:
  * Added **CONCEPTS.md** — documents the **Resizeable Buffer** concept (requirements, models / non-models, probe-then-fill gold contract for traits `rb` overloads);
  * Added example **examples/by_concept/resizeable_buffer** — probe-then-fill into `auto_buffer` / `vector` via `platformstl` traits `rb` overloads and `resizeable_buffer_resize`;
  * **winstl::system_traits** — added `get_module_directory(hModule, rb)` (A+W), gold probe-then-fill companion to the raw overload and to `get_module_filename(rb)`;
* fixes:
  * **unixstl::system_traits** — `get_home_directory(rb)` and `get_environment_variable(rb)` follow the gold pattern (early-out on probe `0`, conditional resize, `ENOMEM` on failure); environment `rb` demand includes the trailing NUL (`cchValue + 1`);
  * **unixstl** / **winstl** `filesystem_traits` — `get_full_path_name` / `get_short_path_name` / `get_current_directory` `rb` overloads no longer resize-then-`&rb[0]` on an empty buffer when the probe returns `0`; resize failure sets `ENOMEM` / `ERROR_OUTOFMEMORY`;
  * **unixstl::filesystem_traits** — `ensure_dir_end(rb)` leaves a lone-NUL `""` unchanged (`n > 1`, matching WinSTL and the C-string overload);
  * **winstl::filesystem_traits** — `remove_dir_end(rb)` shrinks `size()` to the post-strip length so a later `ensure_dir_end(rb)` cannot write past the NUL;
  * **unixstl::filesystem_traits** — `remove_dir_end` (C-string and `rb`, A+W) now strips **all** trailing path separators, matching WinSTL (was strip-one);
  * **unixstl** / **winstl** `filesystem_traits` — every `resizeable_buffer_resize` failure on the `rb` / scratch paths above reports last-error (including WinSTL `ensure_dir_end(rb)` and the UnixSTL full-path cwd scratch grow);
  * **unixstl::readdir_sequence** — non-exception `absolutePath` failure path no longer contains a broken `\'0'` write; soft-fails with an empty string (parallel to the throw when exceptions are enabled);
  * **unixstl** / **winstl** `filesystem_traits` — `get_full_path_name_impl` scratch for a non-NUL-terminated counted slice is sized `1 + len` (was `1 + (len - 1)`), so writing the trailing NUL is in-bounds; WinSTL quoted-path handling takes this branch;
  * **stlsoft::resizeable_buffer_resize** — invoke `rb.resize(newSize)` directly (with SFINAE detection of one-argument `bool` / `ss_bool_t` `resize`) so pre-C++11-style `resize(size, value = value())` models work; VC6 path adds a two-argument `void` member-pointer overload;
* docs:
  * Enriched Doxygen on **stlsoft/util/resizeable_buffer_helpers.hpp** (`resizeable_buffer_resize` parameters, return values, failure policy, caller OOM duty);
  * **FAQ.md** — Q6 on the Resizeable Buffer concept;
  * **EXAMPLES.md** — catalogues **by_concept/resizeable_buffer**;
* testing:
  * Component tests for unixstl `system_traits` home / environment `rb` overloads;
  * Component tests for unixstl / winstl filesystem path `rb` overloads;
  * Unit tests for unixstl / winstl `ensure_dir_end` / `remove_dir_end` (including size / round-trip, failing-resize OOM reporting, and unixstl strip-all trailing separators);
  * Unit tests for `stlsoft::resizeable_buffer_resize` (including a stub with defaulted fill-argument `resize`, G5);
  * Unit tests for **winstl** `get_module_directory(rb)` (`auto_buffer` / `vector`, invalid handle, grow-from-empty, pre-sized buffer);
  * Added scratch program **test.scratch.versions.format** (**test/scratch/versions/versions.format**), reporting library versions via `std::format`; built only for toolchains known to provide `std::format` (MSVC 19.29+, GCC 13+, Clang 17+, AppleClang 16+, with C++20 or later), and degrades to a stub when `__cpp_lib_format` is absent;
  * **test.unit.versions** — aligned with **1.11.1-rc10** (**_STLSOFT_VER_1_11_1_RC10**);
* version:
  * **STLSoft** — **1.11.1-rc10** (**_STLSOFT_VER_1_11_1_RC10**);


## 1.11.1-rc9 - 18th October 2026

* additions:
  * Added `unixstl::system_traits<>::get_current_process_path()` and `winstl::system_traits<>::get_current_process_path()` (multibyte and wide), obtaining the current process image path with an optional basename path-separator out-parameter;
  * Added `T_resizeableBuffer` overloads of `get_current_process_path()` on **unixstl** / **winstl** `system_traits` (query → `stlsoft::resizeable_buffer_resize()` → fill; `ppFile` only after the final fill; resize failure sets `ENOMEM` / `ERROR_OUTOFMEMORY` and leaves the buffer unchanged);
  * **unixstl::filesystem_traits<wchar_t>** — implemented `find_last_path_name_separator()` / `find_next_path_name_separator()` and `is_path_rooted()` / `is_path_absolute()` / `is_path_UNC()` (NUL-terminated and counted), including Windows drive-letter and UNC classification;
  * **unixstl::filesystem_traits<wchar_t>** — path-resolve, current-directory, and directory-enumeration members remain declared, pending one conversion policy for that group;
  * **unixstl_C_get_home_directory_w()** (**unixstl/system/directory_functions.h**) — reads `HOME` via `getenv()` and converts with `mbstowcs()` (locale multibyte encoding); a short buffer keeps a NUL in the last slot and returns `cchBuffer - 1`, matching the narrow copy;
  * **unixstl::system_traits<wchar_t>** — implemented `path_str_compare()` and `path_str_n_compare()` (on Windows, case-folded with `towupper()` and treating `/` and `\` as equivalent);
  * **unixstl::system_traits<wchar_t>** — implemented `get_environment_variable()` (raw and resizeable-buffer) by converting the name with `wcstombs()`, reading it with `getenv()`, and converting the value with `mbstowcs()`; implemented the resizeable-buffer overload of `get_home_directory()`;
  * **unixstl::system_traits<wchar_t>** — `load_library()` and `free_library()` stay declared together pending one conversion policy (`free_library()` no longer calls `dlclose()` alone); `expand_environment_strings()` remains declared;
* testing:
  * Component tests **test/component/unixstl/system/process_paths** (multibyte; multi-OS raw path oracle; resizeable-buffer overloads for `auto_buffer` / `vector`, `ppFile`, and resize-failure) and **test/component/winstl/system/process_paths** (multibyte and wide; `GetModuleFileName` oracle; same resizeable-buffer coverage);
  * Unit tests **test.unit.unixstl.filesystem.filesystem_traits** cover wide separator finding and path classification, and agreement with the narrow specialisation;
  * Unit tests **test.unit.unixstl.system.system_traits** cover wide `path_str_compare()` and `path_str_n_compare()`;
  * Component tests **test.component.unixstl.system.system_traits** cover wide `get_home_directory()` and `get_environment_variable()` (probe, fixed buffer, and `std::vector` resizeable overload) via `platformstl::environment_variable_scope`;
  * Resizeable-buffer cases shared with the resizeable-buffer line (`ensure_dir_end()` / `remove_dir_end()`, and the narrow resizeable `get_home_directory()` / `get_environment_variable()` overloads) remain empty pending that merge;
  * **test.unit.versions** — aligned with **1.11.1-rc9** (**_STLSOFT_VER_1_11_1_RC9**);
* docs:
  * Normalised Doxygen `\pre` comments to bare boolean expressions (no outer parentheses; no trailing `;` / `.`);
  * Prefer `nullptr` over `NULL` / prose in `\pre` text; optional-buffer forms use zero-length check first (`0 == n || nullptr != s`);
  * Converted expressible prose preconditions (e.g. `!empty()`, `n <= size()`, `nullptr != p`) where applicable; retained soft COM / prior-init / exception-gated contracts as prose;
* version:
  * **test.unit.versions** — aligned with **1.11.1-rc9** (**_STLSOFT_VER_1_11_1_RC9**);
  * **comstl** — **1.10.4** (**_COMSTL_VER_1_10_4**), with **STLSoft 1.11.1-rc9**;
  * **inetstl** — **1.5.0-alpha4** (**_INETSTL_VER_1_5_0_A04**), with **STLSoft 1.11.1-rc9**;
  * **platformstl** — **1.10.0-beta3** (**_PLATFORMSTL_VER_1_10_0_B03**), with **STLSoft 1.11.1-rc9**;
  * **unixstl** — **1.8.6-beta8** (**_UNIXSTL_VER_1_8_6_B08**), with **STLSoft 1.11.1-rc9**;
  * **winstl** — **1.13.0-beta5** (**_WINSTL_VER_1_13_0_B05**), with **STLSoft 1.11.1-rc9**;


## 1.11.1-rc8 - 10th October 2026

* additions:
  * Added `stlsoft_C_environment_variable_strtoll_m()` and `stlsoft::environment_variable_strtoll()`, with UNIX `getenv()` / `strtoll()` and Windows `getenv_s()` / `STLSOFT_C_AUTO_BUFFER` support; added component tests;
  * Added `unixstl_C_get_current_process_id()` (**unixstl/process/functions.h**, new), `winstl_C_get_current_process_id()` (**winstl/process/functions.h**), and `platformstl_C_get_current_process_id()` (**platformstl/process/functions.h**, new), in terms of `getpid()` / `_getpid()`;
  * **unixstl::filesystem_traits** — added `rewind_dir()` (wrapping `rewinddir()`) to complement `open_dir()`, `read_dir()`, and `close_dir()`, so that a directory search may be restarted from its first entry without closing and reopening the handle;
* fixes:
  * Fixed `stlsoft_C_environment_variable_exists_m()` when `getenv_s()` reports an existing empty variable; added component tests for `stlsoft::environment_variable_exists()`;
  * **unixstl::filesystem_traits** — `class_type` is now defined in terms of `char_type` (the wide-character specialisation previously named the narrow specialisation);
  * **unixstl** / **winstl** `system_traits` and `filesystem_traits` — canonicalised the conditional-compilation guards (no behavioural change);
* testing:
  * Component tests for `unixstl::filesystem_traits` (**test/component/unixstl/filesystem/filesystem_traits/opendir**) cover `open_dir()`, `read_dir()`, `rewind_dir()` (before any read, after a partial read, after exhaustion, on an empty directory, and repeatedly), and `close_dir()`;
  * Scratch test **test/scratch/unixstl/filesystem/rewind_dir** — exercises `rewind_dir()` over a directory given on the command-line;
  * Example **examples/by_project/unixstl/filesystem/rewind_dir** — enumerates a directory in two passes (count, then collect), using `rewind_dir()` between them;
  * **test.unit.versions** — aligned with **1.11.1-rc8** (**_STLSOFT_VER_1_11_1_RC8**);
* version:
  * **unixstl** — **1.8.6-beta7** (**_UNIXSTL_VER_1_8_6_B07**), with **STLSoft 1.11.1-rc8**;
  * **winstl** — **1.13.0-beta4** (**_WINSTL_VER_1_13_0_B04**), with **STLSoft 1.11.1-rc8**;
  * **inetstl** — **1.5.0-alpha3** (**_INETSTL_VER_1_5_0_A03**), with **STLSoft 1.11.1-rc8**;
* boilerplate:
  * Added **run_all_component_tests.sh** / **.cmd**, **run_all_performance_tests.sh** / **.cmd** (with `--gap-groups`), and **run_all_automated_tests.sh** / **.cmd** (unit then component; `--unit-only` / `--component-only`);
  * Added **generate_doxygen.sh**, **Doxyfile**, and **doc/mainpage.md** — HTML API documentation generated from the public headers into **_build/doxygen/html**;
  * **remove_cmake_artefacts.sh** — no longer removes **docs** or **Doxyfile**; iterates arrays safely;
  * **batch_compile_check**, **execute_performance_tests.sh** — quote the `$(dirname ...)` directory resolution;
  * Scripts — **build_cmake.sh**, **clean_cmake.sh**, **ctest_cmake.sh**, **prepare_cmake.sh**, **remove_cmake_artefacts.sh**, **run_all_examples.sh**, and **run_all_scratch_tests.sh** rewritten to the common Synesis helper-script layout: builds go through `cmake --build` (with `--config` selected from `SIS_CMAKE_CONFIG` for multi-config generators) rather than `make` / `mingw32-make`; coloured output (`-A` / `--always-use-colours`, `SIS_CMAKE_ALWAYS_USE_COLOURS`, `NO_COLOR`); quoted paths and arguments; `.sis/project_name.txt` used in all status messages;
  * **prepare_cmake.sh** — added `--build-shared-libs` and `-s` / `--stlsoft-root-dir`; honours `SIS_CMAKE_GENERATOR` and `SIS_CMAKE_MINGW`; every `-D` option is passed on all generator paths;
  * **run_all_unit_tests.sh** / **.cmd** — now run unit-test programs only (`--unit-only` accepted for compatibility; `--component-only` removed);
  * **run_all_examples.sh** — retains `--skip-interactive` (**.github/ci_skip_interactive_examples.txt**, which prevents headless CI hanging on GUI examples) and its discovery of every executable under the **examples** tree, and now exports `SIS_EXAMPLE_SMOKE=1`; **run_all_scratch_tests.sh** / **.cmd** — removed `--verbosity`;
  * **.gitattributes** — Linguist language-bar policy: public C headers and sources are classified as C, C++ headers and sources as C++, and `*.cmake` as CMake; helper scripts, IDE project files, **CMakeLists.txt**, and **makefile** are excluded from the advertised language mix (`-linguist-detectable`);
  * CI — **ci-cell.yml** runs component tests via **run_all_component_tests.sh**;
  * **INSTALL.md** — documented **run_all_component_tests.sh**, **run_all_automated_tests.sh**, and **generate_doxygen.sh**; corrected the unit-test discovery patterns;


## 1.11.1-rc7 - 30th September 2026

* **simple_string** — counted construction, `assign`, `append`, `push_back`, and concatenation keep an embedded NUL, including assignment of a single `'\0'`;
* **string_begins_with** — a `wchar_t` prefix compares with `char_traits<C>::compare_max` (`wcsncmp`);
* **char_traits_safe** — a count of 0 compares equal; a non-zero count orders a null pointer before a live pointer;
* **platformstl::FILE_stream** — added `write_binary()` (writes every byte, including embedded NULs) and deprecated `write(void const*, size_t)` in its favour;
* `platformstl::basic_file_lines<>` — parse directly from the memory-mapped base (dropped the full-file `m_contents` heap copy); fold the binary/NUL reject into the parse loop; C++11+ `emplace_back`; floor line-reservation at 128;
* Approximate measured gains for `platformstl::basic_file_lines<>` on the new harness (1000×64 LF): view-based forms (~`stlsoft::string_view` / `std::string_view`) about **10–20×** faster than `fgetc` line accumulation and typically **comparable to or slightly ahead of** `std::getline` (~1.2× on MinGW CI); owning-string forms remain competitive with `std::getline` while avoiding the extra full-file copy;
* Renamed `stlsoft_C_environment_variable_exists_a()` to `stlsoft_C_environment_variable_exists_m()`; the `_a` form remains as a deprecated forwarder;
* Added `count_bits_by_intrinsic()` and `find_highest_bit_by_intrinsic()` (unselected by default; `count_bits()` keeps the 8-bit table; `find_highest_bit()` keeps the scan);
* Added **stlsoft/api/external/bitfns.h** and **stlsoft/api/internal/bitfns.h** — detection and adaptations for `popcount` / `clz` / `_BitScanReverse` intrinsics (GCC/Clang builtins preferred over MSVC when both are visible);
* Clang cccap — `STLSOFT_CLANG_VER`; documented shared `STLSOFT_GCC_VER` (also noted in GCC cccap);
* Fixed `count_bits()` overloads when `STLSOFT_BIT_COUNT_BY_Kernighan` is defined;
* Strategy note **strategy/BIT_FUNCTIONS.md** — measurements and default choice (table for `count_bits()`; keep intrinsics unselected pending cross-toolchain evidence);
* **winstl::netapi_allocator** — pass a `DWORD` byte count to `NetApiBufferAllocate`; the unit test links **netapi32**;
* **stlsoft/std/cstring.hpp** — suppress CRT deprecation around the `strcpy`, `strcat`, and `strdup` wrappers;
* **winstl** — **1.13.0-beta3** (**_WINSTL_VER_1_13_0_B03**), with **STLSoft 1.11.1-rc7**;
* CMake — Windows GNU (**MinGW**) test/example programs static-link **libgcc** / **libstdc++** so PE images load when runner **PATH** does not match the build toolchain;
* CI — performance job exports **SIS_PERFTESTS_GROUPGAPS=1**;
* **execute_performance_tests.sh** — capture the child exit code after optional `expand` piping (was overwriting a failed status with `$?` from the success branch);
* Test tree — leaf directories under **test/component**, **test/unit**, **test/scratch**, and **test/performance** renamed from `test.<kind>.…` to the subject name (for example **glob_sequence**); executable names stay `test.<kind>.*`;
* **test/performance** — programs nested by sub-project and area (**platformstl/diagnostics**, **platformstl/filesystem**, **stlsoft/containers**, **stlsoft/conversion**, **stlsoft/diagnostics**, **stlsoft/memory**, **stlsoft/string**, **stlsoft/util**);
* String-comparison units — `strnicmp` (C and C++), `c_string_traits`, `char_traits` / `char_traits_safe`, `strcmp` / `strncmp`, BSTR compare, `string_begins_with`, `special_string_instance::equal`, and compare edges on `simple_string`, `static_string`, `string_view`, and `string_slice`;
* Component tests for `stlsoft::environment_variable_exists()` (**test/component/stlsoft/system/environment_variable_exists**), including `std::string` / `simple_string` shims and UNIX empty-value behaviour;
* Component tests for `platformstl::file_lines` (**test/component/platformstl/filesystem/file_lines**) cover LF, CR, and CRLF splits, including an empty line, and reject an embedded NUL;
* Unit tests for intrinsic popcount / highest-bit helpers; broader width coverage for bit-function overloads;
* Performance suite **test/performance/stlsoft/util/bit_functions** (density patterns, intrinsic rows, median / ns-per-call reporting);
* Performance suite **test/performance/platformstl/filesystem/file_lines** — comparative harness vs `fgetc` / `std::getline` (LF / CRLF / CR; mid-size and small-file shapes; C++11+);
* Unit tests — removed empty placeholder cases; filled the nine allocator suites (**comstl::task_allocator**, **mfcstl::afx_allocator**, **malloc_allocator**, **new_allocator**, **null_allocator**, and WinSTL **global_allocator**, **netapi_allocator**, **processheap_allocator**, and **shell_allocator**) with round-trip sizes, `max_size()`, and `std::list` / `std::vector` use (`null_allocator` throws `out_of_memory_exception`);
* **test.unit.versions** — aligned with **1.11.1-rc7** (**_STLSOFT_VER_1_11_1_RC7**) and **WinSTL 1.13.0-beta3** (**_WINSTL_VER_1_13_0_B03**);


## 1.11.1-rc6 - 21st September 2026

* CMake/CI — optional **ACE** discovery (**cmake/FindACE.cmake**, **NO_ACE** / **prepare_cmake.sh --no-ace**); dedicated **cell-ace** job (**with-ace**);
* CI — exercise **ATLSTL** on Windows via **with-atl** cell (**cmake/FindATL.cmake**);
* CI — exercise **MFCSTL** on Windows via **with-mfc** cell (**stlsoft_prepare_mfc_target**);
* CI — restore executable bits after artifact download; fail when zero unit tests discovered; do not chmod/run CMake artefacts as examples;
* CMake — prefer tree headers over installed **STLSoft** (`NO_SYSTEM_FROM_IMPORTED`); set **CMP0177** on CMake ≥ 3.31;
* **ACESTL** — `invoke_ACE_OS_snprintf` implemented in terms of `stlsoft_C_snprintf()`; unit tests for **ACE_String_Base** / **ACE_Time_Value** string-access shims;
* **TODO.md** — restructured **1.11** / **1.12** roadmap; marked ACE/ATL/MFC CI and terse-API items complete;
* Scripts — **.sis/project_name.txt**; colourised **run_all_***.sh / **execute_performance_tests.sh**; new **ctest_cmake.sh**; MSYS auto-MinGW in **prepare_cmake.sh**;
* Applied **misc-dev-scripts** **0.6.0** editor/Git/`.sis` drop-in templates on **boilerplate**;
* Restored historical **.gitignore** patterns as a sorted union with **misc-dev-scripts** gold section layout;
* **INSTALL.md** / **README.md** — **ACE** / **ACESTL** discovery notes;
* **test.unit.versions** — aligned with **1.11.1-rc6** (**_STLSOFT_VER_1_11_1_RC6**);
* All unit/component test assertions use **xTests** Terse API;
* Renamed C-language test/example programs to **subject.C** form (e.g. **test.unit.comstl.string.BSTR_functions.C**);
* Fixed `stlsoft::unused_return_value_monitor<>` copy constructor — clear `m_bUsed` on the source object (was incorrectly using pointer dereference);
* fix: MinGW compatibility;
* fix: C90 compatibility;
* Fixed `stlsoft::string_to_integer_range<>()` — call renamed `try_string_to_integer_4slre_` helper;
* Added `stlsoft::sinteger64` copy constructor;
* **stlsoft/api/external/string.h** — case-insensitive aliases (`STLSOFT_API_EXTERNAL_string_stricmp` and kin) for Clang as well as GCC, and for macOS (`__APPLE__`); added **test.unit.stlsoft.api.external.string**;


## 1.11.1-rc5 - 4th August 2026

* Fixed `stlsoft::basic_simple_string<>#resize()` — expanding a non-empty string no longer over-reads the source buffer (MinGW unit-test segfault in **test.unit.stlsoft.string.simple_string**);
* Converted **CHANGES.txt** to **CHANGES.md** and removed **HISTORY.md**;
* Project documentation modernisation — **README.md**, **FAQ.md**, **INSTALL.md**, **EXAMPLES.md**, **KNOWN_ISSUES.md**, **TODO.md**, **HOW_YOU_CAN_HELP.md**, **AUTHORS.md**; repository URLs **STLSoft-1.11** → **STLSoft**;
* **EXAMPLES.md** — replaced “T.B.C.” placeholders with concrete summaries;
* **README.md** — fleshed out Components (sub-projects / libraries); CI badge targets **ci.yml**; badge set standardised;
* CI (**ci.yml**) — concurrency cancel-in-progress; branch triggers include **dev** / **rc*** / **update**; matrix cell order;
* CMake — minimum version **3.20**; **BUILD_TESTING** option; project homepage URL; patch/revision version regex;
* Project boilerplate — **.gitattributes**, **.vimrc**, **.vscode/settings.json**;
* **test.unit.versions** — aligned with **1.11.1-rc5** (**_STLSOFT_VER_1_11_1_RC5**);
* All unit/component test assertions use xTests Terse API;


## 1.11.1-rc4 - 29th July 2026

* Added GitHub Actions CI (**.github/workflows/ci.yml**) on macOS, Linux, and Windows with **clang**, **gcc**, **MinGW**, and **Visual C++** (**cl**);
* CI jobs: six independent **ci-cell.yml** reusable workflows (build + parallel run sub-jobs per compiler/OS) plus **install-smoke**;
* MSVC CI disables **find_package(MFC)** (**CMAKE_DISABLE_FIND_PACKAGE_MFC**) — GHA has MFC headers but not **_AFXDLL** / **/MD** linkage for mfcstl tests;
* Visual C++ 18.x recognition in **stlsoft.h** (for current MSVC toolsets on **windows-latest**);
* Fixed **winstl::codepage_sequence::data()** — now returns **m_cpids.data()** (was missing **return**);
* Fixed **winstl_C_printf_debug_string()** — compare buffer length via **STLSOFT_C_CAST(int, STLSOFT_NUM_ELEMENTS(msg))** (signed/unsigned comparison with **/WX**);
* Clang cccap: 64-bit sized types use **`long long`** (not **`__INT64_TYPE__`**) so they stay distinct from **`long`** on Linux LP64 — fixes redefinition of overloads guarded by **STLSOFT_CF_LONG_DISTINCT_INT_TYPE** (e.g. **try_parse_to**);
* Allocators: reject element counts above **max_size()** before **`n * sizeof(T)`** (fixes GCC **`-Werror=alloc-size-larger-than=`**); **pid_sequence** avoids **`size() - 1`** underflow when eliding PIDs;
* **test.unit.versions** — aligned with **1.11.1-rc4** (**_STLSOFT_VER_1_11_1_RC4**);
* MinGW compatibility in **winstl/util/struct_comparers.hpp** — omit **NETWORK_APP_INSTANCE_EA**, **POWER_LIMIT_VALUE**, **SHUFFLE_FILE_DATA** byte comparers when **STLSOFT_MINGW** is defined;
* Test/example runner scripts — **--unit-only** / **--component-only** on **run_all_unit_tests.sh**; new **run_all_examples.sh** / **.cmd**; **run_all_unit_tests.cmd**, **run_all_scratch_tests.cmd**, and **execute_performance_tests.cmd** aligned with shell counterparts;
* code generation scripts;


## 1.11.1-rc3 - 23rd August 2025

* Added `platformstl::pid_sequence` / `unixstl::pid_sequence`;
* Added `winstl_C_printf_debug_string()` in **winstl/diagnostics/printf_debug_line.h**;
* Added `winstl::codepage_sequence`;
* Added Window write-to-console functions;
* More examples;
* More tests;
* Corrected some minor defects around language version detection;
* Compatibility/corrections in string-to-integer functions;
* Canonicalise example programs source names;
* Backwards compatibility (partial) for Visual C++ back to v10;
* Project boilerplate;


## 1.11.1-rc2 - 31st May 2025

* Added `stlsoft::member_selector_view<>` (alpha version), for span-compatibility in **recls**;
* Change semantics of `stlsoft::auto_buffer<>#resize()` the size of external allocation is maintained such that shrinking and then regrowing may be done within the existing allocation;
* InetSTL / UNIXSTL / WinSTL architecture discrimination canonicalised, expanded, and corrected;
* Substantial refactoring and testing of `winstl::filesystem_traits<>`;
* Significant improvements to compatibility with different C and C++ language versions (C90, C99, C11, C17, C23, C++98, C++11, C++14, C++17, C++20, C++23) - detailed in TODO.md;
* Added compatibility with latest Visual C++ (`_MSC_VER` == 1944);
* **test.component.inetstl.util.uds_helpers** now works correctly for both Linux and macOS;
* Brought over several test programs exercising C APIs;
* **run_all_scratch_tests.sh** now accepts '--verbosity' option;


## 1.11.1-rc1 - 6th May 2025

* Various CMake improvements;
* MinGW compatibility;
* **UNIXem** compatibility;
* Windows compatibility;


## 1.11.1-beta9 - 5th May 2025

* `stlsoft::basic_string_view` fixed defect in comparison;
* **example.platformstl.filesystem.readdir_sequence** minor fix;


## 1.11.1-beta8 - 3rd May 2025

* Added skipping of hidden directories and files to `unixstl::glob_sequence` and `unixstl::readdir_sequence`;
* Various example improvements;
* Updated **TODO.md** with structure and items;


## 1.11.1-beta7 - 30th April 2025

* Support for searching of devices on the file system, primarily concerning `unixstl::glob_sequence` and `unixstl::readdir_sequence`;


## 1.11.1-beta6 - 28th April 2025

* Visual C++ compatibility (including _MSC_VER 1943);
* CMake / UNIXem compatibility;
* Refactored / enhanced retrieval of home-directory, including, for Windows, trying first for `"USERPROFILE"` and then falls back to `"HOMEDRIVE"` and `"HOMEPATH"`;
* **prepare_cmake.sh** / **CMakeLists.txt** : + added '--no-shwild' / `CMAKE_NO_SHWILD`;
* Added **test.component.winstl.system.directory_functions**;


## 1.11.1-beta5 - 26th April 2025

* Added `platformstl::environment_variable_scope`;
* Added more unit-tests;
* MinGW compatibility;
* `stlsoft::basic_static_string<>` minor fix;
* Miscellaneous fixes;


## 1.11.1-beta4 - 22nd April 2025

* `unixstl::glob_sequence` now can search for sockets, in addition to files and directories;
* `stlsoft::cmdargs` added missing member types;


## 1.11.1-beta3 - 16th April 2025

* Added specialisations of `integral_traits<>` for integer specialisations of `true_typedef<>`;
* Applied `printf()` format attributes throughout;
* Defect fix(es) to `unixstl::path_squeeze<>()` / `winstl::path_squeeze<>()`;
* MinGW compatibility;
* Wholesale trivial/minor tidying;


## 1.11.1-beta2 - 23rd February 2025

* `unixstl::readdir_sequence` now can search for sockets, in addition to files and directories;
* added **inetstl/util/uds_helpers.h** that provides Unix Domain Sockets helper functions;
* GCC (11) compatibility around use of `__builtin_is_constant_evaluated` (when not C++20);
* **InetSTL** improved compatibility with macOS / Linux;


## 1.11.1-beta1 - 31st December 2024

* Command-line handling components minor improvements and unit-testing;
* Visual C++ compatibility (including _MSC_VER 1942);
* MinGW compatibility;
* Miscellaneous backwards-compatibility fixes;
* Miscellaneous (near) final fixes and tidying;


## 1.11.1-alpha28 - 28th December 2024

* substantial reworking of abstraction of memory functions, resulting in performance improvements across numerous components, `stlsoft::auto_buffer<>` in particular;
* MinGW compatibility;
* miscellaneous generalisation of code and dependencies;
* added more test programs;


## 1.11.1-alpha27 - 19th December 2024

* added `stlsoft::doomgram` and `stlsoft::gram_scope` (from old research repo(s));
* added **include/stlsoft/diagnostics/gram_utils.hpp**, including `stlsoft::gram_to_strip()`;
* added `stlsoft::count_hexadecimal_digits()`, and refactored `stlsoft::count_digits()` into `stlsoft::count_decimal_digits()`;
* added **unixstl/time/comparison_functions.h**, including `unixstl_C_compare_timevals()` / `unixstl::compare()`;
* added `winstl_C_difference_in_microseconds_QPC()` and `winstl_C_absolute_difference_in_microseconds_QPC()`;
* `winstl::micro_sleep()` (and `winstl_C_micro_sleep()`) now implemented in terms of active methods for accurate behaviour in small durations (0 < delay_us <= 250000);
* added `#pause()` and `#unpause()` to stopwatch types (incl. `stlsoft::std_chrono_hrc_stopwatch`, `unixstl::stopwatch()`, `winstl::stopwatch()`);
* added `#get_kernel_nanoseconds()`, `#get_user_nanoseconds()`, `#get_nanoseconds()` to `unixstl::stopwatch()`;
* added `#cbegin()` / `#cend()` and `#crbegin()` / `#crend()` methods to `stlsoft::auto_buffer<>`;
* separated Windows-specific `platformstl::readdir_sequence` into `winstl::readdir_sequence`;
* added **test.component.platformstl.diagnostics.stopwatch**;
* added **test.performance.stlsoft.count_digits**;
* added **test.performance.stlsoft.doomgram**;
* added **test.performance.stlsoft.gram_utils**;
* added **test.scratch.winstl.micro_sleep**;
* added **test.unit.stlsoft.diagnostics.doomgram**;
* added **test.unit.stlsoft.diagnostics.gram_scope**;
* added **test.unit.stlsoft.util.count_decimal_digits**;
* added **test.unit.stlsoft.util.count_hexadecimal_digits**;
* added **test.unit.winstl.conversion.number.grouping_functions**;
* **run_all_unit_tests.sh** now respects environment variables `XTESTS_VERBOSITY` and `TEST_VERBOSITY`;
* miscellaneous minor/trivial improvements;


## 1.11.1-alpha26 - 23rd November 2024

* added `stlsoft::integral_traits<>` (**stlsoft/traits/integral_traits.hpp**);
* added `stlsoft::unicode_point_map`;
* added **test.unit.stlsoft.limits.integral_limits**;
* added **test.unit.stlsoft.traits.integral_traits**;
* minor tidying to CMake facilities;


## 1.11.1-alpha25 - 18th November 2024

* added MSVC MT support;
* added and applied macro `STLSOFT_IS_CONSTANT_EVALUATED()`, in particular to `stlsoft::auto_buffer<>`;
* include ordering (around api/internal / api/external helper headers);
* copy-paste typos;
* made consistent include ordering (around api/internal / api/external helper headers);


## 1.11.1-alpha24 - 4th November 2024

* `frequency_map` : ~ now default-specialised on `frequency_map_traits_unordered` when compiling with C++11+;
* **test.performance.stlsoft.frequency_map** : ~ improved reporting of results ; ~ now uses `stlsoft::std_chrono_hrc_stopwatch`;


## 1.11.1-alpha23 - 28th October 2024

* `platformstl::basic_file_lines<>` now supports move semantics;
* Fix to definition of `STLSOFT_MESSAGE_ASSERT()` (for Clang);
* **dev/bin/batch_compile_check** now supports '--counts' flag;
* Minor improvements of ./CMakeLists.txt;


## 1.10.12 - 28th October 2024

* project boilerplate updated (in line with STLSoft-1.11);


## 1.11.1-alpha22 - 26th October 2024

* Single fix to default definition of `STLSOFT_FALLTHROUGH()`;


## 1.11.1-alpha21 - 25th October 2024

* Added and applied macro `STLSOFT_FALLTHROUGH()`;
* Added unit-tests for allocator types;


## 1.11.1-alpha20 - 23rd October 2024

* Version change only;


## 1.11.1-alpha19 - 23rd October 2024

* Fixes to (new functionality in) `stlsoft::auto_buffer<>`;
* Fix for (compile-time) defect in `winstl::basic_path<>`;
* Fix for defect in `winstl::basic_reg_key<>`;
* MinGW compatibility in **winstl/internal/windows_version_.h**;
* MinGW compatibility in **winstl/system/console_functions.h**;
* Necessary warning suppression in `stlsoft::basis_simple_string<>`;
* Trivial warning fix in `winstl::readonly_memory_mapped_file<>`;
* Added **test.unit.stlsoft.traits.integral_printf_format_traits**;
* Brought over **test.unit.winstl.registry.reg_value**;
* Added **test.unit.winstl.registry.reg_value_sequence**;
* GCC warnings;
* CMake build scripts minor fixes;


## 1.11.1-alpha18 - 15th October 2024

* Legacy (pre VS-2022) Visual C++ compatibility;
* Win32 compatibity;


## 1.11.1-alpha17 - 13th October 2024

* `stlsoft::frequency_map<>` enhancements;
* `unixstl::glob_sequence` enhancements;
* Fixes and enhancement to `dl_call<>()` (both UNIXSTL and WinSTL);
* BREAKING CHANGE: Prospective compatibility with C++20 reserved word `module` (both UNIXSTL and WinSTL) by renaming existing `module` class to `dl_module`;
* GCC 11 compatibility;
* GCC 14 compatibility;
* MinGW-64 compatibility;
* VC++ 17 compatibility;
* General improvements and simplification for compatibility with C++11 - C++20;
* CMake build files improvements;
* Misc. minor fixes and enhancements;
* Misc. code canonicalisation;
* Bringing into repo existing (older) test and example programs;


## 1.11.1-alpha16 - 1st October 2024

* `auto_buffer` improvements;
* `constexpr` applications;
* Time function enhancements;
* Brought over previously unreleased example and test programs;
* Significant simplification of CMake support;
* Boilerplate file improvements;
* Miscellaneous improvements;


## 1.11.1-alpha15 - 2nd September 2024

* Windows ARM64 architecture support;
* Windows 10/11 operating system detection support;
* significant simplification of CMake support;
* minor additions/enhancements to scratch tests;
* miscellaneous fixes;


## 1.11.1-alpha14 - 21st August 2024

* VC++ 17 latest (`_MSC_VER`==1941) compatibility;


## 1.11.1-alpha13 - 4th August 2024

* added `platformstl::isatty()` (and `platformstl::platformstl_C_isatty_fd()` and `platformstl::platformstl_C_isatty_stm()`), `unixstl::isatty()` (and `unixstl::unixstl_C_isatty_fd()` and `unixstl::unixstl_C_isatty_stm()`), `winstl::isatty()` (and `winstlstl::winstlstl_C_isatty_fd()` and `winstlstl::winstlstl_C_isatty_stm()`);


## 1.11.1-alpha12 - 3rd August 2024

* `unixstl::readdir_sequence` no longer uses `stlsoft::basic_static_string<>`;
* simplifying CMake compatibility;
* VC++17 compatibility;
* minor fixes;
* now depends on xTests 0.24+;


## 1.11.1-alpha11 - 16th July 2024

* CMake compatibility fixes;


## 1.11.1-alpha10 - 14th July 2024

* Fixing upper limit to **xTests** version as <0.23, in anticipation of imminent changes to **xTests**;
* Compatibility with latest VC++ 17 (with Visual Studio 2022 version 17.10.1, _MSC_FULL_VER=194033811);


## 1.11.1-alpha9 - 9th July 2024

* Missing fix to `stlsoft::basic_simple_string`'s `#assign()`;


## 1.11.1-alpha8 - 9th July 2024

* Added `platformstl::get_home_directory()` and related functions;
* GCC compatibility improvements;
* CMake improvements;
* Boilerplate file improvements;
* More examples and test programs;


## 1.11.1-alpha7 - 5th May 2024

* Visual C++ (17) compatibility;
* Windows compatibility for CMake;
* Miscellaneous changes;


## 1.11.1-alpha6 - 29th March 2024

* added unit-test projects **test.unit.stlsoft.conversion.number.group_functions** and **test.unit.stlsoft.conversion.integer_to_lc_string**;
* partial merge of forthcoming branch 'ss/simple_string-null_object';


## 1.11.1-alpha5 - 29th March 2024

* various GCC-11 compatibility fixes;


## 1.11.1-alpha4 - 18th March 2024

* `stlsoft::basic_simple_string<>` now has `#equal()`;
* added 'stlsoft::std_chrono_hrc_stopwatch' stopwatch type;
* various performance improvements;


## 1.11.1-alpha3 - 16th March 2024

* `stlsoft::basic_simple_string<>` now has `#contains()`;
* `stlsoft::basic_static_string<>` now has `#contains()`;
* wholesale automated layout canonicalisation;


## 1.11.1-alpha2 - 1st March 2024

* True-Typedef supports stream-insertion (`operator <<()`):;
* added `stlsoft::write_string<>()`;
* miscellaneous fixes (including C++14/17/20 compatibility);


## 1.11.1-alpha1 - 20th February 2024

* added `stlsoft::integer_to_base32_string<>()` integer to Base-32-string conversion;
* added `stlsoft::integer_to_base36_string<>()` integer to Base-36-string conversion;
* `stlsoft::basic_simple_string<>` now has `#starts_with()` and `#ends_with()`;
* `stlsoft::basic_static_string<>` now has `#starts_with()` and `#ends_with()`;
* `stlsoft::basic_static_string<>` now has `#substr()`;
* `stlsoft::basic_static_string<>` now has `#front()` and `#back()`;
* `stlsoft::basic_static_string<>` consistently and correctly throws exceptions on any operations that would cause exceeding of internal storage;
* improvement to string insertion helper `string_insert()` to work with stream types that do and do not provide `sentry`;
* added **test.unit.unixstl.filesystem.path** unit-test project;


## 1.10.11 - 16th February 2024

* project boilerplate;
* corrected inappropriate use of `ss_typename_param_k`;


## 1.10.10 - 16th February 2024

* further tranche of stream insertion operator implementations;
* fixes and enhancements to `stlsoft::util::string_insert`;
* added `stlsoft::meta::hash_sentry` meta-type;
* added test.unit.unixstl.filesystem.path test project;


## 1.10.9 - 12th February 2024

* stlsoft::frequency_map uses traits to select between ordered and unordered representation;
* added test.unit.stlsoft.containers.frequency_map project;
* C++98 compatibility;


## 1.10.8 - 6th February 2024

* added dev/bin/batch_compile_check;
* language compatibility fix;
* iterator definition fixes (related to C++17 deprecation of std::iterator);


## 1.10.7 - 30th January 2024

* enhanced stream insertion operators, when used with types descended from `std::basic_ios<>`, to observe width and alignment for `stlsoft::basic_shim_string<>`, `stlsoft::basic_simple_string<>`, `stlsoft::basic_static_string`, `stlsoft::basic_string_view`, `stlsoft::stlsoft_C_string_slice_m_t`/`stlsoft::stlsoft_C_string_slice_w_t`;
* refactored (almost) all direct calls to disparate parts of the `printf()`-family to use the STLSoft abstractions;
* wholesale refinement of whitespace around conditional control statements;
* large number of minor and trivial tidyings;


## 1.10.6 - 28th January 2024

* simplification and improvement of CMake handling;
* dependency on xTests is now optional (in prepare_cmake.sh);
* now depends on xTests 0.21.2;
* CMake C language now C11;
* fixed defect in `stlsoft::pod_vector`;


## 1.10.5 - 18th January 2024

* C++20 and C17 compatibility changes, including `std::allocator_traits`, allocator hints, tightening rules on anonymous enums;
* brought over (from internal repository) more unit tests, for: `pod_vector`, `auto_buffer`, `shim_string`, `simple_string`, `static_string`;
* stlsoft::pod_vector now default-initialses elements in size-constructor;


## 1.10.4 - 16th January 2024

* C++17 compatibility, including: allocators, binders, auto_ptr;
* unixstl::semaphore now fully implemented on Mac OSX;
* unixstl::synchronisation_exception modern C++ compatibility;
* added supporting test (for unixstl::semaphore);
* marked relevant files with 'STLSOFT:DEPRECATED' and 'STLSOFT:FILE_NOT_SELF_SUFFICIENT' to simplify automated compatibility checks;


## 1.10.3 - 12th January 2024

* warnings fix (Issue 14);
* include/unixstl/filesystem/path_functions/classify_functions_X_.h - GCC / Clang warning;
* include/winstl/filesystem/path_functions/classify_functions_X_.h - GCC / Clang warning;
* fixed sub-project versions (Issue 15);
* include/comstl/comstl.h - ~ fixed sub-project version;
* include/inetstl/inetstl.h - ~ fixed sub-project version;
* include/unixstl/unixstl.h - ~ fixed sub-project version;
* include/winstl/winstl.h - ~ fixed sub-project version;
* include/stlsoft/conversion/sas_to_string.hpp - typo;
* include/stlsoft/util/std/iterator_helper.hpp - typo;
* include/winstl/filesystem/path.hpp - typo;
* minor fixes to project boilerplate;


## 1.10.2 - 3rd January 2024

* include/comstl/collections/safearray_sequence.hpp - defect fix in `safearray_sequence.empty()`;
* include/unixstl/filesystem/filesystem_traits.hpp - removing unused / repetitive code;
* include/unixstl/filesystem/readdir_sequence.hpp - various fixes, including significant defect whereby path would not be updated correctly (leading to FH exhaustion with recls);
* include/winstl/filesystem/filesystem_traits.hpp - removing unused / repetitive code;
* MinGW 64-bit compatibility improvements;
* large number of trivial / whitespace consistency fixes;


## 1.9.136 - 15th December 2023

* lots of changes to standardise the library boilerplate;
* porting back significant and necessary fixes from STLSoft-1.10;


## 1.10.1 - 13th December 2023

* CMake support;


## 1.10.1-beta33 - 26th April 2021

* Clang compatibility;


## 1.10.1-beta32 - 26th April 2021

* GCC/Clang compatibility;


## 1.10.1-beta31 - 2nd April 2021

* Clang compatibility;
* provision for customising inline (in C compilation);
* warnings;


## 1.10.1-beta30 - 29th March 2021

* Clang compatibility;
* warnings;


## 1.10.1-beta29 - 16th February 2021

* a whole lot of Clang- and GCC-compatibility;


## 1.10.1-beta28 - 18th January 2021

* added character-array overloads of fast_strftime();
* WinSTL hard link information functions now work for directories as well as files;
* various defect fixes;


## 1.10.1-beta27 - 10th January 2021

* added string access shims for std::chrono type(s);
* some GCC compatibility tweaks;


## 1.10.1-beta26 - 4th January 2021

* added (UNIXSTL and WinSTL) Path Classification API (from 1.12 work), which work with Windows UNC and long-path root designators and all slash conventions;
* added (UNIXSTL and WinSTL) path parsing function - include/???stl/filesystem/path_parse_functions.h, presenting a consistent set of functions centralised from disparate parts of the libraries;
* BREAKING CHANGES: (UNIXSTL and WinSTL) basic_path<> methods get_file() and get_ext() now return slices, and get_ext() changed semantics to include '.';
* (UNIXSTL and WinSTL) basic_path<> added move semantics and get_location() method and made swap() method public, as well as numerous defect fixes and consistency improvements implemented in terms of new Path Classification API;
* (UNIXSTL and WinSTL) filesystem_traits<> added path classification and path parsing methods, as well as numerous defect fixes;
* updated copyright info for all files, from Synesis Software to Synesis Information Systems;
* stlsoft::basic_path_buffer<> added resize(), back(), front() methods;
* added added stlsoft_C_(str|wcs)nicmp();
* raw (C) string slice types moved out of stlsoft:: namespace in C++;
* C++14 compatibility;
* a whole lot of work to reduce dependencies;
* many improvements to GCC compatibility;
* all uses of memcpy() and memset() now in terms of abstractions (in stlsoft/api/internal/memfns.h);
* BREAKING CHANGES: ~ abstracted out string-handling from *stl::system_traits<> into stlsoft::c_string_traits<>, and removed several unused (and sketchy) functions;


## 1.10.1-beta25 - 14th December 2020

* added two more files missing from-beta23 - D'oh!;


## 1.10.1-beta24 - 13th December 2020

* added file unixstl/filesystem/path_buffer.hpp missing from-beta23;


## 1.10.1-beta23 - 13th December 2020

* basic_file_path_buffer<> is now deprecated in all projects, and all dependent components are modified to use other facilities;
* added platformstl::environment_variable<> class template;
* added (in)equality operators for stlsoft::error_desc;
* added stlsoft::basic_path_buffer<> component, as an alternative to basic_file_path_buffer<>;
* stlsoft::auto_buffer<> class template copy_from() method, and ctor and resize() method that take value for initialisation of (new) elements;
* added stlsoft::strnpbrkn()/wcsnpbrkn() (and added stlsoft_C_(str|wcs)npbrkn());
* added move constructor to unixstl::module and winstl::module;
* large number of new methods and defect fixes in (platformstl|unixstl|winstl)::filesystem_traits;
* large number of new methods and defect fixes in (platformstl|unixstl|winstl)::system_traits;


## 1.10.1-beta22 - 29th November 2020

* added stlsoft::string_to_integer_range();
* added stlsoft::strnchr(), stlsoft::strnistrn(), stlsoft::strnstrn() C-style string search functions;
* added move constructor to stlsoft::auto_buffer<>;
* added move constructor for stlsoft::scoped_handle<>;
* added move constructor for stlsoft::(basic_)simple_string<>;
* winstl::output_debug_line() overloads expanded to 16-parameters, and changed to use variadic templates where supported;
* stlsoft::split() functions enhanced to: return vector of arbitrary length; allow heterogeneous types for the split elements;
* stlsoft::string_switch() split into two overloads to handle property and unambiguously flag enums, regular enums, and enum classes;
* significant, BREAKING changes to stlsoft::try_parse_to() overloads to avoid ambiguity;
* changed significantly the way in which stlsoft::cstring_maker works, and adjusted all dependent code;
* various additions for compatibility with std::string_view (which is very similar to stlsoft::string_view);
* fixed case of a bunch of headers;


## 1.10.1-beta21 - 27th July 2020

* VC++ 15/16 compatibility;
* fixed unixstl::readdir_sequence::empty();


## 1.9.135 - 27th July 2020

* VC++ 15/16 compatibility;
* fixed unixstl::readdir_sequence::empty();


## 1.10.1-beta20 - 4th July 2020

* fixed detecton of shared_ptr and unique_ptr;


## 1.10.1-beta19 - 4th July 2020

* added stlsoft::t2w, stlsoft::w2t, stlsoft::t2a, stlsoft::a2t for upcoming Pantheios release;
* added stream insertion operator (generic) for string slice types;
* added compatibility with Visual C++ 15.x and 16.x;
* added support for the ARM architecture (christopherplawrence);


## 1.9.134 - 4th July 2020

* added compatibility with Visual C++ 15.x and 16.x;
* added stlsoft::t2w, stlsoft::w2t, stlsoft::t2a, stlsoft::a2t for upcoming Pantheios release;


## 1.9.133 - 13th June 2020

* Add support for the ARM architecture when doing Android NDK GCC compilation;


## 1.10.1-beta18 - 31st October 2019

* added stlsoft/system/environment/functions.hpp to enhances stlsoft::environment_variable_exists() with string access shims to support arbitrary string type;
* remove vestigial (and erroneous) winstl/string/spin_policies.hpp;
* various documentation fixes;


## 1.10.1-beta17 - 24th October 2019

* GCC 8 compatibility;
* GCC 9 compatibility;
* implemented WinSTL_C_FileInformation_get_SECURITY_DESCRIPTOR_w();
* improved documentation;


## 1.10.1-beta16 - 13th October 2019

* added stlsoft_C_environment_variable_exists_a() / environment_variable_exists() (from STLSoft 1.10-alpha);
* added stlsoft::count_bits(int) overload;
* added cbegin(), cend(), crbegin(), crend() to platformstl::environment_map;
* significant additions and removals of WinSTL file creation functions;
* added WinSTL security functions (from STLSoft 1.10-alpha);
* recognising Mac OSX architecture as UNIX;
* canonicalising '\file' description sections;
* suppresses deprecation warning from reporting use of deprecated functions inside other deprecated functions;


## 1.9.132 - 11th October 2019

* GCC 4.8, 4.9 compatibility;
* PlatformSTL now recognises Mac OSX as UNIX implicitly;
* fixed up project files (README, NEWS, etc.);


## 1.10.1-beta15 - 13th September 2019

* added stlsoft::fast_strftime() and stlsoft::fast_wcsftime() as drop-in replacements for std::strftime() and std::wcsftime();
* added get_ptr() shim overload for std::shared_ptr and std::unique_ptr;
* added stlsoft::get_top() attribute shim;
* stlsoft::basic_string_view<>::substr();
* added winstl_C_format_message_strerror_w();
* removed stlsoft::literal_cast<>;
* various portability improvements to newer compilers;


## 1.10.1-beta14 - 4th August 2019

* added SECURITY_DESCRIPTOR helpers();
* stlsoft::w2m and stlsoft::m2w now more general;


## 1.10.1-beta13 - 16th April 2019

* fixed STLSOFT_ALWAYS_FALSE() / STLSOFT_ALWAYS_TRUE();
* platformstl::FILE_stream : ~ fixing character-encoding function selection defect;
* canonicalising source file structure;


## 1.10.1-beta12 - 26th December 2018

* added sas_to_string() (and related) functions;
* added stlsoft::errno_exception (from 1.12 branch);
* added stlsoft::locale_scope;
* STLSoft's struct tm String Access Shims now work for arbitrary locale;
* UNIXSTL's timeval String Access Shims now work for arbitrary locale;


## 1.10.1-beta11 - 22nd December 2018

* stlsoft::ref_ptr : + borrow(); + own();
* winstl::environment_variable : + data(); + equal(); + equal_ignore_case(); + exists(); + operators ==() and !=();


## 1.10.1-beta10 - 20th December 2018

* winstl::process_mutex() now takes an optional EVENT handle which will be signalled if the mutex experiences an abandoned acquire;
* special_string_instance now provides generic (SAS) (in)equality operators automatically;
* try_parse_to_bool() semantics firmed up;


## 1.10.1-beta9 - 12th June 2018

* Borland compatibility;


## 1.10.1-beta8 - 11th June 2018

* fixing break to UNIX-compatibility introduced in beta-6/7;


## 1.10.1-beta7 - 9th June 2018

* auto_buffer<> now supports limited form of pointer arithmethic via operator -();
* added subscript operator for auto_array_destructor<>;
* VC++ 14.1x compatibility;
* refactoring of copy-proscriptions;


## 1.10.1-beta6 - 9th June 2018

* refactored in terms of external API;
* removed empty/meaningless "compatibility" sections;
* canonicalising proscribed construction methods;
* simplifying, and prospective changes (for getting to 1.12);


## 1.10.1-beta5 - 15th May 2017

* enhanced STLSOFT_SUPPRESS_UNUSED() to work with rvalues;


## 1.10.1-beta3 - 19th February 2017

* a whole bunch of non-functional changes to make the codebase more consistent and amenable to further automatic instrumentation by script auto-validation script compatibility, and ensure all files have full inclusion control;
* fixing get_FILE_ptr() shim namespace issues;
* winstl::token_information has additional compatibility up to W8/Svr12, and now defaults to throwing instances of winstl::security_exception;


## 1.10.1-beta2 - 28th January 2017

* work on STLSoft integer_to_string functions to loosen non-array forms' preconditions, reduce dependencies in rest of codebase to integer_to_decimal_string()-only;
* filesystem_traits - refactored is_dots() and starts_with_dots() to accomodate GCC 4.9 pedanticism;
* exposing unixstl/winstl types spin_mutex_no_yield and spin_mutex_yield to platformstl namespace;
* a large number of changes to improve compatibility with UNIX, Clang, GCC, and MinGW;
* hiding/suppressing unused typedefs;


## 1.10.1-beta1 - 14th January 2017

* too many changes to list here - it's a new world! (Bit of a shame it took 10 years to get here :$);
* in summary:;
* major reworking of exceptions hierarchy, including provision of project and library identifiers, status-code, and message translation;
* several new special-string-instance types, including home_directory, host_name, temporary_directory, temporary_file_name;
* new string access shims, for types including timeval, type_info;
* new attribute shims, including: get_synch_handle, get_FILE_ptr;
* new logical shims, including: is_empty, is_null;
* new high-performance conversion functions (based around the extant technology in stlsoft::integer_to_string()): integer_to_decimal_string(), integer_to_hexadecimal_string(), integer_to_octal_string(), integer_to_lc_string(), integer_to_zero_padded_decimal_string();
* new conversion parsing functions: string_to_bool(), string_to_integer();
* new scoped_method class template;
* new scoped_lambda class template;
* new bit-testing functions;
* substantially improved atomic function support;
* substantially improved spin_mutex class templates and policies;
* new diagnostic stopwatch classes and logging functions;
* new platformstl::file_stream_base class template and policies;
* new string slice classes that are compatible (but do not depend on) other Synesis projects (such as FastFormat and Pantheios);
* new time comparison functions and operators, conversion cast and functions, elicitation functions, modification functions, and validation functions;
* ... and many many other improvements and additions ..;


## 1.9.131 - 2nd November 2016

* added ss_typename_void_k;


## 1.9.130 - 1st October 2016

* minor tidyings;


## 1.9.129 - 17th July 2016

* minor tidyings STLSoft;
* stlsoft/internal/cccap/borland.h:;
* added STLSOFT_CF_FUNC_SYMBOL_SUPPORT;
* stlsoft/stlsoft.h:;
* added discrimination of STLSOFT_CF_FUNC_SYMBOL_SUPPORT WinSTL;
* winstl/filesystem/file_path_buffer.hpp:;
* added capacity();
* fix to copy-ctor;


## 1.9.126 - 4th May 2016

* improvements to Windows Registry library;


## 1.9.125 - 14th February 2016

* various minor warnings / compiler compatibilities;


## 1.9.124 - 15th November 2015

* MSVC++ does not support __func__;


## 1.9.123 - 15th November 2015

* added STLSOFT_NOEXCEPT;
* changed no-throw declaration from stlsoft_throw_0() to STLSOFT_NOEXCEPT;
* STLSOFT_CF_EXPLICIT_KEYWORD_SUPPORT => STLSOFT_CF_explicit_KEYWORD_SUPPORT;
* STLSOFT_CF_MUTABLE_KEYWORD_SUPPORT => STLSOFT_CF_mutable_KEYWORD_SUPPORT;
* STLSOFT_CF_BUILTIN_nullptr_SUPPORT => STLSOFT_CF_nullptr_KEYWORD_SUPPORT;
* STLSOFT_CF_OVERRIDE_KEYWORD_SUPPORT => STLSOFT_CF_override_KEYWORD_SUPPORT;
* STLSOFT_CF_constexpr_KEYWORD_SUPPORT;
* STLSOFT_CF_final_KEYWORD_SUPPORT;
* added token_information<>::get(), token_information<>::size();
* correct use of deallocate();


## 1.9.122 - 1st November 2015

* added STLSOFT_PRETTY_FUNCTION_SYMBOL;
* now prefers __func__ over __FUNCTION__ for STLSOFT_FUNCTION_SYMBOL;
* added (recognition of) support for nullptr;
* added (recognition of) support for static_assert;
* added ss_override_k / STLSOFT_CF_OVERRIDE_KEYWORD_SUPPORT;
* added STLSOFT_DEBUG;
* Clang compatibility;
* Windows-emulation compatibility;
* replaced dodgy use of memset();
* forward compatibility with 1.10+;


## 1.9.121 - 26th September 2015

* stlsoft/conversion/char_conversions.hpp:;
* stlsoft/conversion/truncation_test.hpp:;
* stlsoft/internal/cccap/clang.h:;
* stlsoft/util/integral_printf_traits.hpp:;
* stlsoft/util/limit_traits.h:;
* stlsoft/util/std/iterator_helper.hpp:;
* Clang-compatibility;
* winstl/util/struct_initialisers.hpp:;
* VC++ 11/12/14 compatibility;


## 1.9.120 - 9th September 2015

* stlsoft/memory/auto_buffer.hpp:;
* optimised swap() method (when swapping between to instances using internal buffer);
* comstl/conversion/interface_cast.hpp:;
* VC++ 14 compatibility;
* platformstl/system/console_functions.h;
* unixstl/system/console_functions.h;
* unixstl_C_get_console_width() / unixstl::get_console_width();
* winstl/conversion/char_conversions.hpp:;
* added t2m and m2t in multibyte compilations;
* winstl/toolhelp/*.hpp:;
* widestring-compatible;


## 1.9.119 - 26th August 2015

* Visual C++ 14 (Visual Studio 2015) compatibility;
* compatibility with GCC 4.x's LLVM library;
* 64-bit compatibility fixes;
* various fixes for increased compiler pedanticism;
* corrections to ensure that all .h files are C-compatible;
* forward-compatibility (to STLSoft 1.12) for numerous macros;


## 1.9.118 - 31st May 2014

* added Visual C++ 12 (VS 2013) compatibility;
* added struct initialisers for CONSOLE_SCREEN_BUFFER_INFO & CONSOLE_SCREEN_BUFFER_INFOEX;
* added second overload of winstl::filesystem_traits::ensure_dir_end() that takes a pointer to a length-added counter variable;
* added forward-compatibility with STLSoft 1.10's substantially enhanced and expanded synchronisation exception hierarchy to Synchronisation Library types;
* added winstl::system_traits::get_home_directory() (although it's only operative in 1.10+ or when using 1.10 alpha with 1.9);
* various minor fixes;
* various minor changes;
* stlsoft/internal/cccap/borland.h:;
* stlsoft/internal/cccap/como.h:;
* stlsoft/internal/cccap/dmc.h:;
* stlsoft/internal/cccap/gcc.h:;
* stlsoft/internal/cccap/intel.h:;
* stlsoft/internal/cccap/msvc.h:;
* stlsoft/internal/cccap/mwerks.h:;
* stlsoft/internal/cccap/sunpro.h:;
* stlsoft/internal/cccap/unknown.h:;
* stlsoft/internal/cccap/vectorc.h:;
* stlsoft/internal/cccap/watcom.h:;
* tidying up use of non-standard names;
* stlsoft/stlsoft.h:;
* stlsoft/string/split_functions.hpp:;
* layout changes;
* acestl/acestl.hpp:;
* atlstl/atlstl.hpp:;
* comstl/comstl.h:;
* dotnetstl/dotnetstl.hpp:;
* dotnetstl/string/string_accessor.hpp:;
* fixed missing qualification of IntPtr;
* inetstl/inetstl.h:;
* mfcstl/mfcstl.hpp:;
* wtlstl/wtlstl.hpp:;
* unixstl/filesystem/glob_sequence.hpp:;
* implementation function unused-parameter warning suppressed;
* unixstl/filesystem/readdir_sequence.hpp:;
* unixstl/synch/process_mutex.hpp:;
* unixstl/synch/semaphore.hpp:;
* unixstl/synch/thread_mutex.hpp:;
* changed case in exception message;
* unixstl/unixstl.h:;
* winstl/error/error_desc.hpp:;
* adjustments for improving compiler compatibility;
* now more flexibly handles different error constant types (with meta-logic to enforce integral type are not too-large for represenation);
* winstl/error/error_functions.h:;
* fixed counting defect, whereby some strings end up being oversized;
* winstl/filesystem/filesystem_traits.hpp:;
* added second overload of ensure_dir_end() that takes a pointer to a length-added counter variable;
* winstl/filesystem/findfile_sequence.hpp:;
* minor correction to documentation markup;
* winstl/registry/reg_key.hpp:;
* winstl/registry/reg_key_sequence.hpp:;
* winstl/registry/reg_value_sequence.hpp:;
* winstl/shims/access/string/time.hpp:;
* rearrangement;
* winstl/synch/event.hpp:;
* winstl/synch/process_mutex.hpp:;
* winstl/synch/semaphore.hpp:;
* winstl/synch/tss_index.hpp:;
* forward-compatibility with STLSoft 1.10's substantially enhanced and expanded synchronisation exception hierarchy;
* winstl/system/system_traits.hpp:;
* added get_home_directory() (though only operative in 1.10 or 1.9 + 1.10 alpha);
* added get_home_directory() (although it's only operative in 1.10+ or when using 1.10 alpha with 1.9);
* winstl/time/conversion_functions.h:;
* corrected pre-conditions;
* winstl/util/struct_initialisers.hpp:;
* added in CONSOLE_SCREEN_BUFFER_INFO;
* added in CONSOLE_SCREEN_BUFFER_INFOEX;
* winstl/winstl.h:;


## 1.9.117 - 16th February 2013

* added Visual C++ 11 compatibility;
* various minor changes;
* stlsoft/stlsoft.h:;
* stlsoft/util/std/iterator_helper.hpp:;
* stlsoft/util/std/library_discriminator.hpp:;
* stlsoft/string/char_traits.hpp:;
* defect fix;
* winstl/error/error_desc.hpp:;
* trivial correction;
* winstl/filesystem/directory_functions.hpp:;
* propagates failed sub-directory removal up to caller;
* fixing up of documentation of callback function semantics;
* winstl/system/console_functions.h:;
* fixing doc;
* winstl/system/environment_variable.hpp:;
* trivial tightening of pointer null;


## 1.9.116 - 19th August 2012

* fixed defect in winstl::pipe::close_write();
* various other minor warning suppression and reformatting;
* stlsoft/util/sign_traits.hpp:;
* VC++ 6 compatibility (with short);
* unixstl/filesystem/readdir_sequence.hpp:;
* semantically-meaningless reformatting (to ease diffs with STLSoft 1.10 version);
* winstl/filesystem/pipe.hpp:;
* fixed defective close_write();
* winstl/time/format_functions.hpp:;
* avoid truncation warning;


## 1.9.115 - 31st July 2012

* stlsoft::integer_to_string() new overloads with out-parameter as pointer; deprecated overloads with out-parameter as reference;
* winstl::integral_printf_traits added octal_format_a/w(), hexadecimal_format_a/w(), decimal_format_a/w(); deprecated format_a/w() and hex_format_a/w() methods, and size_min, size_max, and size member constants;
* Windows 7-compatibility for winstl::drophandle_sequence;
* winstl::spin_mutex now uses SwitchToThread if _WIN32_WINNT >= 0x0400;
* added winstl::added GetTimeFormat_msExA/W() by which custom time markers can be specified;
* stlsoft/conversion/integer_to_string.hpp:;
* added overloads taking pointer out-parameter (for retrieval of written length);
* deprecated overloads taking reference out-parameter (for retrieval of written length);
* preparation for fwd-compatible changes;
* stlsoft/internal/cccap/msvc.h:;
* support for static_assert (VC++ 10+);
* added STLSOFT_MSVC_VER;
* recognition of 'long long' support for VC++8+;
* stlsoft/internal/head_version.h:;
* stlsoft/internal/lead_version.h:;
* added head and lead version for STLSoft 1.9;
* stlsoft/stlsoft.h:;
* added remove_const_ptr();
* added apply_const_ptr();
* added inclusions for stlsoft/internal/head_version.h, which defines STLSOFT_HEAD_VER;
* added inclusions for stlsoft/internal/lead_version.h, which defines STLSOFT_LEAD_VER;
* now uses static_assert (in STLSOFT_STATIC_ASSERT()), when supported;
* stlsoft/string/split_functions.hpp:;
* moved worker functions into nested namespace stlsoft::ximpl_split_functions;
* stlsoft/string/view_slice_functions.hpp:;
* GCC compatibility (because of duff shims/template handling);
* stlsoft/util/integral_printf_traits.hpp:;
* size_min, size_max, and size member constants are now deprecated;
* moved integral_printf_traits_base into internal namespace ximpl_integral_printf_traits;
* added octal_format_a();
* added octal_format_w();
* added hexadecimal_format_a();
* added hexadecimal_format_w();
* deprecated hex_format_a();
* deprecated hex_format_w();
* added decimal_format_a();
* added decimal_format_w();
* deprecated format_a();
* deprecated format_w();
* winstl/conversion/char_conversions.hpp:;
* workaround for compatibility with ATL::CComBSTR (and other types that do not precisely convert to C const*);
* winstl/shell/drophandle_sequence.hpp:;
* changed to be compatible (and work!) with Windows 7(+);
* corrected formerly impotent contract enforcement;
* winstl/synch/spin_mutex.hpp:;
* now yields via SwitchToThread() if _WIN32_WINNT >= 0x0400;
* winstl/time/format_functions.hpp:;
* added GetTimeFormat_msExA/W() by which custom time markers can be specified;
* forward compatibility with STLSoft 1.10+ integer to string conversions;


## 1.9.114 - 4th June 2012

* added unixstl::filesystem_traits::is_socket(char_type const*) method;
* added unixstl::filesystem_traits::is_link(char_type const*) method;
* added unixstl::filesystem_traits::is_socket(stat_data_type const*) method;
* added unixstl::filesystem_traits::find_next_path_name_separator() method;
* added unixstl::filesystem_traits::find_last_path_name_separator() method;
* unixstl::filesystem_traits::get_full_path_name() now canonicalises '.'/'..'-trailing paths;
* unixstl::readdir_sequence.hpp now includes directory name in thrown exception;
* unixstl/filesystem/filesystem_traits.hpp:;
* canonicalised '.' and '..'-trailing paths;
* refactored get_full_path defect() logic;
* fixed defect whereby too much of a source string was being copied over into buffer (leading to a seg-fault on UNIX);
* added is_socket(char_type const*);
* added is_link(char_type const*);
* added is_socket(stat_data_type const*);
* added find_next_path_name_separator();
* added find_last_path_name_separator();
* unixstl/filesystem/glob_sequence.hpp:;
* refactored way in which patterns and directories are pre-parsed;
* unixstl/filesystem/readdir_sequence.hpp:;
* readdir_sequence_exception now has a Directory property;
* now includes directory name in thrown exception;
* minor compatibility fixes;


## 1.9.113 - 4th June 2012

* Intel C/C++ 12 support;
* support for STLSOFT_COMPILE_VERBOSE; deprecation of _STLSOFT_COMPILE_VERBOSE;
* fixed unixstl::filesystem_traits::broken get_current_directory();
* fixed unixstl::filesystem_traits::broken invalid_file_handle_value();
* fixed unixstl::filesystem_traits::is_file() / is_directory() / is_link();
* numerous improvements to unixstl::filesystem_traits::glob_sequence;
* unixstl::readdir_sequence correction to elide sockets from search results;
* winstl/time/conversion_functions.h renaming (and deprecation) of non-standard C function names;
* stlsoft/internal/cccap/gcc.h:;
* added STLSOFT_GCC_VER;
* stlsoft/shims/access/string/std/exception.hpp:;
* strengthened contract of implementation function;
* stlsoft/stlsoft.h:;
* reworking of use of STLSOFT_COMPILE_VERBOSE; deprecation of _STLSOFT_COMPILE_VERBOSE;
* stlsoft/string/special_string_instance.hpp:;
* trivial change;
* stlsoft/util/std/library_discriminator.hpp:;
* unixstl/filesystem/filesystem_traits.hpp:;
* fixed broken get_current_directory();
* corrected return value of invalid_file_handle_value() : now returns -1, rather than 0;
* corrected inappropriate flag testing to identify files/directories/links;
* unixstl/filesystem/glob_sequence.hpp:;
* correct elision (or not) of dots directories, based on whether pattern contains wildcards and on whether matchPeriod is specified;
* fixed defect;
* simplified implementation, and now elides non-directory, non-file types (e.g. sockets);
* no longer specifies noSort by default;
* removed some dead code;
* clarified user-definable feature selection instructions;
* correct handling of UNIXSTL_GLOB_SEQUENCE_DONT_TRUST_MARK;
* changed internal API;
* corrected rarely encountered defect in eliding dots directories;
* fixed erroneous 1-param ctor;
* minor refactoring;
* unixstl/filesystem/readdir_sequence.hpp:;
* forward compatibility;
* correction for presence of sockets (non-Windows only);
* winstl/registry/reg_key.hpp:;
* const-correctness on REG_MULTI_SZ values;
* winstl/time/conversion_functions.h:;
* conversion of deprecated winstl__??? form to winstl_C_??? form;
* trivial formatting changes;
* added documentation markup;
* winstl/winstl.h:;
* Intel C/C++ 12 compatibility;


## 1.9.112 - 7th February 2012

* added winstl_C_format_message_strerror_a(), an analogue of strerror() for Windows API "error" codes;
* adjusted discrimination of exception-support macros, based on presence of GCC compiler's __EXCEPTIONS symbol;
* minor VC++ compatibility fix for stlsoft/shims/access/string/std/exception.hpp;
* stlsoft/internal/cccap/gcc.h:;
* stlsoft/shims/access/string/std/exception.hpp:;
* VC++-compatibility;
* winstl/error/error_functions.h:;


## 1.9.111 - 30th November 2011

* fix for GCC 4.5+ unixstl::filesystem_traits;
* unixstl/filesystem/filesystem_traits.hpp:;
* filesystem_traits::create_directory() 1-parameter overload now passes mode to 2-parameter overload;


## 1.9.110 - 25th November 2011

* fix for GCC 4.5+ unixstl::filesystem_traits;
* added result_code_type to both unixstl::system_traits and winstl::system_traits;
* correction(s)/enhancement(s) to which of MFCSTL's string access shim headers are automatically included;
* added discrimination of new pre-processor symbol PLATFORMSTL_NO_PLATFORM_NAMESPACE, to ease dependent library implementation;
* avoidance of false memory-leak reports in use of stlsoft::truncation_test;
* stlsoft/conversion/truncation_test.hpp:;
* workaround to avoid false memory-leak reports in certain circumstances (seen when using platformstl::file_lines);
* mfcstl/shims/access/string.hpp:;
* added inclusion for #include <mfcstl/shims/access/string/CException.hpp>;
* corrected inclusions to #include <mfcstl/shims/access/string/cwnd.hpp>;
* mfcstl/shims/access/string/cwnd.hpp:;
* corrected defects in definitions of CWnd-related overloads of c_str_len() shims;
* platformstl/platformstl.h:;
* added discrimination of PLATFORMSTL_NO_PLATFORM_NAMESPACE;
* unixstl/filesystem/filesystem_traits.hpp:;
* fix for GCC 4.5+ issue (returning NULL for file-handle type (int));
* unixstl/system/system_traits.hpp:;
* added result_code_type (as we're trying to remove the presence of the misleading word "error" as much as possible);
* winstl/system/system_traits.hpp:;


## 1.9.109 - 13th August 2011

* added rbegin()/rend() to stlsoft::frequency_map<>;
* added push_n() to stlsoft::frequency_map<>;
* refactored throw statement(s) in terms of STLSOFT_THROW_X() throughout;
* added reset() method to stlsoft::shared_ptr<>;
* added various STLSoft deprecation macros;
* added is_path_rooted(), is_path_absolute(), and is_path_UNC() methods to unixstl::filesystem_traits<>;
* added two-parameters overloads of is_path_rooted(), is_path_absolute(), and is_path_UNC() methods to winstl::filesystem_traits<>;
* include/winstl/error/error_functions.h: substantial refactoring of format_message()-family of functions (and their C analogues);
* include/stlsoft/containers/frequency_map.hpp:;
* added push_n() (rudimentary implementation);
* trivial changes;
* added rbegin()/rend();
* include/stlsoft/conversion/truncation_cast.hpp:;
* include/stlsoft/error/throw_policies.hpp:;
* refactored throw statement(s) in terms of STLSOFT_THROW_X();
* include/stlsoft/functional/composite_predicates.hpp:;
* trivial formatting changes;
* documentation changes;
* include/stlsoft/smartptr/shared_ptr.hpp:;
* added reset() method;
* include/stlsoft/stlsoft.h:;
* added STLSOFT_DECLARE_DEPRECATION();
* added STLSOFT_DECLARE_DEPRECATION_MESSAGE();
* added STLSOFT_DECLARE_FUNCTION_DEPRECATION();
* added STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF();
* added STLSOFT_DECLARE_MACRO_DEPRECATION();
* added STLSOFT_DECLARE_MACRO_DEPRECATION_IN_FAVOUR_OF();
* include/stlsoft/string/string_view.hpp:;
* include/comstl/collections/enumeration_policies.hpp:;
* include/comstl/error/bad_interface_cast.hpp:;
* include/comstl/string/bstr.hpp:;
* include/comstl/util/value_policies.hpp:;
* include/comstl/util/variant.hpp:;
* include/rangelib/algorithms.hpp:;
* include/rangelib/integral_range.hpp:;
* include/unixstl/filesystem/directory_functions.hpp:;
* "safe string" compatibility;
* include/unixstl/filesystem/filesystem_traits.hpp:;
* added is_path_rooted() method;
* added is_path_absolute() method;
* added is_path_UNC() method;
* widestring uses iswalpha();
* simplification/separation of Windows-emulation code;
* corrected maximum-path length calculation(s);
* include/unixstl/system/system_traits.hpp:;
* added implementations of str_n_compare_no_case() when emulating UNIX on Windows;
* include/winstl/error/error_desc.hpp:;
* reimplemented to new overload of format_message(), specifying flags to more precisely control behaviour;
* use of FORMAT_MESSAGE_IGNORE_INSERTS to resolve strings with inserts;
* application of new STLSoft deprecation features;
* include/winstl/error/error_functions.h:;
* renamed winstl_C_fmtmsg_find_last_good_a/w__ to winstl_C_fmtmsg_elide_message_a/w_;
* added winstl_C_format_message_from_module_to_allocated_buffer_a();
* added winstl_C_format_message_from_module_to_allocated_buffer();
* added new overload of format_message();
* applying new deprecation macros;
* conditional elision of period;
* deprecated functions;
* reimplementing in terms of new functions;
* added winstl_C_FormatMessageA_INVOKE_for_alloc_();
* added winstl_C_FormatMessageW_INVOKE_for_alloc_();
* winstl_C_FormatMessageA_INVOKE_in_buffer_();
* winstl_C_FormatMessageW_INVOKE_in_buffer_();
* include/winstl/error/exceptions.hpp:;
* uses new format_message() function(s);
* include/winstl/filesystem/directory_functions.hpp:;
* include/winstl/filesystem/file_path_buffer.hpp:;
* trivial change;
* include/winstl/filesystem/filesystem_traits.hpp:;
* added two-parameter overload of is_path_absolute();
* added two-parameter overload of is_path_rooted();
* added two-parameter overload of is_path_UNC();
* refactored internal implementation methods;
* include/winstl/filesystem/memory_mapped_file.hpp:;
* VC++ 9 compatibility;
* corrected behaviour (and updated class invariant) for non-exception compilation;
* now initialises m_lastStatusCode, so can be used in invariant;
* removed all possible uses of word 'error' and replaced with 'status code';
* include/winstl/shims/access/string/time.hpp:;
* avoiding warnings (due to compiler not being able to see that STLSOFT_THROW_X() actually throws an exception, so the subsequent return is fatuous);
* include/winstl/system/system_traits.hpp:;
* pedantic change from HINSTANCE to HMODULE;
* include/winstl/winstl.h:;
* now issues #error if compiling with WIN64 defined absent definition of _WIN64;


## 1.9.108 - 31st January 2011

* changed erroneously named new unixstl::/winstl::filesystem_traits method's name from invalid_handle_value() to invalid_file_handle_value();
* added third, defaulted, template parameter to stlsoft::frequency_map for specification of predicate;
* include/stlsoft/containers/frequency_map.hpp:;
* added third, defaulted, template parameter, allowing specification of predicate;
* include/unixstl/filesystem/filesystem_traits.hpp:;
* changed erroneously named new method's name from invalid_handle_value() to invalid_file_handle_value();
* include/winstl/filesystem/filesystem_traits.hpp:;


## 1.9.107 - 30th January 2011

* added data() member to stlsoft::multibyte2wide and stlsoft::wide2multibyte;
* added data() member to winstl::multibyte2wide and winstl::wide2multibyte;
* improved performance of of c_str_len(_a|_w)() shim overloads of stlsoft::multibyte2wide and stlsoft::wide2multibyte;
* improved performance of of c_str_len(_a|_w)() shim overloads of winstl::multibyte2wide and winstl::wide2multibyte;
* added equal() method and operator ==/!=() non-member functions to unixstl::memory_mapped_file;
* added equal() method and operator ==/!=() non-member functions to winstl::memory_mapped_file;
* added non-member unixstl::swap() function for unixstl::memory_mapped_file;
* added non-member platformstl::swap() function for platformstl::memory_mapped_file;
* changed definition of unixstl::memory_mapped_file::size_type to be size_t;
* added invalid_handle_value() method to unixstl::filesystem_traits<>;
* added invalid_handle_value() method to winstl::filesystem_traits<>;
* added added get_file_size(stat_data_type const&) and get_file_size(stat_data_type const*) overloads to unixstl::filesystem_traits<>;
* added added get_file_size(stat_data_type const&) and get_file_size(stat_data_type const*) overloads to winstl::filesystem_traits<>;
* reduced dependencies on other string access shim overloads in winstl::error_desc;
* stlsoft/collections/associative_mapped_type_detector.hpp:;
* stlsoft/collections/collections.hpp:;
* stlsoft/containers/array_policies.hpp:;
* stlsoft/string/char_traits.hpp:;
* stlsoft/util/std/algorithm.hpp:;
* stlsoft/exceptions/active_end_iterator_exhaustion.hpp:;
* stlsoft/exceptions/contract_violation.hpp:;
* stlsoft/exceptions/external_iterator_invalidation.hpp:;
* stlsoft/exceptions/iteration_interruption.hpp:;
* stlsoft/exceptions/unrecoverable.hpp:;
* stlsoft/function_adaptors/ref2ptr.hpp:;
* stlsoft/functional/access_predicates.hpp:;
* trivial formatting changes;
* stlsoft/conversion/char_conversions.hpp:;
* added data() member;
* added size() member, which returns length of contents, not length of buffer (was off by 1);
* improved performance of c_str_len(_a|_w)() shim overloads;
* stlsoft/iterators/c_str_inserter.hpp:;
* documentation improvement;
* comstl/interface/bad_interface_cast.hpp:;
* comstl/interface/interface_cast.hpp:;
* comstl/interface/interface_traits.hpp:;
* unixstl/filesystem/filesystem_traits.hpp:;
* added invalid_handle_value() method;
* added get_file_size(stat_data_type const&) and get_file_size(stat_data_type const*) overloads;
* unixstl/filesystem/memory_mapped_file.hpp:;
* adds equal() method;
* adds operator ==() non-member function;
* adds operator !=() non-member function;
* adds swap() non-member function (in unixstl namespace);
* size_type is not defined to be size_t, which affects only the case of a 32-bit architecture on which the compiler supports 64-bit integers; the effect is to move runtime failures to compile-time (since it's not possible to map a range of memory whose size exceeds 32-bits on a 32-bit system);
* unixstl/synch/exceptions.hpp:;
* winstl/clipboard/exceptions.hpp:;
* winstl/control_panel/exceptions.hpp:;
* winstl/registry/defs.hpp:;
* winstl/registry/exceptions.hpp:;
* winstl/registry/shared_handles.hpp:;
* winstl/shell/memory_functions.h:;
* winstl/synch/exceptions.hpp:;
* winstl/synch/functions.hpp:;
* winstl/time/format_functions.h:;
* winstl/toolhelp/exceptions.hpp:;
* winstl/toolhelp/sequence_value_traits.hpp:;
* winstl/conversion/char_conversions.hpp:;
* winstl/error/error_desc.hpp:;
* reduced the amount of dependencies on other string access shim overloads;
* winstl/filesystem/filesystem_traits.hpp:;
* winstl/filesystem/memory_mapped_file.hpp:;
* added equal() method, and operator ==/!= non-member operators;
* added swap() in winstl namespace;


## 1.9.106 - 28th December 2010

* workaround for Intel compile error;
* include/winstl/error/exceptions.hpp:;


## 1.9.105 - 27th December 2010

* several new minor facilities in stlsoft::frequency_map;
* improved compiler-compatibility in stlsoft::multibyte2wide and stlsoft::wide2multibyte;
* WinSTL now recognises Win64 architecture when _WIN64 is defined even when WIN64 is not;
* stlsoft/containers/frequency_map.hpp:;
* added member function operator +=();
* added non-member function operator +();
* added total() method;
* added class invariant and enforcements;
* stlsoft/conversion/char_conversions.hpp:;
* GCC compatibility;
* stlsoft/shims/access/string/std/exception.hpp:;
* suppressed trivial unused warning;
* unixstl/filesystem/path.hpp:;
* minor refactoring, to avoid use of str_n_copy() and str_cat();
* unixstl/filesystem/readdir_sequence.hpp:;
* refactored to remove use of str_n_copy();
* winstl/filesystem/path.hpp:;
* trivial refactoring;
* winstl/window/functions.h:;
* VC++/-Wp64 warning suppression;
* winstl/winstl.h:;
* now recognises _WIN64 (without WIN64) when defining architecture as WINSTL_OS_IS_WIN64, and emits a pragma message nag (for supporting compilers);


## 1.9.104 - 22nd November 2010

* refactored wide string exception string access shim functions, to avoid so-called "deprecated" (standard) functions when using VC++;
* expanded internal buffers of shim strings for exception string access shims, from 10 to 100;
* include/stlsoft/shims/access/string/std/exception.hpp:;
* refactored wide-string string access shim functions, to avoid so-called "deprecated" (standard) functions when using VC++;


## 1.9.103 - 21st November 2010

* changed mechanism of discriminating Dinkumware standard library versions;
* added typedefs for path_a and path_w to introduce them into the platformstl namespace;
* include/platformstl/filesystem/path.hpp:;
* include/stlsoft/util/std/library_discriminator.hpp:;
* changed mechanism of discriminating Dinkumware standard library versions: for versions with VC++ 7.0+ the library pre-processor symbol _CPPLIB_VER is the trusted authority;


## 1.9.102 - 8th November 2010

* added wide string string access shims for std::exception;
* fixed infinite-recursion defects in ambient shim function definitions;
* other compatibility fixes;
* include/stlsoft/shims/access/string/std/exception.hpp:;
* include/stlsoft/util/std/library_discriminator.hpp:;
* fixed VC9 (in)compatibility (which occurred only when including <functional> *before* STLSoft header files);
* include/winstl/error/error_functions.h:;
* fixed incorrectly specified obsolete symbols;


## 1.9.101 - 30th September 2010

* stlsoft::transform_iterator can now support transformation to types that do not support default construction;
* fixed defect in stlsoft::transform_iterator;
* platformstl::basic_file_lines refactored, and exception-safety enhanced;
* winstl::memory_mapped_file refactored in preparation for substantial enhancement in 1.10; also no longer supports compilers that do not have native 64-bit integers;
* stlsoft/iterators/transform_iterator.hpp:;
* can now support transformation to types that do not support default construction;
* fixed nasty as anything defect in decrement operator;
* stlsoft/string/cstring_functions.hpp:;
* string_dup now responds robustly when out of memory used with a compiler that doesn't throw bad_alloc;
* stlsoft/string/simple_string.hpp:;
* string_traits<> specialisation for basic_simple_string now works with any basic_simple_string<C, T, A> specialisation permutation, rather than just basic_simple_string<C>;
* fix to defect in assign(cc*, size_t);
* platformstl/filesystem/file_lines.hpp:;
* trivial changes, ready for 1.10 changes;
* simplified refactoring, readying for 1.10;
* exception-safety correction;
* getting ready for major refactoring in 1.10;
* winstl/error/error_functions.h:;
* added character-encoding independent symbols;
* conversion of deprecated winstl__??? form to winstl_C_??? form;
* winstl/filesystem/memory_mapped_file.hpp:;
* no longer supports compilers that do not have native 64-bit integers;
* final refactoring, ready for splitting in STLSoft 1.10;
* now allows for offset+requestSize for both 32-bit and 64-bit operation;
* benign change of casting syntax, in order to support forthcoming separation into (C) source files in STLSoft 1.10;
* winstl/system/console_functions.h:;
* benign changes to winstl_C_get_console_width() to aid debugging;
* winstl/winstl.h:;
* added INVALID_SET_FILE_POINTER;


## 1.9.100 - 12th August 2010

* added stlsoft/iterators/common/string_concatenation_flags.hpp;
* string_concatenator_iterator now strictly skips separator insertion for empty elements if no flags are specified, and always inserts separator if string_concatenation_flags::AlwaysSeparate is specified;
* added performance_counter_init::get_period_and_restart() method;
* added STLSOFT_CC_CDECL_VALUE, STLSOFT_CC_FASTCALL_VALUE, STLSOFT_CC_STDCALL_VALUE;
* special_string_instance now uses atomic_int_type;
* string_tokeniser iterator dereference operator changed to disallow return of mutable instance;
* string_view has improved comparison algorithm;
* added 3-, 4-, and 5-parameter overloads of stlsoft::minimum() and stlsoft::maximum();
* various fixes and enhancements to platformstl::file_lines;
* added size() and empty() methods to winstl::environment_variable;
* implemented winstl::system_traits::str_n_compare_no_case();
* stlsoft/algorithms/pod.hpp:;
* refactored, to remove inappropriate constraints;
* stlsoft/iterators/common/string_concatenation_flags.hpp:;
* stlsoft/iterators/string_concatenator_iterator.hpp:;
* now strictly skips separator insertion for empty elements if no flags are specified, and always inserts separator if string_concatenation_flags::AlwaysSeparate is specified;
* stlsoft/performance/performance_counter_init.hpp:;
* added get_period_and_restart() method;
* stlsoft/stlsoft.h:;
* added STLSOFT_CC_CDECL_VALUE;
* added STLSOFT_CC_FASTCALL_VALUE;
* added STLSOFT_CC_STDCALL_VALUE;
* stlsoft/string/special_string_instance.hpp:;
* minor change to avoid possible undefined-behaviour;
* stlsoft/string/string_tokeniser.hpp:;
* iterator dereference operator changed to disallow return of mutable instance;
* stlsoft/string/string_view.hpp:;
* improved comparison algorithm;
* performance improvement in equal(class_type const&) method;
* stlsoft/util/constraints.hpp:;
* compiler compatibility;
* compatibility;
* workaround for pedantic warnings;
* stlsoft/util/minmax.hpp:;
* 3-, 4-, and 5-parameter overloads;
* comstl/util/rot_functions.h:;
* trivial commenting changes;
* platformstl/filesystem/file_lines.hpp:;
* 64-bit compatibility;
* corrects the determination of whether to discard the mapping to work on the first non-empty string, since it will fault if the first line in a mapped file is empty but any others are not;
* conversion constructor is now explicit;
* added private declaration of constructor template to prevents the conversion constructor from being invoked on an instance of a different specialisation;
* allows wider range of string types to be used, in particular those that are copy-constructible but do not provide assign() methods;
* unixstl/dl/module.hpp:;
* includes STLSoft's main shims header, to at least allow GCC to see std::string arguments without hassle;
* added typedefs to make compatible with get_module_handle() shim (not yet complete for UNIXSTL);
* surrounding template methods with #ifdefs;
* throw() for unload() method(s);
* unixstl/filesystem/filesystem_traits.hpp:;
* GCC (on Windows) compatibility;
* added missing member constant pathComparisonIsCaseSensitive to specialisations;
* unixstl/filesystem/path.hpp:;
* ensures push_ext() is wide-string compatible;
* winstl/dl/module.hpp:;
* documentation markup;
* winstl/filesystem/absolute_path.hpp:;
* winstl/filesystem/current_directory.hpp:;
* winstl/system/module_directory.hpp:;
* winstl/system/module_filename.hpp:;
* winstl/filesystem/filesystem_traits.hpp:;
* winstl/filesystem/path.hpp:;
* winstl/system/console_functions.h:;
* winstl__get_console_width() => winstl_C_get_console_width();
* winstl__get_console_window() => winstl_C_get_console_window();
* minor improvements to use of casts;
* winstl/system/environment_variable.hpp:;
* added size() method;
* added empty() method;
* winstl/system/searchpath_sequence.hpp:;
* winstl/system/system_directory.hpp:;
* added atomic_int_type;
* winstl/system/system_traits.hpp:;
* implementation(s) of str_n_compare_no_case();
* winstl/system/windows_directory.hpp:;
* winstl/winstl.h:;
* added ws_intptr_t;
* added ws_sintptr_t;
* added ws_uintptr_t;


## 1.9.99 - 21st June 2010

* added filesystem_traits::str_fs_compare() (UNIXSTL & WinSTL);
* added filesystem_traits::str_fs_n_compare() (UNIXSTL & WinSTL);
* added str_n_compare_no_case declaration to system_traits (UNIXSTL & WinSTL);
* added assoc_select_first() and assoc_select_second() creator functions for associative_select_iterator;
* incorporated Manfred Ehrhart's fixes for associative_select_iterator;
* Borland/GCC-compatibility fixes;
* GCC-compatibility fixes;
* nullptr support correction for VC++;
* various minor fixes;
* stlsoft/error/error_desc.hpp:;
* stlsoft/string/special_string_instance.hpp:;
* stlsoft/filesystem/read_line.hpp:;
* required disambiguation, via separating readers from implementation;
* stlsoft/internal/cccap/msvc.h:;
* stlsoft/iterators/associative_select_iterator.hpp:;
* added assoc_select_first() function;
* added assoc_select_second() function;
* removed the need to be explicit, to allow for assignment-syntax initialisation;
* incorporate (after inexcusable delay) Manfred Ehrhart's fixes, addressing inappropriate member type and defect in select_second();
* unixstl/filesystem/directory_functions.hpp:;
* improved documentation for remove_directory_recurse();
* unixstl/filesystem/filesystem_traits.hpp:;
* added filesystem_traits::str_fs_compare();
* added filesystem_traits::str_fs_n_compare();
* unixstl/system/system_traits.hpp:;
* added str_n_compare_no_case declaration to system_traits;
* winstl/conversion/char_conversions.hpp:;
* winstl/filesystem/directory_functions.hpp:;
* winstl/filesystem/filesystem_traits.hpp:;
* winstl/filesystem/findvolume_sequence.hpp:;
* adds missing inclusion of shims header file(s);
* winstl/system/system_traits.hpp:;
* documentation markup;


## 1.9.98 - 7th June 2010

* added range overload of stlsoft::read_line(), so can read lines from an iterator range;
* added nullptr (C++0x) support for VC++ 10;
* added swap() method to stlsoft::basic_shim_string;
* added 3, 4, 5, and 6-split overloads to stlsoft::split();
* added sized-string ctor, data() and size() methods, and string access shims (to simplify xTests-based unit-testing, if nothing else) to stlsoft::exception_string;
* added VARIANT_BOOL overload to comstl::method_cast();
* added platformstl::file_lines empty() method;
* separated PlatformSTL's atomic types into separate file platformstl/synch/atomic_types.h;
* separated UNIXSTL's atomic types into separate file unixstl/synch/atomic_types.h;
* separated WinSTL's atomic types into separate file winstl/synch/atomic_types.h;
* fixed winstl::memory_mapped_file to handle case where an offset is specified but there are 0 remaining bytes in the file to be mapped at that location: constructs an instance with 0 size;
* fixed potential memory leak of format-message-string if windows_exception creation throws an exception;
* moved COMSTL_CCH_GUID to comstl/comstl.h from comstl/shims/access/string/guid.hpp;
* adjusted winstl::drophandle_sequence for Win64 compatibility;
* adjusted winstl::version_info for Win64 compatibility;
* various components no longer rely on operator += of exception_string type, in preparation for 1.10 versions;
* stlsoft/containers/frequency_map.hpp:;
* documentation markup;
* stlsoft/error/error_desc.hpp:;
* forwards and backwards compatibility with basic_shim_string;
* stlsoft/filesystem/read_line.hpp:;
* added range overload of read_line();
* stlsoft/internal/cccap/msvc.h:;
* stlsoft/smartptr/ref_ptr.hpp:;
* formatting;
* stlsoft/string/shim_string.hpp:;
* stlsoft/string/shim_string_vc5_.hpp:;
* added swap() method;
* stlsoft/string/split_functions.hpp:;
* added 5 and 6 split overloads;
* added 3 and 4 split overloads;
* stlsoft/util/exception_string.hpp:;
* removed all mutating methods and several constructors, to simplify exception_string: all dependent code should now use exception_string_creator;
* added sized-string constructor;
* string access shims (useful for unit-testing, if nothing else);
* added data();
* now all member and non-member functions are defined in terms of char_type;
* added size() method;
* stlsoft/util/forward_enums.hpp:;
* changed all double underscores;
* comstl/comstl.h:;
* added COMSTL_PTR_2_REF();
* comstl/conversion/interface_cast.hpp:;
* comstl/conversion/method_cast.hpp:;
* added VARIANT_BOOL overload;
* comstl/error/excepinfo_functions.h:;
* comstl/shims/access/string/variant.hpp:;
* comstl/util/variant.hpp:;
* bstr_functions.h -> BSTR_functions.h;
* comstl/shims/access/string/guid.hpp:;
* comstl/string/bstr.hpp:;
* comstl/util/guid.hpp:;
* adds missing include (to stlsoft/util/std_swap.hpp);
* platformstl/filesystem/file_lines.hpp:;
* added empty() method;
* platformstl/synch/atomic_functions.h:;
* corrected include guard symbols;
* platformstl/synch/atomic_types.h:;
* unixstl/error/exceptions.hpp:;
* no longer relies on operator += of exception_string type, in preparation for 1.10 versions;
* unixstl/synch/atomic_functions.h:;
* unixstl/synch/atomic_types.h:;
* winstl/dl/dl_call.hpp:;
* winstl/error/exceptions.hpp:;
* preparation for STLSoft 1.10;
* whitespace;
* fixed potential memory leak if exception-creation throws an exception;
* winstl/filesystem/memory_mapped_file.hpp:;
* now handles case where an offset is specified but there are 0 remaining bytes in the file to be mapped at that location: constructs an instance with 0 size;
* winstl/performance/threadtimes_counter.hpp:;
* winstl/system/system_version.hpp:;
* winstl/shell/drophandle_sequence.hpp:;
* winstl/system/version_info.hpp:;
* Win64 compatibility;
* winstl/synch/atomic_functions.h:;
* winstl/synch/atomic_types.h:;
* winstl/synch/spin_mutex.hpp:;
* atomic_int_type is now winstl::atomic_int_t, rather than ws_sint32_t;


## 1.9.97 - 4th April 2010

* added stlsoft::copy_preinc() and stlsoft::copy_postinc() algorithms;
* added str_set() method to unixstl::/winstl::system_traits;
* added unixstl/shims/conversion/to_uint64/stat.hpp;
* added missing widestring specialisation of inetstl::filesystem_traits::is_path_name_separator();
* stlsoft::basic_error_desc synthesises widestring functionality if wcserror() is not available;
* exposes widestring version of platformstl::system_traits from UNIXSTL;
* comstl::variant compatibility with exception-support disabled;
* removed erroneous definitions of strtol(), strtoul(), strtod();
* added missing 'mode' parameter to unixstl::module::load(), and uses 'mode' parameter passed to constructor template;
* typename corrections to platformstl::basic_file_path_buffer and platformstl::basic_path;
* improved discrimination of Visual C++ 9 / 10;
* fixed defective arithmetic in unixstl::/winstl::memory_mapped_file;
* refactored implementation of winstl::reg_key::create_key() to avoid infinite loop faults;
* stlsoft/algorithms/debug.hpp:;
* copy_preinc();
* copy_postinc();
* stlsoft/error/error_desc.hpp:;
* synthesises widestring functionality - in terms of strerror() - if not available as wcserror (or "safe string" equivalent);
* stlsoft/std/cstdlib.hpp:;
* removed erroneous definitions of strtol(), strtoul(), strtod(): they used string access shims to elicit the string form of their arguments, and returned a pointer into the parsed string (which may no longer exist by the time the function returns);
* added strtol(char const*, ...) and strtol(wchar_t const*, ...);
* added strtoul(char const*, ...) and strtoul(wchar_t const*, ...);
* added strtod(char const*, ...) and strtod(wchar_t const*, ...);
* stlsoft/util/std/library_discriminator.hpp:;
* better discrimination of VC++ 9 & 10;
* comstl/collections/enumerator_sequence.hpp:;
* minor warning workaround;
* comstl/util/variant.hpp:;
* compatibility with exception-support disabled;
* inetstl/filesystem/filesystem_traits.hpp:;
* added missing is_path_name_separator for wide specialisation;
* platformstl/filesystem/file_path_buffer.hpp:;
* platformstl/filesystem/path.hpp:;
* correct use of typename to indicate dependent types in default template arguments;
* platformstl/system/system_traits.hpp:;
* exposes wide version from UNIXSTL;
* unixstl/dl/module.hpp:;
* added missing 'mode' parameter to load();
* used 'mode' parameter passed to constructor template;
* unixstl/filesystem/memory_mapped_file.hpp:;
* fixed defective arithmetic when validating non-0 request size;
* unixstl/filesystem/path_functions.hpp:;
* refactored implementation;
* unixstl/shims/conversion/to_uint64/stat.hpp:;
* unixstl/synch/atomic_functions.h:;
* unixstl/synch/util/features.h:;
* preparation for future refinement;
* unixstl/system/system_traits.hpp:;
* str_set() method;
* other widestring compatibility changes;
* winstl/filesystem/memory_mapped_file.hpp:;
* winstl/filesystem/path_functions.hpp:;
* minor restructuring;
* winstl/registry/reg_key.hpp:;
* refactored implementation of create_key() to avoid infinite loop fault in case of passing string types of non-matching character encodings;
* winstl/system/system_traits.hpp:;


## 1.9.96 - 10th March 2010

* Visual C++ 10 compatibility;
* include/stlsoft/internal/cccap/msvc.h:;
* VC++ 10 compatibility;
* include/stlsoft/stlsoft.h:;
* Visual C++ 10 support;
* include/stlsoft/util/std/iterator_helper.hpp:;
* added support for Dinkumware 10 (as well as making explicit support for Dinkumware 8 & 9);
* include/stlsoft/util/std/library_discriminator.hpp:;
* refactored Dinkumware detection, to discriminate 8, 9 and 10;


## 1.9.95 - 7th March 2010

* minor interface modifications to comstl::com_exception;
* include/comstl/error/exceptions.hpp:;
* added get_hr();
* deprecated hr();


## 1.9.94 - 5th March 2010

* corrected omission of inline from swap for unixstl::memory_mapped_file;
* corrected omission of inline from swap for winstl::memory_mapped_file;
* include/unixstl/filesystem/memory_mapped_file.hpp:;
* include/winstl/filesystem/memory_mapped_file.hpp:;


## 1.9.93 - 15th February 2010

* STLSOFT_CF_NAMESPACE_SUPPORT is now only defined in C++ compilation units;
* added WINSTL_CONST_MAX_PATH, which is now used instead of _MAX_PATH throughout winstl;
* include/stlsoft/internal/cccap/borland.h:;
* include/stlsoft/internal/cccap/como.h:;
* include/stlsoft/internal/cccap/dmc.h:;
* include/stlsoft/internal/cccap/gcc.h:;
* include/stlsoft/internal/cccap/intel.h:;
* include/stlsoft/internal/cccap/msvc.h:;
* include/stlsoft/internal/cccap/mwerks.h:;
* include/stlsoft/internal/cccap/unknown.h:;
* include/stlsoft/internal/cccap/vectorc.h:;
* include/stlsoft/internal/cccap/watcom.h:;
* include/comstl/error/errorinfo_desc.hpp:;
* cast change;
* include/winstl/winstl.h:;
* added WINSTL_CONST_MAX_PATH;
* include/winstl/filesystem/file_path_buffer.hpp:;
* include/winstl/filesystem/filesystem_traits.hpp:;
* include/winstl/filesystem/findvolume_sequence.hpp:;
* include/winstl/filesystem/path.hpp:;
* include/winstl/shell/browse_for_folder.hpp:;
* include/winstl/shell/drophandle_sequence.hpp:;
* include/winstl/shell/file_operations.hpp:;
* include/winstl/system/searchpath_sequence.hpp:;
* include/winstl/system/system_traits.hpp:;
* include/winstl/system/version_info.hpp:;
* now uses WINSTL_CONST_MAX_PATH;


## 1.9.92 - 11th February 2010

* added inetstl::filesystem_traits<>::is_path_name_separator();
* inetstl/filesystem/filesystem_traits.hpp:;
* added is_path_name_separator();


## 1.9.91 - 2nd February 2010

* introducing unixstl::/winstl::remove_directory_recurse() into platformstl namespace;
* removal of dependency on so-called "unsafe" string functions;
* elimination of calls to memcpy() in path classes;
* throwing of exception in make_absolute() if failed to get full path;
* platformstl/filesystem/directory_functions.hpp:;
* unixstl/filesystem/path.hpp:;
* elimination of calls to memcpy();
* winstl/filesystem/directory_functions.hpp:;
* winstl/filesystem/path.hpp:;


## 1.9.90 - 21st January 2010

* fixed defect in unixstl::filesystem_traits<>::get_full_path_name() when passed ".";
* header ordering workaround for GCC 3.4's strange COM headers on Windows;
* include/unixstl/filesystem/filesystem_traits.hpp:;
* fixed defect in get_full_path_name() when passed ".";
* include/winstl/winstl.h:;
* header ordering, for GCC 3.4;


## 1.9.89 - 19th January 2010

* include/stlsoft/error/error_desc.hpp:;
* fixed defective stream inserter definition ACESTL:;
* include/acestl/reactor/custom_event_handler.hpp:;
* corrected warning suppression push-pop UNIXSTL:;
* include/unixstl/filesystem/filesystem_traits.hpp:;
* include/unixstl/filesystem/glob_sequence.hpp:;
* include/unixstl/filesystem/path_functions.hpp:;
* include/unixstl/filesystem/readdir_sequence.hpp:;
* include/unixstl/system/system_traits.hpp:;
* safe string compatibility;


## 1.9.88 - 12th January 2010

* stlsoft/internal/cccap/unknown.h:;
* changed to "modern" form of feature discrimination mechanisms;
* stlsoft/conversion/truncation_test.hpp:;
* truncation_test is now a function template (rather than a macro to an internal function);
* stlsoft/internal/cccap/msvc.h:;
* C compatibility fixes;
* stlsoft/util/std/iterator_helper.hpp:;
* compatibility between reverse_iterator and const_reverse_iterator COMSTL:;
* comstl/comstl.h:;
* comstl/error/errorinfo_functions.h:;
* compatibility with GCC 3.4;
* comstl/util/rot_functions.h:;
* conversion of deprecated comstl__??? form to comstl_C_??? form;
* comstl/util/variant.hpp:;
* added ctors for unsigned integral types;
* full handling of integers MFCSTL:;
* mfcstl/shims/access/string/cwnd.hpp:;
* removing use of reserved symbols UNIXSTL:;
* unixstl/filesystem/file_path_buffer.hpp:;
* added max_size() static method;
* unixstl/filesystem/path.hpp:;
* changed max_size() method to be static WinSTL:;
* winstl/controls/listview_sequence.hpp:;
* introduction of lvs_string_t from global namespace (where it should not be defined) to the winstl namespace (where it should be);
* winstl/error/exceptions.hpp:;
* added winstl::access_exception;
* winstl/filesystem/file_path_buffer.hpp:;
* winstl/filesystem/findfile_sequence.hpp:;
* added throwOnAccessFailure search flag, along with supporting code;
* winstl/filesystem/path.hpp:;
* changed max_size() method to be static;
* winstl/performance/threadtimes_counter.hpp:;
* refactored in preparation of throwing of exceptions when timing information cannot be elicited;
* winstl/shims/access/string/HWND.hpp:;
* removing use of reserved symbols;
* winstl/winstl.h:;
* added MAKEINTRESOURCEA;
* added MAKEINTRESOURCEW;


## 1.9.87 - 11th August 2009

* trivial formatting changes;


## 1.9.86 - 24th July 2009

* include/acestl/acestl.hpp:;
* include/atlstl/atlstl.hpp:;
* include/comstl/comstl.h:;
* include/dotnetstl/dotnetstl.hpp:;
* include/inetstl/inetstl.h:;
* include/mfcstl/mfcstl.hpp:;
* include/unixstl/unixstl.h:;
* include/winstl/error/error_desc.hpp:;
* include/winstl/winstl.h:;
* include/wtlstl/wtlstl.hpp:;
* minor documentation change STLSoft:;
* include/stlsoft/functional/method_adaptors.hpp:;
* thiscall overloads of mem_fun_ref() and mem_fun_ref_void();
* include/stlsoft/internal/cccap/borland.h:;
* include/stlsoft/internal/cccap/como.h:;
* include/stlsoft/internal/cccap/dmc.h:;
* include/stlsoft/internal/cccap/mwerks.h:;
* include/stlsoft/internal/cccap/vectorc.h:;
* include/stlsoft/internal/cccap/watcom.h:;
* added compiler feature symbol STLSOFT_CF_THISCALL_SUPPORTED;
* include/stlsoft/internal/cccap/gcc.h:;
* include/stlsoft/internal/cccap/msvc.h:;
* trivial formatting changes;
* include/stlsoft/internal/cccap/intel.h:;
* changed compiler discrimination features to STLSoft 1.10 mode;
* include/stlsoft/smartptr/scoped_handle_borland_.hpp:;
* Borland 5.5(.1) compatibility PlatformSTL:;


## 1.9.85 - 16th June 2009

* added merge() and swap() to stlsoft::frequence_map class template;
* winstl::listview_sequence::value_type::string_type (aka lvs_string_t) is now overrideable via the preprocessor, in preparation for future expansion of flexibility;
* atlstl/window/enhanced_window.hpp:;
* refactored child dialog handle elicitation to single private method, in preparation of future increased flexibility;
* stlsoft/containers/frequency_map.hpp:;
* added merge() method, which adds the entries and counts to the map;
* added swap();
* changed default count type to unsigned int for VC++ pre-7.0, to avoid incompatibilities with other libraries;
* stlsoft/error/error_desc.hpp:;
* nothrow on get_description() and c_str();
* winstl/controls/listview_sequence.hpp:;
* lvs_string_t may now be overridden via the pre-processor, in preparation for future expansion of flexibility;


## 1.9.84 - 23rd May 2009

* fixed defect in winstl::basic_reg_key::set_value() for REG_MULTI_SZ values (widestring only);
* "safe string" library and widestring support for stlsoft::basic_error_desc;
* various 64-bit LP64 compatibility changes;
* include/comstl/comstl.h:;
* documentation enhancements;
* include/stlsoft/error/error_desc.hpp:;
* "safe string" library support;
* widestring support;
* include/stlsoft/memory/auto_buffer.hpp:;
* include/stlsoft/string/string_traits.hpp:;
* include/stlsoft/util/integral_printf_traits.hpp:;
* include/stlsoft/util/limit_traits.h:;
* include/stlsoft/util/sign_traits.hpp:;
* 64-bit (LP64) compatibility;
* include/winstl/registry/reg_key.hpp:;
* fixed defect in set_value_() overload for REG_MULTI_SZ values (widestring only);


## 1.9.83 - 19th May 2009

* fixed defects in winstl::basic_reg_value::value_sz()/value_multi_sz();
* fixed defects in exception-safety in winstl::basic_reg_value and winstl::basic_reg_key;
* various minor fixes and documentation mods;
* include/winstl/registry/reg_key.hpp:;
* corrected exception-safety defect (by reversing the order of m_name and m_hkey);
* added required dependency on <functional>;
* documentation simplification;
* include/winstl/registry/reg_traits.hpp:;
* added reg_dup_key();
* deprecated key_dup();
* linearising behaviour between operating systems;
* tightening type-conversions;
* include/winstl/registry/reg_value.hpp:;
* modifications to value_multi_sz() and value_sz() to avoid possible race conditions (with registry changes made by other processes);


## 1.9.82 - 15th May 2009

* added winstl::reg_traits<>::reg_delete_tree();
* added IOStreams compatibility for winstl::findfile_sequence::value_type;
* include/winstl/filesystem/findfile_sequence.hpp:;
* added compatibility with IOStreams;
* include/winstl/registry/reg_traits.hpp:;
* added reg_delete_tree();


## 1.9.81 - 7th May 2009

* now recognises __func__, provided by Sun Pro, via STLSOFT_CF_func_SYMBOL_SUPPORT;
* abstracts __FUNCTION__ support to STLSOFT_FUNCTION_SYMBOL;
* include/stlsoft/internal/cccap/obsolete.h:;
* include/stlsoft/internal/cccap/sunpro.h:;
* added __func__ support detection;
* include/stlsoft/stlsoft.h:;
* added __func__ support detection, via STLSOFT_CF_func_SYMBOL_SUPPORT;
* added symbol for __FUNCTION__ or equivalent: STLSOFT_FUNCTION_SYMBOL;


## 1.9.80 - 6th May 2009

* now recognises support for variadic macros and #pragma once for later versions of Borland C/C++;
* SunPro compatibility improvements for UNIXSTL synchronisation components;
* fixes to defects in stlsoft::basic_simple_string at() and 5-parameter compare() methods;
* basic_path class templates (both UNIXSTL and WinSTL versions) now implement assignment operator differently to avoid possibilities of infinite loops (which can happen when a type with an opposing string encoding is used);
* correction to stlsoft::auto_buffer to ensure allocators are involved in swap() operations;
* correction to struct in_addr string access shims for compatibility with big-endian architectures;
* various changes for compatibility with "safe string" library;
* include/stlsoft/algorithms/std/alt.hpp:;
* "safe string" library compatibility (via a workaround that just ignores it wrt std::find());
* include/stlsoft/internal/cccap/borland.h:;
* STLSOFT_CF_PRAGMA_ONCE_SUPPORT support;
* STLSOFT_CF_SUPPORTS_VARIADIC_MACROS support;
* include/stlsoft/iterators/null_output_iterator.hpp:;
* suppression of compiler warning;
* include/stlsoft/memory/auto_buffer.hpp:;
* now swaps allocators;
* include/stlsoft/string/simple_string.hpp:;
* more "safe string" compatibility;
* fixed defective 5-parameter compare() method;
* fixed defect in non-mutating version of at(), whereby specifying the index == length did not throw, but returned a reference to the terminating nul character (which is what the subscript operator should do (and does do));
* include/stlsoft/string/split_functions.hpp:;
* trivial formatting change;
* include/inetstl/shims/access/string/std/in_addr.hpp:;
* use of ntohl(), so compatible with big-endian as well as little;
* compatibility with "safe string" library;
* include/unixstl/filesystem/path.hpp:;
* changed implementation of generic operator =() in order to avoid possibilities of infinite loops (which can happen when a type with an opposing string encoding is used);
* trivial documentation markup changes;
* include/unixstl/synch/process_mutex.hpp:;
* SunPro support (partially complete);
* include/unixstl/synch/thread_mutex.hpp:;
* include/winstl/filesystem/path.hpp:;


## 1.9.79 - 2nd May 2009

* UNIX compatibility for InetSTL;
* "safe string" library compatibility for InetSTL;
* include/inetstl/inetstl.h:;
* include/inetstl/error/exceptions.hpp:;
* include/inetstl/filesystem/filesystem_traits.hpp:;
* include/inetstl/filesystem/findfile_sequence.hpp:;
* include/inetstl/filesystem/ftpdir_sequence.hpp:;
* include/inetstl/filesystem/functionals.hpp:;
* include/inetstl/filesystem/searchspec_sequence.hpp:;
* include/inetstl/network/connection.hpp:;
* include/inetstl/network/session.hpp:;
* UNIX compatibility;
* include/inetstl/shims/access/string/std/in_addr.hpp:;
* compatibility with "safe string" library;


## 1.9.78 - 27th April 2009

* fixed serious defect in atlstl::copy_enumerator_impl::Reset();
* stlsoft::shared_ptr now works correctly if fails to allocate counter variable in conditions where exception handling is not supported;
* stlsoft::c_str_data_a(struct fm const*) now correctly handles case where tm pointer is NULL;
* corrected behaviour of get_environment_variable for both UNIXSTL and WinSTL system_traits traits classes;
* various compiler compatibility fixes;
* various documentation corrections;
* stlsoft/iterators/ostream_iterator.hpp:;
* documentation corrections;
* stlsoft/shims/access/string/std/time.hpp:;
* c_str_data_a(struct tm const* t) now correctly handles NULL tm pointer;
* stlsoft/smartptr/shared_ptr.hpp:;
* now correctly handles failure to allocate the shared counter, even when compiling absent exceptions;
* atlstl/automation/enumerators.hpp:;
* fixed defect in Reset() - which did nothing! - that was introduced in STLSoft 1.9.1-beta5 (!) upon transcription from the original, correct, Synesis Software proprietary source;
* minor documentation fixes;
* unixstl/filesystem/filesystem_traits.hpp:;
* removal of dependency of str(n)cpy()/wcs(n)cpy(), which causes VC++ 8+ to carp about "safety";
* unixstl/system/system_traits.hpp:;
* corrected behaviour of get_environment_variable();
* winstl/filesystem/memory_mapped_file.hpp:;
* CodeWarrior compatibility;
* winstl/system/system_traits.hpp:;


## 1.9.77 - 9th March 2009

* corrected invalid invariants in memory_mapped_file classes in UNIXSTL and WinSTL;
* include/unixstl/filesystem/memory_mapped_file.hpp:;
* fixed invalid invariant;
* include/winstl/filesystem/memory_mapped_file.hpp:;


## 1.9.76 - 6th March 2009

* added swap() methods to memory_mapped_file classes in UNIXSTL and WinSTL;
* corrected defect in VC++ detection of bad_alloc support (which only affects VC++ 6 or earlier);
* include/stlsoft/internal/cccap/msvc.h:;
* corrected detection of bad_alloc support;
* include/unixstl/filesystem/memory_mapped_file.hpp:;
* added swap() method, and std::swap() overload;
* include/winstl/filesystem/memory_mapped_file.hpp:;


## 1.9.75 - 26th February 2009

* tidied up COMSTL documentation;
* tidied up scoped_handle use in winstl::memory_mapped_file;
* added checks to detect at compile time accidental use of &stat_data with winstl::filesystem_traits<>::get_file_size();
* fixed defect in winstl::basic_reg_value::value_sz(), whereby the nul-terminator is included in the resultant string length;
* tidied up winstl::basic_path, and added max_size() method;
* tidied up winstl::basic_commandline_parser, added substring-constructor, and changed subscript operator to allow indexing (but not use) of the end element;
* include/comstl/collections/collection_sequence.hpp:;
* include/comstl/collections/enumeration_policies.hpp:;
* include/comstl/collections/enumerator_sequence.hpp:;
* include/comstl/util/value_policies.hpp:;
* enhanced documentation markup;
* include/winstl/filesystem/filesystem_traits.hpp:;
* added private method declarations to prevent accidental use of get_file_size(HANDLE) as if it was get_file_size(&stat_data);
* include/winstl/filesystem/memory_mapped_file.hpp:;
* tidied up use of scoped_handle for compilers that struggle with it;
* include/winstl/filesystem/path.hpp:;
* added max_size() method;
* minor documentation markup enhancements;
* added precondition enforcement onto push() method;
* moved implementation of push(char_type*) into push_() worker method, in preparation for using ptr+len in public methods;
* include/winstl/registry/reg_value.hpp:;
* fixed defect in value_sz() method, whereby the resultant string length erroneously included the nul-terminator;
* include/winstl/system/commandline_parser.hpp:;
* removed \brief documentation markup tags;
* added additional ctor, taking length;
* renamed all internal member types to have trailing underscore;
* changed subscript operator to be able to index (but not use) the end element;


## 1.9.74 - 13th February 2009

* further implementation of special Borland version of stlsoft::scoped_handle;
* further workarounds to Borland code generation defects in stlsoft::basic_simple_string and platformstl::basic_file_lines;
* include/stlsoft/smartptr/scoped_handle_borland_.hpp:;
* implementation for scoped_handle<void>;
* include/stlsoft/string/simple_string.hpp:;
* insertion of non-functioning code to cause Borland 6.1.x to generate correct code (in Pantheios, amongst others);
* include/platformstl/filesystem/file_lines.hpp:;
* workaround for Borland code generation defect;


## 1.9.73 - 3rd February 2009

* added partial support for Borland 5.9.x and 6.1.x; to support use of Borland with Pantheios;
* re-applied VC++ 7.1 workaround eroneously removed in 1.9.70;
* include/stlsoft/stlsoft.h:;
* support for Borland 5.9.x and 6.1.x;
* include/stlsoft/smartptr/scoped_handle.hpp:;
* proper support for Borland, via a separate implementation (in stlsoft/smartptr/scoped_handle_borland_.hpp);
* include/stlsoft/smartptr/scoped_handle_borland_.hpp:;
* include/winstl/filesystem/findfile_sequence.hpp:;
* workaround for VC++ 7.1 defect (requiring length() to return size_t, not member type size_type);


## 1.9.72 - 1st February 2009

* added char_copy() methods to filesystem_traits classes in UNIXSTL, as part of move away from "unsafe" string functions;
* fixed defect in winstl::squeeze_path() whereby wrong length is returned if buffer size is < 5 and the file length < buffer size;
* removes unwanted trailing slash in application directory from winstl::basic_searchpath_sequence;
* further work to remove dependency on "unsafe" string functions;
* include/comstl/shims/access/string/guid.hpp:;
* modified symbols that broke reserved naming rules;
* include/inetstl/filesystem/filesystem_traits.hpp:;
* added str_n_compare();
* tidied up asserts;
* removed dependency on "unsafe" string library functions;
* include/inetstl/filesystem/findfile_sequence.hpp:;
* added optional length parameter to get_directory();
* include/unixstl/filesystem/file_path_buffer.hpp:;
* tidying up;
* include/unixstl/filesystem/filesystem_traits.hpp:;
* tidying up, and removal of declarations of functions (from wide char specialisation) that are not implemented;
* include/unixstl/filesystem/path.hpp:;
* removal of dependency on so-called "unsafe" string functions;
* simplification of implementation;
* include/unixstl/system/system_traits.hpp:;
* added char_copy();
* include/winstl/error/exceptions.hpp:;
* minor mods;
* include/winstl/filesystem/findvolume_sequence.hpp:;
* removed dependency on "unsafe" string functions;
* include/winstl/filesystem/path.hpp:;
* simplification;
* include/winstl/filesystem/path_functions.hpp:;
* fixed defect whereby if buffer size is < 5 and the file length < buffer size, the wrong length is returned;
* now implemented in terms of system_traits<>::char_copy();
* include/winstl/system/searchpath_sequence.hpp:;
* no longer dependent on "safe" string library;
* removes unwanted trailing slash on application directory;
* include/winstl/system/system_traits.hpp:;


## 1.9.71 - 28th January 2009

* fixed DMC++ incompatibility introduced in 1.9.70;
* include/winstl/filesystem/findfile_sequence.hpp:;
* added workaround for missing CO_E_PATHTOOLONG on DMC++;


## 1.9.70 - 25th January 2009

* improved stlsoft::find_next_token() function templates to ensure that all empty fields are reported to caller;
* added char_copy() methods to filesystem_traits classes in InetSTL and WinSTL, as part of move away from "unsafe" string functions;
* minor enhancements to platformstl::readdir_sequence, to disambiguate constructor overloads;
* removed all "unsafe" string functions from winstl::basic_findfile_sequence class template and supporting components;
* improved winstl::basic_path class template to ensure proper behaviour in corner cases of use of push() and pop() methods;
* include/stlsoft/string/tokeniser_functions.hpp:;
* fixed benign defects in find_next_token() overloads, whereby certain empty fields were not reported to caller;
* documentation enhancements;
* adding in more pre-condition enforcements;
* include/inetstl/filesystem/filesystem_traits.hpp:;
* char_copy() operations;
* include/platformstl/filesystem/readdir_sequence.hpp:;
* separation and disambiguation of constructor overloads;
* include/winstl/filesystem/findfile_sequence.hpp:;
* added defaulted parameter to get_directory() to retrieve the directory length;
* replaced all instances of so-called "unsafe" string functions with system_traits::char_copy();
* include/winstl/filesystem/path.hpp:;
* various fixes to push() and push_sep();
* corrected defects in pop(), seen in root directory paths, and paths involving UNC;
* include/winstl/system/system_traits.hpp:;
* added char_copy() to system_traits specialisations;
* trivial documentation markup modifications;


## 1.9.69 - 23rd January 2009

* improved robustness of winstl::path_squeeze;
* more "Safe String" library compatibility changes;
* include/winstl/filesystem/path.hpp:;
* now implemented in terms of memcpy(), rather than strcpy(), strcat(), etc;
* include/winstl/filesystem/path_functions.hpp:;
* making robust in light of corner cases;
* include/winstl/string/resource_string.hpp:;
* removal of unnecessary string access shim;


## 1.9.68 - 19th January 2009

* fix defect, and updated docs, for stlsoft::must_init utility class template;
* include/stlsoft/util/must_init.hpp:;
* fixed ambiguous operator +() bug;
* documentation fixes;


## 1.9.67 - 17th January 2009

* compatibility with GCC on Fedora on PPC;
* correction of semantics of null_allocator;
* include/stlsoft/stlsoft.h:;
* minor mods to documentation markup;
* include/stlsoft/internal/cccap/gcc.h:;
* PowerPC (Fedora Linux) compatibility fix (thanks to Sergey Nikulov);
* include/stlsoft/memory/null_allocator.hpp:;
* when exception support is enabled it throws std::bad_alloc; otherwise, requesting memory from it is a contract violation;


## 1.9.66 - 4th January 2009

* compatibility with GCC 4.3's pedantic precedence warnings;
* compatibility with SunPro compiler for limit_traits;
* include/stlsoft/internal/cccap/sunpro.h:;
* correcting Jon's surname;
* include/stlsoft/stlsoft.h:;
* include/stlsoft/util/limit_traits.h:;
* compatibility with SunPro compiler;


## 1.9.65 - 1st January 2009

* "Safe String" library compatibility changes;
* include/winstl/filesystem/filesystem_traits.hpp:;
* removal of dependency of str(n)cpy()/wcs(n)cpy(), which causes VC++ 8+ to carp about "safety";
* removal of dependency of strcpy()/wcscpy(), which causes VC++ 8+ to carp about "safety";
* include/winstl/synch/process_mutex.hpp:;
* trivial documentation modification;


## 1.9.64 - 28th December 2008

* fix to string access shims for VARIANT;
* include/comstl/shims/access/string/variant.hpp:;
* fixed defect seen with Borland, whereby conversion to multibyte string in c_str_VARIANT_proxy_a's implicit conversion operator was not carried out;


## 1.9.63 - 9th December 2008

* optimised stlsoft::basic_string_view::reserve();
* enhanced compatibility for stlsoft::fixed_array_?d class templates;
* stlsoft/containers/fixed_arrays.hpp:;
* compatibility with VC++ /Za option for fixed arrays;
* stlsoft/string/simple_string.hpp:;
* optimised reserve() method so that it now does not alloc new buffer if requested size is less than current capacity;


## 1.9.62 - 1st December 2008

* fixed defect in interface_cast<> and try_interface_cast<>;
* improved compatibility with Visual C++ 9;
* speculative support for Intel C/C++ 11.0;
* fixed defect in winstl::to_SYSTEMTIME(DATE) overload;
* comstl/conversion/interface_cast.hpp:;
* fixed reference leak in smart pointer forms of interface_cast() and try_interface_cast();
* comstl/conversion/method_cast.hpp:;
* minor tidying;
* stlsoft/internal/cccap/msvc.h:;
* now correctly determines that VC++ 9 requires STLSOFT_CF_FUNCTION_SIGNATURE_FULL_ARG_QUALIFICATION_REQUIRED;
* stlsoft/stlsoft.h:;
* speculatively supports Intel C/C++ 11.0;
* winstl/shims/conversion/to_SYSTEMTIME/DATE.hpp:;
* fixed defect - initialising unknown name - in non-exception mode;


## 1.9.61 - 19th November 2008

* better compatibility with SAPI.h for COMSTL's sapi_util.hpp;
* documentation markup improvements for a number of files;
* stlsoft/iterators/filter_iterator.hpp:;
* fixed up incorrect fwd-include guards;
* stlsoft/string/shim_string.hpp:;
* stlsoft/string/split_functions.hpp:;
* removed unnecessary iterator declaration;
* improved documentation markup;
* comstl/speech/sapi_util.hpp:;
* compatibility with sapi.h;
* mfcstl/shims/attribute/get_synch_handle.hpp:;
* documentation markup improvements;


## 1.9.60 - 27th October 2008

* added stlsoft::apply_const();
* added stlsoft/conversion/m2w.hpp;
* stlsoft/stlsoft.h:;
* stlsoft/conversion/m2w.hpp: provides access to stlsoft::m2w converter class;


## 1.9.59 - 25th October 2008

* change in ATLSTL's property method helpers to avoid infinite loop in Visual C++ 6 problem when implementing property puts to CComBSTR;
* fixed compile error with GCC when using VARIANTs in C compilation units;
* atlsoft/automation/property_method_helpers.hpp:;
* fixed infinite loop defect in put_MemberValue(..., CComVariant const&, ...); now assigns directly and handles case whereby assignment fail;
* comstl/comstl.h:;
* refactored way in which VARIANT-manipulation macros are defined for C compilation to fix compile errors with GCC;


## 1.9.58 - 16th October 2008

* fixed major defect introduced in 1.9.52 to WinSTL's time string access shims;
* fixed minor defects in COMSTL's VARIANT string access shims;
* fixed defect in documentation generation whereby examples were omitted;
* reduced compilation dependencies in STLSoft's time string access shims;
* stlsoft/shims/access/string/time.hpp:;
* reduced include dependencies;
* comstl/shims/access/string/variant.hpp:;
* passed VARIANT_ALPHABOOL to all variant conversion routines;
* fixed defect whereby widestring and multibyte string lengths were assumed to be equal (by c_str_len_w() and c_str_len_a() being implemented in terms of c_str_len());
* winstl/shims/access/string/time.hpp:;
* fixed defect whereby last character of converted date is truncated;


## 1.9.57 - 10th October 2008

* addition of missing const_reference member type in various Windows controls collection classes;
* C / C++ compatibility fixes for COMSTL;
* fix of minor non-standard name in winstl::int_to_string() supporting class;
* a large number of files were altered in minor ways, to do with whitespace and the placement of * and & symbols;
* several files' documentation markup was cleaned up;
* comstl/comstl.h:;
* added the macros COMSTL_ACCESS_VARIANT_MEM_BYPTR(), COMSTL_ACCESS_VARIANT_MEM_BYREF(), COMSTL_ACCESS_VARIANT_vt_BYPTR(), COMSTL_ACCESS_VARIANT_vt_BYREF(), COMSTL_ACCESS_VARIANT_decVal_BYPTR(), and COMSTL_ACCESS_VARIANT_decVal_BYREF(), which abstract the access of VARIANT members between C (incl. Standard C) and C++;
* comstl/util/DECIMAL_functions.h:;
* comstl/util/VARIANT_functions.h:;
* compatibility with Standard-C compilation (where anonymous unions and structures are not valid);
* winstl/conversion/int_to_string.hpp:;
* rename of non-standard symbol;
* winstl/controls/combobox_sequence.hpp:;
* winstl/controls/edit_line_sequence.hpp:;
* winstl/controls/listbox_data_sequence.hpp:;
* winstl/controls/listbox_sequence.hpp:;
* added const_reference member type;


## 1.9.56 - 1st October 2008

* a large number of minor enhancements to the documentation markup;
* fixes to defects to include guards in UNIXSTL;
* unixstl/filesystem/memory_mapped_file.hpp:;
* unixstl/performance/performance_counter.hpp:;
* unixstl/performance/processtimes_counter.hpp:;
* tidied up includes for UNIX emulation on Win32;
* fixed defect in forward-include guards for sys/mman.h, sys/resource.h and sys/time.h;
* unixstl/synch/sleep_functions.h:;


## 1.9.55 - 27th September 2008

* corrected defects in stlsoft::wide2multibyte and stlsoft::multibyte2wide conversion classes;
* fixes to various x64 defects related to use of inappropriate calling convention specifiers with use of dl_call;
* sundry other modifications in internal pre-processor facilities and small improvements to Watcom compatibility;
* stlsoft/stlsoft.h:;
* added internal pre-processor facilities;
* winstl/conversion/char_conversions.hpp;
* corrected defective effective size() method (inherited from parent) of multibyte2wide and wide2multibyte class templates, by hiding parent and defining in-class version of method;
* some Watcom compatibility;
* winstl/dl/dl_call.hpp:;
* winstl/system/pid_sequence.hpp:;
* winstl/system/process_module_sequence.hpp:;
* ensuring x64 compatibility with use of dl_call;
* winstl/filesystem/memory_mapped_file.hpp:;
* winstl/registry/reg_value.hpp:;
* winstl/registry/util/shared_handles.hpp:;
* fixes to x64 defects (contributed by Austin Ziegler);


## 1.9.54 - 15th September 2008

* added stlsoft::exception_string::truncate() method;
* removed dependency of UDATE for to_FILETIME() and to_SYSTEMTIME() shim overloads for DATE type;
* stlsoft/util/exception_string.hpp:;
* added truncate() method;
* winstl/shims/conversion/to_FILETIME.hpp:;
* winstl/shims/conversion/to_FILETIME/DATE.hpp:;
* removed dependency of to_FILETIME(DATE const&) on UDATE;
* winstl/shims/conversion/to_SYSTEMTIME.hpp:;
* winstl/shims/conversion/to_SYSTEMTIME/DATE.hpp:;
* removed dependency of to_SYSTEMTIME(DATE const&) on UDATE;


## 1.9.53 - 14th September 2008

* changed definition of STLSOFT_STATIC_ASSERT() to work with GCC;
* defect defect in pre-condition enforcement of winstl::system_traits::expand_environment_strings();
* stlsoft/stlsoft.h:;
* changed definition of STLSOFT_STATIC_CAST() for GCC, since GCC allows an array dimension of -1;
* winstl/system/system_traits.hpp:;
* fixed defective pre-condition enforcement of expand_environment_strings();


## 1.9.52 - 11th September 2008

* fix for warnings in 64-bit compilation (VC9) in WinSTL string access shims for SYSTEMTIME; also added extra safeguard against external race condition;
* winstl/shims/access/string/time.hpp;
* fixed up 64-bit compiler warnings, by applying suitable unsigned->signed casts;
* added in safeguard for unlikely case of changing date/time pictures mid call;


## 1.9.51 - 7th September 2008

* workaround for defective exception-throwing behaviour of stlsoft::conversion_error with VC6;
* fixed defect in WinSTL string access shims for SYSTEMTIME that faults when asked to process an invalid time value;
* stlsoft/error/conversion_error.hpp;
* fixed defect whereby the VC++ 6 compiler that causes the throwing of any derived class to cause an ICE;
* winstl/shims/access/string/time.hpp;
* fixed defect whereby failure to convert, due to invalid date, results in fault in shim string;


## 1.9.50 - 3rd September 2008

* added stlsoft character conversion typedefs m2w, w2m, t2m, m2t;
* fix for VC++ 6 defect in requiring return code after exception throw;
* stlsoft/conversion/char_conversions.hpp:;
* added typedefs m2w, w2m, t2m, m2t;
* stlsoft/conversion/w2m.hpp;
* includes stlsoft/conversion/char_conversions.hpp;


## 1.9.49 - 2nd September 2008

* fix for DMC++ defect in winstl::reg_value function template definition;
* added winstl character conversion typedefs m2w, w2m, t2m, m2t;
* winstl/conversion/char_conversions.hpp:;
* added typedefs m2w, w2m, t2m, m2t;
* winstl/conversion/w2m.hpp;
* includes winstl/conversion/char_conversions.hpp;
* winstl/registry/reg_key.hpp:;


## 1.9.48 - 23rd August 2008

* added comstl/util/CY_functions.h;
* added comstl/util/DECIMAL_functions.h;
* added comstl/util/VARIANT_functions.h;
* added comstl::variant conversion constructor for DECIMAL;
* fixed bug in stlsoft::trim_all();
* added winstl::basic_error_desc<>::empty();
* stlsoft/containers/frequency_map.hpp;
* addition of bool_type member type;
* stlsoft/containers/unsorted_map.hpp;
* addition of class_type member type;
* stlsoft/string/shim_string.hpp;
* increased internal memory buffer of basic_shim_string by 1, so that users do not need to specify a number inclusive of the terminating nul character;
* stlsoft/string/trim_functions.hpp;
* fixed bug in trim_all() whereby the right iterator could be before the left;
* comstl/util/variant.hpp;
* added conversion constructor for DECIMAL;
* implemented equal();
* comstl/util/CY_functions.h;
* CY_compare();
* comstl/util/DECIMAL_functions.h;
* DECIMAL_compare();
* comstl/util/VARIANT_functions.h;
* VARIANT_equal();
* winstl/error/error_desc.hpp;
* added bool_type member type;
* added empty() method;


## 1.9.47 - 12th August 2008

* enhancement of stlsoft::read_line() function template to work with various line-termination sequences;
* enhancement of fixed array classes to allow zero size;
* winstl::clipboard_format_sequence enhancements to iterator type profile;
* winstl::clipboard_scope defect fix and documentation enhancement;
* syntactic modification of contract enforcement statements to a large number of components to address warnings with GCC 4.3 in pedantic mode;
* stlsoft/containers/fixed_array.hpp;
* fixed array classes now can be of zero size;
* stlsoft/containers/static_array.hpp - GCC 4.3 pedantic warnings;
* stlsoft/conversion/union_cast.hpp - GCC 4.3 pedantic warnings;
* rewrote stlsoft::read_line(), which can now use any combination of the line termination sequences CR, LF and CR+LF. stlsoft::read_line() is now found in stlsoft/filesystem/read_line.hpp;
* stlsoft/filesystem/io_functions.hpp now includes stlsoft/filesystem/read_line.hpp;
* stlsoft/string/char_traits.hpp - GCC 4.3 pedantic warnings;
* acestl/collections/message_queue_sequence.hpp - GCC 4.3 pedantic warnings;
* acestl/reactor/custom_event_handler.hpp - GCC 4.3 pedantic warnings;
* comstl/collections/enumerator_sequence.hpp - GCC 4.3 pedantic warnings;
* comstl/string/bstr.hpp - GCC 4.3 pedantic warnings;
* inetstl/filesystem/findfile_sequence.hpp - GCC 4.3 pedantic warnings;
* mfcstl/collections/clist_adaptors.hpp - GCC 4.3 pedantic warnings;
* rangelib/integral_range.hpp - GCC 4.3 pedantic warnings;
* winstl::clipboard_format_sequence::const_iterator now properly defined according to rules outlined in Extended STL, vol 1 (winstl/clipboard/clipboard_format_sequence.hpp);
* winstl::clipboard_scope defect in deallocation function fixed, and documentation markup improved to make clear the full semantics;
* winstl/controls/listbox_const_iterator.hpp - GCC 4.3 pedantic warnings;
* winstl/controls/listbox_data_const_iterator.hpp - GCC 4.3 pedantic warnings;
* winstl/filesystem/findfile_sequence.hpp - GCC 4.3 pedantic warnings;
* winstl/filesystem/findvolume_sequence.hpp - GCC 4.3 pedantic warnings;
* winstl/security/acl_sequence.hpp - GCC 4.3 pedantic warnings;
* winstl/shell/drophandle_sequence.hpp - GCC 4.3 pedantic warnings;
* winstl/toolhelp/sequence_base.hpp - GCC 4.3 pedantic warnings;
* winstl/window/zorder_iterator.hpp - GCC 4.3 pedantic warnings;


## 1.9.46 - 11th August 2008

* defect fixes to stlsoft::pod_vector;
* reduced coupling, and increased functionality, of stlsoft::format_bytes();
* sundry compatibility improvements;
* stlsoft::file_lines() changed slightly to ensure correct behaviour on Windows platforms when emulating UNIX;
* stlsoft::std_fill_n() now eschews use of std::fill_n() when used with Microsoft's Safe String library;
* stlsoft::pod_vector<> defects fixed:;
* fix for assert in copy-ctor when copying empty object;
* fix for failure to write value_type() into 1-parameter resize();
* fixed defect in resize() when moving from 0 != size() to 0 == size();
* fixed defect in range insert;
* fixed defect in erase();
* renamed internal type buffer_type to buffer_type_;
* stlsoft::format_bytes() rewritten to use custom hex formatting instead of stdio formatting functions;
* winstl__FormatMessageA/W__buff_inst() altered for 64-bit compatibility;


## 1.9.45 - 8th June 2008

* enhancement to stlsoft::to_uint64 conversion shim for ULARGE_INTEGER;
* more Win-64 compatibility changes;
* fixes to winstl::basic_path class template;
* inetstl/filesystem/filesystem_traits.hpp - 64-bit compatibility;
* winstl/shims/conversion/to_uint64/ULARGE_INTEGER.hpp - added overloads for ULARGE_INTEGER to stlsoft::to_uint64 conversion shim;
* winstl/filesystem/filesystem_traits.hpp - get_full_path_name() sets last error to ERROR_FILENAME_EXCED_RANGE when path is too long for GetFullPathNameA() (since that does not set it);
* winstl/filesystem/path.hpp -;
* fix to push() to ensure that ambient slash flavour is used;
* make_absolute() now throws an exception if get_full_path_name() does not succeed;
* fix to canonicalise() for empty paths;
* fix to canonicalise() for paths that contain drive and top-slash only;


## 1.9.44 - 1st June 2008

* bug fix in winstl/shims/access/string/LSA_UNICODE_STRING.hpp, required for newly released flecxx library;
* winstl/shims/access/string/LSA_UNICODE_STRING.hpp - removed trailing slash in two of the shim functions;


## 1.9.43 - 31st May 2008

* more Win64-compatibility modifications;
* more Safe String library modifications;
* expanded the stlsoft::get_FILE_ptr attribute shim for MFC's CStdioFile;
* stlsoft/conversion/char_conversions.hpp - Safe String compatibility;
* stlsoft/string/trim_functions.hpp - Safe String compatibility, and removal of dependency on soon-to-be-obselete STLSoft standard emulation functions (as they'll be handed off to the soon-to-be-released flecxx library; see http://flecxx.org/);
* stlsoft/util/constraints.hpp - elimination of warnings for some highly pedantic compiler modes;
* comstl/collections/enumerator_sequence.hpp - Win64 compatibility;
* comstl/string/bstr.hpp - Win64 compatibility;
* mfcstl/shims/attribute/get_FILE_ptr.hpp;
* winstl/clipboard/clipboard_scope.hpp - tightening up of exception handling code;


## 1.9.42 - 17th May 2008

* more Win64-compatibility modifications;
* more Safe String library modifications;
* comstl/string/olestring_functions.h - Safe String library compatibility modifications, using wcscpy_s() instead of wcscpy();
* inetstl/filesystem/findfile_sequence.hpp - minor warning suppression;
* winstl/window/functions.h - rewrote GetWindowLong()/SetWindowLong() use to common functions winstl__get_window_sptrint_() and winstl__set_window_sptrint_();


## 1.9.41 - 13th May 2008

* bug fix for GCC compilation on PowerPC that was broken with 1.9.40;


## 1.9.40 - 13th May 2008

* significant refactoring of compiler-capability discrimination for GCC and VC++;
* compatibility fixes for SunPro compilers;
* bug fix in integral_printf_traits (introduced in 1.9.39);
* include/stlsoft/internal/cccap/gcc.h: significant refactoring;
* include/stlsoft/internal/cccap/msvc.h: significant refactoring;
* include/stlsoft/internal/cccap/obsolete.h: defines old symbols in terms of new; to be #included by all refactored compiler capability discrimination files while rest of codebase is not up to date;
* stlsoft/string/split_functions.hpp: now defines STLSOFT_STRING_SPLIT_FUNCTIONS_CANNOT_USE_STATIC_ARRAY when using SunPro;
* stlsoft/util/integral_printf_traits.hpp: fixed bug in 64-bit specialisations that was introduced in 1.9.39;


## 1.9.39 - 11th May 2008

* another tranche of changes for Win64 support;
* added STLSOFT_WARN_64, to apply to variables whose sizes will be different between Win32 and Win64, to elicit warnings from VC++ (stlsoft/stlsoft.h);
* stlsoft::truncation_test: suppression of 4267 warning in VC++ for the final conversion, since it's already been determined by the test that the conversion is valid (stlsoft/conversion/truncation_test.hpp);
* adjustment of winstl::BOOL2bool() for -Wp64 compilation (winstl/winstl.h);
* Windows Registry Library: change of result type from ws_long_t to LONG, to avoid unnecessary conversions and Win32/64 warnings (winstl/registry/reg_traits.hpp);
* winstl::system_traits<>::get_locale_info(): change of cchData param from int_type to int to avoid unnecessary conversions and Win32/64 warnings (winstl/system/system_traits.hpp);
* Windows Window Library: wholesale change from use of ws_long_t to ws_sptrint_t to ensure that the window style functions are 32 and 64-bit compatible (winstl/window/functions.h);
* winstl::set_window_icon(): suppression of 4267 warning in VC++ for what appears to be a compiler bug in interpretation of the conversion to LPARAM in this function (winstl/window/functions.h);


## 1.9.38 - 4th May 2008

* another tranche of changes for Win64 support;
* discrimination of PLATFORMSTL_ARCH_IS_**** symbols: PLATFORMSTL_ARCH_IS_X86 PLATFORMSTL_ARCH_IS_IA64 PLATFORMSTL_ARCH_IS_X64 PLATFORMSTL_ARCH_IS_INTEL PLATFORMSTL_ARCH_IS_POWERPC PLATFORMSTL_ARCH_IS_ALPHA PLATFORMSTL_ARCH_IS_HPPA PLATFORMSTL_ARCH_IS_SPARC;


## 1.9.37 - 3rd May 2008

* first tranche of changes for Win64 support;
* cs_sptrint_t and cs_uptrint_t integer types that are the same size as the pointers of the ambient architecture;
* platformstl/synch/atomic_functions.h now discriminates on PLATFORMSTL_OS_IS_WINDOWS instead of PLATFORMSTL_OS_IS_WINDOWS;
* platformstl/synch/atomic_functions.h now discriminates on WINSTL_ARCH_IS_X86, WINSTL_ARCH_IS_IA64 and WINSTL_ARCH_IS_X64 instead of _M_IX86, _M_IA64 and _M_X64;
* added UNIXSTL_ARCH_IS_X86, UNIXSTL_ARCH_IS_IA64 and UNIXSTL_ARCH_IS_X64 architecture discrimination symbols;
* added WINSTL_OS_IS_WIN32 and WINSTL_OS_IS_WIN64 operating system discrimination symbols;
* added WINSTL_ARCH_IS_X86, WINSTL_ARCH_IS_IA64 and WINSTL_ARCH_IS_X64 architecture discrimination symbols;
* winstl/synch/atomic_functions.h refactored to use new symbols;
* winstl/filesystem/filesystem_traits.hpp refactored to use new symbols;
* winstl/system/system_traits.hpp refactored to use new symbols;


## 1.9.36 - 30th April 2008

* added support for FreeBSD operating system;


## 1.9.35 - 29th April 2008

* added value_multi_sz() to winstl::reg_value;
* refactored exception handling in basic_reg_key::reg_class() to avoid spurious compiler warnings about unreachable branches;


## 1.9.34 - 25th April 2008

* renamed winstl::get_hwnd attribute shim to winstl::get_HWND;
* minor adjustments to Sun Pro support;
* library feature discrimination symbol cleanup;
* refactored error/exception handling in Windows Registry library;
* STLSOFT_CF_BIDIRECTIONAL_ITERATOR_SUPPORT changed to STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT in all files;
* renamed all get_hwnd() attribute shims to get_HWND();
* include/stlsoft/internal/cccap/sunpro.h: adjustments to detect _BOOL and _WCHAR_T for the bool and wchar_t types support;
* include/stlsoft/internal/cccap/sunpro.h: adjustment to integral size detection: now simply searches for _LP64 or __LP64__ for LP64, otherwise assumes int & long are 4-bytes;
* include/stlsoft/internal/cccap/sunpro.h: fix to known bug in Sun Pro C++ library headers - <cwchar> is introduced to ensure it is included before <stdio.h>;
* stlsoft::auto_buffer::allocate_() 1-param overload implemented in terms of the 2-param version;
* fix to comstl::co_create_instance(), to directly assign between ref_ptr instances via set(), rather than copy constructors;
* winstl::key_not_duplicated_exception exception class to Windows Registry library;
* error/exception handling for all the following classes in the Windows;
* winstl::basic_reg_key;
* winstl::basic_reg_key_sequence;
* winstl::basic_reg_value;
* winstl::basic_reg_value_sequence;


## 1.9.33 - 25th April 2008

* added support for the SunPro C and C++ compilers;
* various mods to ensure headers are self-contained when used with Windows "lean and mean" suppression symbols;
* STLSOFT_STRINGIZE_w_() now defined in terms of STLSOFT_STRINGIZE_a() for Sun Pro C and Borland;
* Sun Pro C and Sun Pro C++ compatibility;
* stlsoft::fixed_array_?d::swap() methods now implemented in terms of new private get_allocator_() method;
* STLSOFT_CF_BIDIRECTIONAL_ITERATOR_SUPPORT removed from all the compiler capability files;
* stlsoft::member_selector_iterator.hpp now compatible with Sun Pro C++ when used in the -library=libCstd;
* stlsoft/memory/allocator_features.hpp now compatible with Sun Pro C++ when used in the -library=libCstd;
* stlsoft/memory/auto_buffer.hpp now compatible with Sun Pro C++ when used in the -library=libCstd;
* stlsoft/shims/access/string/std/c_string.h now compatible with Sun Pro C++;
* stlsoft/string/simple_string.hpp now compatible with Sun Pro C++;
* stlsoft/util/integral_printf_traits.hpp now compatible with Sun Pro C++;
* correction to definition of stlsoft::integral_printf_traits<ss_uint8_t>;
* stlsoft/util/std/iterator_helper.hpp now compatible with Sun Pro C++;
* stlsoft/util/std/library_discriminator.hpp now compatible with Sun Pro C++;
* comstl::enumerator_sequence<>::quanta();
* comstl/error/errorinfo_functions.h includes oaidl.h and oleauto.h;
* comstl/internal/interface_traits_std.hpp includes oaidl.h;
* comstl/util/initialisers.hpp includes ole2.h;
* unixstl/unixstl.h now compatible with Sun Pro C++;
* correction to return type of winstl__combobox_getitemdata();
* correction to return type of winstl__listbox_getitemdata();
* renamed listbox_operation_traits to listbox_data_sequence_traits (in winstl/controls/listbox_data_sequence.hpp);
* renamed listbox_operation_traits to listbox_sequence_traits (in winstl/controls/listbox_sequence.hpp);
* made winstl/error/exceptions.hpp self-contained when used with Windows "lean and mean" suppression symbols;
* marked winstl/shims/access/string/lsa_unicode_string.hpp as not for unit-test (since the unit-test programs do not #include <ntsecapi.h>);


## 1.9.32 - 22nd April 2008

* fix for VC++ 8/9 linker error in the allocator_selector;
* refactoring of string access shim headers for lightweight compilation;
* refactoring of string access shim headers in light of Windows "lean and mean" disabling symbols (e.g. NOUSER, NOWINOFFSETS);


## 1.9.31 - 13th April 2008

* exception hierarchy refactoring;
* bug fix to stlsoft::must_init;
* new STLSoft-root exception: stlsoft::project_exception;
* fixes to stlsoft::must_init for built-in types to support assignment;


## 1.9.30 - 3rd April 2008

* tidying of distribution;


## 1.9.29 - 3rd March 2008

* more preparation for safe string library compatibility;


## 1.9.28 - 24th March 2008

* enhancement to winstl::reg_key class;
* preparation for safe string library compatibility;
* bug fix for C-compilation in winstl/controls/functions.h;
* stlsoft/internal/safestr.h;
* correction to winstl/controls/functions.h;
* improved error handling in winstl::reg_key;
* winstl::reg_key new methods: has_sub_key() and has_value();
* winstl::reg_traits now inherits from winstl::system_traits;
* winstl::window_traits now inherits from winstl::system_traits;


## 1.9.27 - 17th March 2008

* support for Visual C++ 9 (Visual C++ 2008);
* fixed pre-processor typo that breaks GCC -pedantic;
* added item-data functions for list-/combo-boxes;
* added support for Visual C++ 9.0 (Visual C++ 2008);
* fix for pre-processor typo in unixstl::filesystem_traits, which is breaking -pendantic GCC compilation;
* added item-data functions for list-/combo-boxes: listbox_getitemdata() and combobox_getitemdata();


## 1.9.26 - 15th March 2008

* definition, where appropriate, of STLSOFT_CF_FUNCTION_SYMBOL_SUPPORT, denoting that a particular compiler supports the __FUNCTION__ pre-processor symbol;
* stlsoft/internal/cccap/borland.h;
* stlsoft/internal/cccap/como.h;
* stlsoft/internal/cccap/dmc.h;
* stlsoft/internal/cccap/gcc.h;
* stlsoft/internal/cccap/intel.h;
* stlsoft/internal/cccap/msvc.h;
* stlsoft/internal/cccap/mwerks.h;
* stlsoft/internal/cccap/unknown.h;
* stlsoft/internal/cccap/vectorc.h;
* stlsoft/internal/cccap/watcom.h;


## 1.9.25 - 9th March 2008

* wholesale increase of use of forward include guards, to reduce compilation times;


## 1.9.24 - 8th March 2008

* finishing up some missed std::swap refactoring;
* stlsoft/collections/array_view.hpp now uses std_swap;
* stlsoft/string/string_view.hpp now uses std_swap;
* unixstl/filesystem/glob_sequence.hpp now uses std_swap;
* unixstl/filesystem/path.hpp now uses std_swap;


## 1.9.23 - 20th February 2008

* fix for minor compiler compatibility issue;
* STLSOFT_CF_EXCEPTION_SUPPORT was being defined for Metrowerks CodeWarrior in C compilation units. This is now corrected;


## 1.9.22 - 8th February 2008

* refactored unixstl/synch/util/features.h;
* adjusted the PThreads discrimination in unixstl/synch/util/features.h to not be affected by the inclusion of pthread.h (which seems to be included by <string> on UNIX with GCC !?);
* minor warning suppression in winstl/filesystem/memory_mapped_file.hpp;
* minor warning-avoidance refactoring in winstl/system/console_colour_scope.hpp;


## 1.9.21 - 5th February 2008

* fixed a bug in platformstl/synch/util/features.h;
* platformstl/synch/util/features.h was erroneously #including unixstl/synch/sleep_functions.h, rather than unixstl/synch/util/features.h;


## 1.9.20 - 3rd February 2008

* added new stlsoft::singlethreaded_tss_index synchronisation utility class;
* new stlsoft::singlethreaded_tss_index class (stlsoft/synch/singlethreaded_tss_index.hpp), which is interface-compatible with unixstl::tss_index and winstl::tss_index, for single-threaded contexts;


## 1.9.19 - 2nd February 2008

* enhancement of SAPI utility header for COMSTL;
* comstl/speech/sapi_util.hpp now introduces the SPEAKFLAGS enumerators into the global namespace, to be compatible with the SAPI headers;


## 1.9.18 - 27th January 2008

* enhancement of STLSoft's integral_printf_trait component to support Pantheios 1.0.1-beta91;
* release of SAPI utility header for COMSTL;
* added hex_format_a/w() methods to integral_printf_traits;
* comstl/speech/sapi_util.hpp, which abstracts away the definitions of the SAPI interfaces and constants, for those compilers that do not have the headers supplied;


## 1.9.17 - 5th January 2008

* bug fix for UNIXSTL on Leopard/GCC 4.0.1;
* Fixed new incompatibility in the definition of UNIXSTL_ASSERT for the Mac OS-X platform, evinced with Leopard and GCC 4.0.1;


## 1.9.16 - 29th December 2007

* bug fix in stlsoft::printf_traits;
* bug fix in winstl::GetTimeFormat_msA/W;
* other minor bug fixes;
* minor feature enhancements & refactoring;
* new stlsoft::integral_printf_traits traits class, which fixes the bug in stlsoft::printf_traits whereby integers used the %ld and %lu;
* now uses new symbols _STLSOFT_SIZEOF_CHAR, _STLSOFT_SIZEOF_SHORT, _STLSOFT_SIZEOF_INT, _STLSOFT_SIZEOF_LONG and _STLSOFT_SIZEOF_LONG_LONG;
* added symbol PLATFORMSTL_OS_IS_WIN64;
* added symbol PLATFORMSTL_OS_IS_WINDOWS;
* refactoring of stlsoft::auto_destructor::get mutating/non-mutating overloads;
* refactoring of stlsoft::auto_array_destructor::get mutating/non-mutating overloads;
* refactoring of stlsoft::proxy_ptr::get mutating/non-mutating overloads;
* refactoring of stlsoft::ref_ptr::get mutating/non-mutating overloads;
* refactoring of stlsoft::shared_ptr::get mutating/non-mutating overloads;
* refactoring of comstl::interface_ptr::get mutating/non-mutating overloads;
* platformstl/synch/tss_index.hpp now properly includes the tss_exception symbol into the platformstl namespace;
* bug fix to winstl::GetTimeFormat_msA/W, whereby 24hr format was always used, regardless of the locale settings;


## 1.9.15 - 24th December 2007

* minor bug fix for C compilation;
* previous versions of STLSoft defined STLSOFT_CF_EXCEPTION_SUPPORT and STLSOFT_CF_RTTI_SUPPORT for some compilers in C compilation, notably GCC. This was causing problems with the (soon-to-be-released) xTests and flecxx libraries, and is now fixed;


## 1.9.14 - 23rd December 2007

* updated stlsoft version (_STLSOFT_VER) missing in 1.9.13;


## 1.9.13 - 20th December 2007

* features enhancements to fixed array classes;
* stlsoft::fixed_array_?d::get_allocator() method for all 4 classes;
* stlsoft::fixed_array_?d::fixed_array_?d() overloads taking allocator;


## 1.9.12 - 19th December 2007

* features enhancements to fixed array classes;
* stlsoft::fixed_array_?d::data() (mutating form) methods for all 4 classes;
* stlsoft::fixed_array_?d::swap() methods for all 4 classes;
* fix to stlsoft::stl_collection_tag, to derive it from stlsoft::collection_tag;


## 1.9.11 - 17th December 2007

* minor modifications and bug-fixes;
* discrimination of RTTI support, in the form of the symbol STLSOFT_CF_RTTI_SUPPORT, which will be defined when support is enabled. This is required for the new xTests project (which will be released in January 2008);
* stlsoft::cmdargs class has significant breaking changes:;
* added has_option() method;
* added has_value() method;
* removed m_ from public fields of cmdargs::option class;
* removed m_ from public fields of cmdargs::value class;
* renamed m_value member of cmdargs::value to name;
* stlsoft::must_init has had numerous fixes;
* fixed bug, that manifests in widestring compilation, in stlsoft/filesystem/searchspec_sequence.hpp;


## 1.9.10 - 10th December 2007

* bug fix for recls (http://recls.org/);
* minor feature enhancements;
* basic_static_string::pop_back();
* fixed bug, that manifests in widestring compilation, in stlsoft/filesystem/searchspec_sequence.hpp;
* mfcstl/mfcstl.hpp now #includes atlstr.h if _MFC_VER >= 0x0700;
* platformstl::environment_variable_traits now works on Win32 when synthesising UNIX;


## 1.9.9 - 19th November 2007

* shim fixes in UNIXSTL;
* added all missing string access shims to unixstl/filesystem/current_directory_scope.hpp;
* added all missing string access shims to unixstl/filesystem/file_path_buffer.hpp;


## 1.9.8 - 18th November 2007

* compatibility with Borland C/C++ 5.82 (Turbo C++); now supports VOLE;
* comstl/collections/collection_sequence.hpp has a #define hack, to make retrievalQuanta a pre-processor replacement rather than a member constant, which avoids the erroneous compiler error with Borland C/C++ 5.82;
* comstl/collections/enumerator_sequence.hpp has a #define hack, to make retrievalQuanta a pre-processor replacement rather than a member constant, which avoids the erroneous compiler error with Borland C/C++ 5.82;
* winstl/filesystem/filesystem_traits.hpp - only uses truncation testing in 64-bit compilations;
* winstl/system/system_traits.hpp - only uses truncation testing in 64-bit compilations;


## 1.9.7 - 16th November 2007

* now supports x64 Windows 64-bit compilation (though it may not be perfect);
* now supports Borland Turbo C++ v5.82, though it is known not to be perfect STLSoft:;
* the POD algorithms - stlsoft/algorithms/pod.hpp - can now be forced to accept non-POD types. The symbols, and the algorithms they apply to, are: _STLSOFT_POD_COPY_ALLOW_NON_POD - stlsoft::pod_copy() _STLSOFT_POD_COPY_N_ALLOW_NON_POD - stlsoft::pod_copy_n() _STLSOFT_POD_MOVE_ALLOW_NON_POD - stlsoft::pod_move() _STLSOFT_POD_MOVE_N_ALLOW_NON_POD - stlsoft::pod_move_n() _STLSOFT_POD_FILL_N_ALLOW_NON_POD - stlsoft::pod_fill_n() This can be appropriate when, say, dealing with a struct that has some simple constructors;
* stlsoft::get_FILE_ptr shim UNIXSTL:;
* unixstl::memory_mapped_file now allows for specifying offset and request size. WinSTL:;
* winstl::to_DATE conversion shim, with overloads for DATE, UDATE, FILETIME, and SYSTEMTIME PlatformSTL:;
* platformstl::file_lines class - provides efficient representation of all the files in a text file; defaults to using string views for all the lines, so there's at most one copy operation from the memory-mapped file used to perform the initial load;


## 1.9.6 - 25th September 2007

* rbegin() and rend() for comstl::ccombstr_veneer;
* comstl::EXCEPINFO_free();
* rbegin() and rend() for comstl::bstr STLSoft;
* front() and back() for stlsoft::auto_buffer (but note: it's still *NOT* a container!);
* find() and count() for stlsoft::frequency_map WinSTL;
* winstl::memory_mapped_file now takes offset+range;
* unixstl::glob_sequence fix in is_valid() (fixes bug seen in Ubuntu 64-bit);


## 1.9.5 - 4th August 2007

* STLSOFT_CF_CDECL_SUPPORTED, in anticipation of changes to support 64-bit (x64) compilation;
* comstl::bstr::attach() method;
* comstl::bstr::bstr(C const* s, int len) - fixed bug whereby if len is less than the actual length of s, actual length is used;
* correction to signature of winstl::basic_reg_key:: template<...> create_key: H& param is now H const&;
* corrected pre-condition enforcements of winstl::system_traits::get_environment_variable winstl::system_traits::get_module_directory winstl::system_traits::get_module_filename winstl::system_traits::get_system_directory winstl::system_traits::get_windows_directory;


## 1.9.4 - 2nd August 2007

* detection of compiler support for __VA_ARGS__, via the STLSOFT_CF_SUPPORTS_VARIADIC_MACROS;


## 1.9.3 - 29th July 2007

* 3 and 4 parameter versions of stlsoft::all_of composite predicate creator functions;
* 3 and 4 parameter versions of stlsoft::any_of composite predicate creator functions;
* new shim: stlsoft::to_uint64 conversion shim;
* degenerate overload (uint64_t);
* WIN32_FIND_DATA overload;


## 1.9.2 - 2nd June 2007

* HICON2LRESULT type converter;
* LRESULT2HICON type converter;
* winstl::basic_reg_key::create_key() static method, to create a key;
* new shim: winstl::get_HKEY;
* bug fix to operator /=() for winstl::basic_path and unixstl::basic_path;


## 1.9.1, version released with Extended STL, volume 1 - 30th April 2007

* stlsoft/fixed_array.hpp: function call operator now implemented in terms of at_unchecked();
* comstl::bstr: bug fix in constructors taking C-string range, where range is larger than the string;
* rangelib/algorithms.hpp: bug fix in r_equal(), r_exists_if(), r_find_if();


## 1.9.1-beta48 - 12th April 2007

* resource_type (and const_resource_type, for some) member type for: stlsoft::ptr_proxy stlsoft::ref_ptr stlsoft::shared_ptr comstl::bstr comstl::guid inetstl::connection inetstl::session unixstl::process_mutex unixstl::semaphore unixstl::thread_mutex winstl::module winstl::reg_key winstl::reg_key_sequence winstl::reg_value_sequence winstl::event winstl::process_mutex winstl::semaphore;
* added operator () to fixed arrays (stlsoft/container/fixed_array.hpp) (as requested/persuaded by Neal Becker);
* fixed bug in rangelib::r_exists() (Thanks to Yakov Markovitch);


## 1.9.1-beta47 - 6th April 2007

* stlsoft::any_of() and stlsoft::all_of() composite predicate creator functions;
* binary forms of stlsoft::ptr_fun and stlsoft::ptr_fun_void;
* element_type and resource_type member types for stlsoft::ref_ptr;
* atlstl::generic_automation_collection now supports Count property;
* comstl::com_SUCCEEDED and comstl::com_S_OK predicate function adaptors (comstl/functional/com_predicate_adaptors.hpp);
* comstl::bstr now has additional members:;
* ctor: bstr(bstr const& rhs, size_type pos, size_type len);
* assign(const_iterator from, const_iterator to);
* detach();
* append() overloads, and operator +=() overloads;
* subscript operator;
* begin()/end() methods;
* acestl::custom_event_handler::has_custom_event(long) renamed to acestl::custom_event_handler::has_custom_events(long). The old name is retained for backwards compatibility, but is deprecated;
* comstl::variant::QueryInterfaceValue() fixed;
* inetstl::basic_findfile_sequence bug with VC++ 8 now fixed;
* winstl::basic_findfile_sequence bug with VC++ 8 now fixed;
* winstl::basic_findvolume_sequence bug with VC++ 8 now fixed;


## 1.9.1-beta46 - 13th March 2007

* wholesale lexical changes (e.g. "char const *x" => "char const* x");


## 1.9.1-beta45 - 12th March 2007

* comstl::collection_sequence:;
* const_iterator and const_pointer member types;
* comstl::enumerator_sequence:;
* comstl::variant:;
* constructor taking a variant and a VARTYPE to which to change on copy;
* unixstl::basic_path:;
* empty();
* has_sep();
* winstl::basic_path:;
* winstl::basic_findfile_sequence:;
* relativePath flag, which causes entries to have a relative path;
* platformstl::readdir_sequence:;
* fixed element reference category (is By-Value Temporary);
* correctly returns entry full path only if fullPath flag is specified, rather than (absolutePath | fullPath);
* winstl::reg_key:;
* can now copy an empty instance (previously threw an exception);
* winstl::reg_value:;


## 1.9.1-beta44 - 22nd February 2007

* distribution is now rooted under stlsoft-X.Y, e.g. stlsoft-1.9.1-beta44;


## 1.9.1-beta43 - 22nd January 2007

* comstl::co_create_instance() overloads now have a third, defaulted, member, for creation context. This is required for the new VOLE project, which will be released tomorrow;
* mfcstl::CArray_cadaptor and mfcstl::CArray_iadaptor now support <, <=, >, and >= comparison, in addition to ==, !=;
* string access shims for UDATE;
* winstl::to_FILETIME support for DATE and UDATE;
* winstl::to_SYSTEMTIME support for DATE and UDATE;
* stlsoft::get_ptr overload for std::auto_ptr slightly modified;
* winstl/shims/access/string.hpp now includes winstl/shims/access/string/time.hpp;


## 1.9.1-beta42 - 15th January 2007

* refactored atomic integer support on UNIX:;
* Now only supports if for Mac OS-X, Win32 (when emulated, of course), and if UNIXSTL_FORCE_ATOMIC_INTEGER_OPERATIONS is defined, allowing the user to decide for themselves whether or not to use (non-portable) facilities such as asm/atomic.h;
* unixstl/synch/util/features.h;


## 1.9.1-beta41 - 14th January 2007

* refactored sized-integer detection:;
* The symbols STLSOFT_CF_8BIT_INT_EXTENDED_TYPE_IS_DISTINCT STLSOFT_CF_16BIT_INT_EXTENDED_TYPE_IS_DISTINCT STLSOFT_CF_32BIT_INT_EXTENDED_TYPE_IS_DISTINCT are removed. Instead use STLSOFT_CF_CHAR_DISTINCT_INT_TYPE STLSOFT_CF_SHORT_DISTINCT_INT_TYPE STLSOFT_CF_INT_DISTINCT_INT_TYPE;
* The symbols STLSOFT_CF_INT_DISTINCT_TYPE STLSOFT_CF_LONG_DISTINCT_TYPE are deprecated. Instead use STLSOFT_CF_INT_DISTINCT_INT_TYPE STLSOFT_CF_LONG_DISTINCT_INT_TYPE;
* The following symbols are added (and propagated through the codebase): STLSOFT_CF_CHAR_DISTINCT_INT_TYPE STLSOFT_CF_SHORT_DISTINCT_INT_TYPE STLSOFT_CF_INT_DISTINCT_INT_TYPE STLSOFT_CF_LONG_DISTINCT_INT_TYPE STLSOFT_CF_LONG_LONG_DISTINCT_INT_TYPE;
* A few last workarounds to ensure complete build/run of the unit-tests with DMC++;
* C compilation included in Unit-test builds;
* ensuring that all .h files are C-compilation compatible;
* stlsoft::limit_traits<bool> specialisation;
* stlsoft::sign_traits<long> and <unsigned long> specialisations;
* winstl::get_kernel_handle attribute shim overloads for winstl::event, winstl::process_mutex and winstl::semaphore;
* winstl::get_kernel_handle attribute shim overload for MFC types (in mfcstl/shims/attribute/get_kernel_handle.hpp);
* winstl/time/format_functions.h => winstl/time/format_functions.hpp;
* removed (almost) all of the previously deprecated __STLSOFT* symbols, __STLSOFT_COMPILER_IS_BORLAND __STLSOFT_COMPILER_IS_COMO __STLSOFT_COMPILER_IS_DMC __STLSOFT_COMPILER_IS_INTEL __STLSOFT_COMPILER_IS_GCC __STLSOFT_COMPILER_IS_MSVC __STLSOFT_COMPILER_IS_MWERKS __STLSOFT_COMPILER_IS_VECTORC __STLSOFT_COMPILER_IS_WATCOM __STLSOFT_COMPILER_IS_UNKNOWN __STLSOFT_COMPILER_LABEL_STRING __STLSOFT_COMPILER_VERSION_STRING __STLSOFT_DOCUMENTATION_SKIP_SECTION __STLSOFT_CF_STATIC_ASSERT_SUPPORT __STLSOFT_CF_EXCEPTION_SUPPORT __STLSOFT_CF_FUNCTION_SIGNATURE_FULL_ARG_QUALIFICATION_REQUIRED __STLSOFT_CF_NAMESPACE_SUPPORT __STLSOFT_CF_TEMPLATE_SUPPORT __STLSOFT_CF_EXCEPTION_SIGNATURE_SUPPORT __STLSOFT_CF_THROW_BAD_ALLOC __STLSOFT_CF_NOTHROW_BAD_ALLOC __STLSOFT_CF_TEMPLATE_CLASS_DEFAULT_FUNDAMENTAL_ARGUMENT_SUPPORT __STLSOFT_CF_TEMPLATE_CLASS_DEFAULT_CLASS_ARGUMENT_SUPPORT __STLSOFT_CF_MEMBER_TEMPLATE_FUNCTION_SUPPORT __STLSOFT_CF_MEMBER_TEMPLATE_CTOR_SUPPORT __STLSOFT_CF_MEMBER_TEMPLATE_RANGE_METHOD_SUPPORT __STLSOFT_CF_MEMBER_TEMPLATE_CLASS_SUPPORT __STLSOFT_CF_TEMPLATE_SPECIALISATION_SYNTAX __STLSOFT_CF_TEMPLATE_PARTIAL_SPECIALISATION_SUPPORT __STLSOFT_CF_TEMPLATE_OUTOFCLASSFN_QUALIFIED_TYPE_SUPPORT __STLSOFT_CF_std_NAMESPACE __STLSOFT_CF_std_char_traits_AVAILABLE __STLSOFT_CF_ALLOCATOR_ALLOCATE_HAS_HINT __STLSOFT_CF_ALLOCATOR_DEALLOCATE_HAS_OBJECTCOUNT __STLSOFT_CF_BIDIRECTIONAL_ITERATOR_SUPPORT __STLSOFT_CF_EXPLICIT_KEYWORD_SUPPORT __STLSOFT_CF_MUTABLE_KEYWORD_SUPPORT __STLSOFT_CF_TYPENAME_PARAM_KEYWORD_SUPPORT __STLSOFT_CF_TYPENAME_TYPE_KEYWORD_SUPPORT __STLSOFT_CF_TYPENAME_TYPE_DEF_KEYWORD_SUPPORT __STLSOFT_CF_TYPENAME_TYPE_MIL_KEYWORD_SUPPORT __STLSOFT_CF_MOVE_CONSTRUCTOR_SUPPORT __STLSOFT_CF_KOENIG_LOOKUP_SUPPORT __STLSOFT_CF_TEMPLATE_TEMPLATE_SUPPORT __STLSOFT_CF_STATIC_ARRAY_SIZE_DETERMINATION_SUPPORT __STLSOFT_CF_VENEER_SUPPORT __STLSOFT_CF_TEMPLATE_SHIMS_NOT_SUPPORTED __STLSOFT_CF_NEGATIVE_MODULUS_POSITIVE_GIVES_NEGATIVE_RESULT;


## 1.9.1-beta40 - 6th January 2007

* stlsoft::format_thousands() grouping function template, e.g. char result[101]; stlsoft::format_thousands(result, STLSOFT_NUM_ELEMENTS(result), "2;3", 987654321); assert(0 == ::strcmp(result, "9876,54,321"));
* stlsoft::truncation_test() function suite; this is necessary to support the new VOLE library (see http://vole.sourceforge.net/);
* stlsoft::truncation_cast() cast function template (implemented in terms of stlsoft::truncation_test());
* all sub-project namespace-specific size_t and ptrdiff_t references are removed. This fixes conflicts when using using directives (though that's never recommended for application code);
* stlsoft::must_init now has all built-in operators overloaded, e.g. you stlsoft::must_init<int> i(10); i = i + 10;
* all remaining in-header unit-test blocks are removed into separate headers;


## 1.9.1-beta39 - 5th January 2007

* oaidl interfaces to comstl/internal/interface_traits_std.hpp;
* stream inserter for comstl::bstr;
* fix to winstl/system/console_functions.h to ensure C compatibility;
* fix to winstl/time/format_functions.h to fix bug with 24-hr time picture elements (HH);


## 1.9.1-beta38 - 3rd January 2007

* stlsoft/filesystem/io_functions.hpp, which defines the function template read_line, used to read a line of text from a FILE* stream, e.g. FILE *stm = . . .; std::string str; while (stlsoft::read_line(stm, str)) { ::fprintf(stdout, "line: %.*s\n", int(str.size()), str.data()); };
* stlsoft::ptr_ifun() indirection function pointer adaptor creator functions - used with std::for_each if you are storing a sequence of X but your function acts on X*, e.g. class X; void modX(X *); std::vector<X> vecx; std::for_each(vecx.begin(), vecx.end(), stlsoft::ptr_ifun(modX));
* reinstatement of the "remove from scope" technique, in the guise of the STLSOFT_REMOVE_FROM_SCOPE(name) macro, which removes a name from the current scope (and any enclosed scopes). Defined in stlsoft/util/remove_from_scope.hpp;
* added winstl::listview_sequence_item::state();
* stlsoft/function_adaptors/ref2ptr.hpp => stlsoft/functional/indirect_function_adaptors.hpp;
* winstl/clipboard/exceptions.hpp => winstl/clipboard/error/exceptions.hpp;
* 360+ other files are modified in comments only - for auto-documentation purposes only;
* stlsoft::error_desc now works with stream inserters with all compilers;
* stlsoft::ref2ptr() indirection function pointer adaptor creator functions are deprecated, in favour of stlsoft::ptr_ifun() creator functions;
* comstl::errorinfo_desc now works with stream inserters with all compilers;
* fixed compilation problem with unixstl/dl/dl_call.hpp with GCC 4.x;


## 1.9.1-beta37 - 30th December 2006

* stlsoft::equal_handle function class - this is dead and gone;
* stlsoft/container_veneers.hpp - this is obsolete; it points to correct #include;
* stlsoft/handle_access.hpp - this is dead and gone;
* stlsoft/skip_iterator.hpp - this is going into research section; maybe 1.10;
* mfcstl/cstring_veneer.hpp - this is obsolete; it points to correct #include;
* winstl/handle_access.hpp - this is dead and gone;
* winstl/windows.hpp - this is going into a research section; maybe 1.10;
* fixed bug in stlsoft::scoped_handle<void>::detach();
* stlsoft/container_access.hpp => stlsoft/collections/functions.hpp;
* stlsoft/c_str_ptr_inserter.hpp => stlsoft/iterators/c_str_inserter.hpp;
* stlsoft/iterator.hpp => stlsoft/util/std/iterator_helper.hpp;
* stlsoft/ptr_proxy.hpp => stlsoft/smartptr/ptr_proxy.hpp;
* stlsoft/unary_function_output_iterator_adaptor.hpp => stlsoft/iterators/unary_function_output_iterator_adaptor.hpp;
* stlsoft/unittest.hpp => unittest/unittest.hpp;
* stlsoft/collections/collections.hpp renamed to stlsoft/collections/util/collections.hpp;
* stlsoft/functional/access_predicates.hpp renamed to stlsoft/functional/equal_ptr.hpp;
* winstl/functions.h => winstl/obsolete/functions.h;
* winstl/winstl_int_to_string.h => winstl/conversion/int_to_string.hpp;
* winstl::get_console_window() moved from winstl/functions.h => winstl/system/console_functions.h;
* winstl/registry/defs.hpp => winstl/registry/util/defs.hpp;
* winstl/registry/exceptions.hpp => winstl/registry/error/exceptions.hpp;
* winstl/registry/shared_handles.hpp => winstl/registry/util/shared_handles.hpp;


## 1.9.1-beta36 - 28th December 2006

* unittest cases for unixstl::memory_mapped_file WinSTL;
* winstl::memory_mapped_file can now be constructed from a wide string, in addition to a multibyte string. It can also be constructed from any type for which the stlsoft::c_str_ptr string access shim returns a wide string, in addition to any type for which the stlsoft::c_str_ptr string access shim returns a multibyte string;
* unittest cases for winstl::memory_mapped_file;


## 1.9.1-beta35 - 27th December 2006

* stlsoft::do_initialisation_never array initialisation policy, which stipulates that no initialisation whatsoever be performed on array elements;
* stlsoft::scoped_handle now supports indirect cleanup functions. In other words, if you have a handle type handle_t, you can pass either a cleanup function taking handle_t - e.g. handle_close(handle_t ); - or a cleanup function taking a pointer to handle_t - e.g. handle_close_set_null(handle_t *);
* replacement of all stlsoft::throw_x() with STLSOFT_THROW_X() STLSoft;
* stlsoft::fixed_array_1d/2d/3d/4d classes now capable of doing *no* initialisation of their elements, by specifying the new policy stlsoft::do_initialisation_never;
* stlsoft::static_array_1d/2d/3d/4d classes now capable of doing *no* initialisation of their elements, by specifying the new policy stlsoft::do_initialisation_never UNIXSTL;
* refactoring of #includes in unixstl/synch/thread_mutex.hpp;


## 1.9.1-beta34 - 24th December 2006

* replacement of all per-component exception throwing mechanisms with stlsoft::throw_x() utility function STLSoft;
* deprecation of stlsoft::cwd_stack::is_empty() method;
* removal of stlsoft::is_empty logical shim for stlsoft::searchspec_sequence ACESTL;
* corrected bug in acestl::message_queue_sequence::empty();
* corrections to stlsoft::is_empty logical shim for ACE_Message_Queue ATLSTL;
* corrections to #includes in atlstl/window/window.hpp COMSTL;
* deprecation of stlsoft::is_empty logical shim for interface casts;
* deprecation of stlsoft::is_empty logical shim for comstl::interface_ptr InetSTL;
* removal of stlsoft::is_empty logical shim for inetstl::basic_findfile_sequence;
* removal of stlsoft::is_empty logical shim for inetstl::searchspec_sequence WinSTL;
* deprecation of stlsoft::is_empty logical shim for winstl::basic_findfile_sequence;
* deprecation of stlsoft::is_empty logical shim for winstl::basic_findvolume_sequence;
* stlsoft::is_empty logical shim overloads for ACE_String_Base MFCSTL;
* stlsoft::is_empty logical shim overloads for MFC array containers;
* stlsoft::is_empty logical shim overloads for MFC list containers;
* stlsoft::is_empty logical shim overloads for MFC CString STLSoft;
* stlsoft::cwd_stack::empty() method;
* stlsoft::get_ptr attribute shim overloads for stlsoft::ptr_proxy;
* stlsoft::conversion_error exception class;
* stlsoft::wide2multibyte and stlsoft::multibyte2wide now throw an instance of stlsoft::conversion_error exception if the conversion fails (when exception handling support is on);
* stlsoft::is_empty logical shim overload for standard containers WinSTL;
* winstl::conversion_error exception class;
* winstl::wide2multibyte and winstl::multibyte2wide now throw an instance of winstl::conversion_error exception if the conversion fails (when exception handling support is on);
* winstl::to_FILETIME conversion shim;
* winstl::to_SYSTEMTIME conversion shim;


## 1.9.1-beta33 - 13th December 2006

* all comstl__??? functions are no longer in the comstl namespace (when in C++ compilation); their non comstl__-prefixed equivalents remain in the comstl namespace. For example, the full name of the comstl::comstl__set_error_info_description_w() function is now comstl__set_error_info_description_w() whether in C or C++; the name of comstl::set_error_info_description_w() remains as it was;
* comstl::IDispatchImpl4;
* comstl::try_interface_cast;


## 1.9.1-beta32 - 6th December 2006

* fixed unixstl/unixstl.h (in)compatibility with C compilation;
* fixed platformstl/platformstl.h (in)compatibility with C compilation;


## 1.9.1-beta31 - 6th December 2006

* comstl/interface/bad_interface_cast.hpp -> comstl/error/bad_interface_cast.hpp;
* comstl/interface/interface_cast.hpp -> comstl/conversion/interface_cast.hpp;
* comstl/interface/interface_traits.hpp -> comstl/util/interface_traits.hpp;
* comstl::interface_ptr is now deprecated, in favour of stlsoft::ref_ptr;
* comstl::co_create_instance() overloads now also take (a reference to) an instance of stlsof::ref_ptr<I>;
* comstl::interface_cast<>() function templates that cast between instances of the stlsoft::ref_ptr<> "smart pointer" wrappers;
* stlsoft::ref_ptr now takes a third (defaulted) template parameter, which defines the (intermediate) up-cast type when converting from concrete type to interface type;
* stlsoft::ref_ptr::set() method, to facilitate modification of an already constructed instance. (Previously the user was obliged to assign from a temporary instance.);
* winstl::get_kernel_handle shim (winstl/shims/attribute/get_kernel_handle.hpp);
* winstl::get_synch_handle shim (winstl/shims/attribute/get_synch_handle.hpp);
* winstl::event's member type handle_type renamed to synch_handle_type;
* winstl::process_mutex's member type handle_type renamed to synch_handle_type;
* winstl::semaphore's member type handle_type renamed to synch_handle_type;
* winstl/synch/functions.hpp -> winstl/synch/wait_functions.hpp;
* winstl::WaitForMultipleObjects() function suite renamed winstl::wait_for_multiple_objects(), and now implemented in terms of new winstl::get_synch_handle shim;


## 1.9.1-beta30 - 2nd December 2006

* UNIXSTL components spin_mutex and the atomic_???() function suite are now compatible with both architectures (PPC + Intel) on MAC OSX;


## 1.9.1-beta29 - 27th November 2006

* atlstl::Window class - a string access shim-aware enhancement to ATLs' Window class;
* COMSTL value policies throw exceptions if fail to copy;
* UNIXSTL and WinSTL spin_mutex is made into a template, and takes a policy that determines whether it yields on the spin. Use spin_mutex_yield for yielding, spin_mutex_no_yield for no yielding. spin_mutex is now a typedef for spin_mutex_no_yield. The old behaviour can be obtained by #define-ing the symbol STLSOFT_OLD_SPIN_MUTEX_BEHAVIOUR, in which case spin_mutex is a typedef for spin_mutex_yield;
* WinSTL's pid_sequence and process_module_sequence classes have been rendered slightly more efficient;


## 1.9.1-beta28 - 29th October 2006

* stlsoft::a2w() and stlsoft::w2a() char conversion functions (functionally the same as the WinSTL ones);
* fixed bug in winstl/shims/access/string/time.hpp that breaks Pantheios in UNICODE builds;


## 1.9.1-beta27 - 22nd October 2006

* stlsoft::trip_bool class template;
* stlsoft/functional/function_adaptors.hpp does not include stlsoft/functional/method_adaptors.hpp for GCC < 3.3;
* minor general changes in makefile structure;
* fixed for UNIX makefiles;


## 1.9.1-beta26 - 21st October 2006

* stlsoft::scoped_handle<void> specialisation for scoping APIs with 0 params;
* string access shims (in InetSTL) for struct in_addr;
* VC5 compatibility in ~50 files. (You may find it strange that VC5 compat is even an issue, but we have some older products that require VC5 compilation, and we want to put Pantheios into it. So, STLSoft has to be made to work with it ...);
* fix to stlsoft::integer_to_string() overloads to handle (unsigned) long in addition to all the others;


## 1.9.1-beta25 - 5th October 2006

* fixed #include omission stlsoft/conversion/byte_format_functions.hpp;
* fixed method omissions in stlsoft::special_string_instance_1;
* fixed bug in comstl::IDispatchImpl3::Invoke();
* winstl/util/struct_initialisers.hpp now handles case where WIN32_LEAN_AND_MEAN may have been defined;


## 1.9.1-beta24 - 24th September 2006

* stlsoft::basic_shim_string::internal_size();
* unixstl::process_mutex now allows for wrapping of an externally created pthread_mutex_t*;
* unixstl::thread_mutex now allows for wrapping of an externally created pthread_mutex_t*;
* fix minor bug in stlsoft::c_str_data_a(struct tm const *t) (located in stlsoft/shims/access/string/std/time.hpp) that resulted in heap allocation every time;
* fixed bug that prevented C-only compilation of platformstl/platformstl.h;
* unixstl/synch/atomic_functions.h now contains various feature detection symbols, e.g. UNIXSTL_HAS_ATOMIC_PREINCREMENT, UNIXSTL_HAS_ATOMIC_PREADD;
* tidying up of exception-safety in unixstl::process_mutex;
* introduction of exception throwing in unixstl::thread_mutex, to be conformant with unixstl::process_mutex;
* unixstl::spin_mutex now discriminates on the (new) symbol UNIXSTL_HAS_ATOMIC_WRITE;
* platformstl/synch/atomic_functions.h now contains various feature detection symbols, e.g. PLATFORMSTL_HAS_ATOMIC_PREINCREMENT, PLATFORMSTL_HAS_ATOMIC_PREADD;


## 1.9.1-beta23 - 17th September 2006

* mfcstl/collections/clist_adaptors.hpp: mfcstl::CList_iadaptor replaces the old mfcstl::list_adaptor class template;
* a whole load more directory changes. Very few now remain, and 1.9.1 proper is very close;


## 1.9.1-beta22 - 13th September 2006

* the following files were "moved" into stlsoft/util: options_verifier.hpp printf_traits.hpp true_typedef.hpp argument_proxies.hpp compiler_optimisation_traits.hpp constraints.hpp limit_traits.h sign_traits.hpp size_traits.hpp static_initialisers.hpp;
* the following files were "moved" into stlsoft/obsolete: first_class_promoter.hpp explicit_inheritance_veneer.hpp;
* fix of version numbers in stlsoft/stlsoft.h;


## 1.9.1-beta21 - 7th September 2006

* fix bug in stlsoft::member_selector_iterator (which crops up when compiling Pantheios with Visual C++ 8);


## 1.9.1-beta20 - 2nd September 2006

* comstl::bstr (comstl/string/bstr.hpp) - facade for BSTR;
* comstl::variant (comstl/util/variant.hpp) - facade for VARIANT;
* comstl::bstr_compare();
* new overloads of comstl::co_create_instance(), which takes a string, and attempts to resolve it with CLSIDFromProgID(), or CLSIDFromString();
* winstl::reg_get_dword_value() - retrieves a DWORD value from a reg key;


## 1.9.1-beta19 - 9th August 2006

* dotnetstl::check_cast custom cast function template (dotnetstl/conversion/check_cast.hpp);


## 1.9.1-beta18 - 7th August 2006

* stlsoft/string/special_string_instance.hpp: string access shims for stlsoft::special_string_instance_1 class template are now defined;
* atlstl/automation/automation_collections.hpp: atlstl::generic_automation_collection (and atlstl::generic_collection_base) now both can accept a template param for the (dual) interface from which they inherit - they used to inherit from IDispatch;


## 1.9.1-beta17 - 5th August 2006

* winstl/controls/dialog_functions.hpp: winstl::dialog_button_id_check unary function class;
* The method form of atlstl::get_MemberValue() now is a bit more flexible, in that the returned type and the method return value may be different (but must still be compatible);
* rangelib::integral_range now accepts [from,to) where to < from, and swaps the increment (if +ve) accordingly;
* big changes to winstl/util/struct_initialisers, which now cater to a large number of the Win32 API structures. (More to be added later, once I've written a Ruby script to do the rest automatically.);
* winstl::load_text_file() now throws an exception if the file cannot be opened;


## 1.9.1-beta16 - 25th July 2006

* stlsoft::byte_format() - powerful binary=>text formatting function;
* winstl::console_colour_scope - scoping class for Win32 console soon to be released; http://pantheios.org/);
* acestl::message_queue_sequence uses optimised scatter/slice IO technique described in "Extended STL, volume 1" (to be published at the end of the year, or early 2007), for faster processing of block copy operations;


## 1.9.1-beta15 - 18th July 2006

* More directory changes, particularly for the Template Meta-programming library;
* New container class: platformstl::cwd_stack - which is used to store current working directory checkpoints (via push(), and restore them via pop() - future enhancements to internals are planned, but interface likely to remain unchanged;
* A whole host of algorithms that've been hiding in the research branch for over a year are now brought into the main trunk, under include/stlsoft/algorithms/..;


## 1.9.1-beta14 - 15th July 2006

* More directory refactoring, particularly for the string access shims, <project>/shims/access/string.hpp;
* Function/method pointer adaptors now cope with void/non-void return, const/non-const methods, and cdecl/fastcall/stdcall calling conventions Note: Please make sure that you delete directory include/stlsoft/typefixer;


## 1.9.1-beta13 - 12th July 2006

* A massive amount of refactoring of the string access shims and their documentation;
* unixstl::module / winstl::module get_handle() method removed, replaced with get_module_handle();
* unixstl::process_mutex now throws exceptions (when compiled with exception-handling on) if any of the PThreads methods fail;


## 1.9.1-beta12 - 8th July 2006

* stlsoft::special_string_instance, which supports the "Special String Instance" pattern (see online docs for expl);
* unixstl::current_directory, winstl::current_directory, winstl::absolute_path, winstl::module_directory, winstl::module_filename, winstl::system_directory, winstl::windows_directory, are no longer separate classes, but rather specialisations (with different policies, as appropriate) of stlsoft::special_string_instance;
* stlsoft::is_same_type now works correctly in all circumstances with Borland, thanks to some work by Pablo Aguilar;
* unixstl::system_traits (unixstl/system/system_traits.hpp), containing non filesystem related elements previously in unixstl::filesystem_traits;
* winstl::system_traits (winstl/system/system_traits.hpp), containing non filesystem related elements previously in winstl::filesystem_traits;
* unixstl::filesystem_traits (unixstl/filesystem/filesystem_traits.hpp) now derives from unixstl::system_traits;
* winstl::filesystem_traits (winstl/filesystem/filesystem_traits.hpp) now derives from winstl::system_traits;
* lots and lots more directory re-arrangements, and addition of "better" documentation (to be seen currently at http://stlsoft.org/doc-1.9);


## 1.9.1-beta11 - 25th June 2006

* no changes;


## 1.9.1-beta10 - 18th June 2006

* stlsoft/string/copy_functions.hpp;
* atlstl::SupportErrorInfoImpl5 class template;
* platformstl/path_functions.hpp;
* unixstl/path_functions.hpp;
* winstl/path_functions.hpp;
* platformstl/sleep_functions.h;
* unixstl/sleep_functions.h;
* winstl/sleep_functions.h;
* unixstl::basic_file_path_buffer::copy() method;
* winstl::basic_file_path_buffer::copy() method;
* unixstl::filesystem_traits methods: str_pbrk(), str_end(), is_root_designator(), and various feature adjustments;
* unixstl::basic_path methods: clear(), operator [], copy();
* winstl::basic_path methods: clear(), operator [], copy();
* winstl::basic_findfile_sequence: new flags skipHiddenFiles and skipHiddenDirs;
* atlstl/string_access.hpp - bug fix in shim using declarations;
* stlsoft/system/commandline_parser.hpp - minor bug fix;


## 1.9.1-beta9 - 11th June 2006

* no changes;


## 1.9.1-beta8 - 7th June 2006

* no changes;


## 1.9.1-beta7 - 1st June 2006

* no changes;


## 1.9.1-beta6 - 28th May 2006

* atlstl::IDispatch2 and atlstl::IDispatch3 class templates (atlstl/multiple_dispatch.hpp);
* atlstl::get_ConstantValue() (atlstl/property_method_helpers.hpp);
* comstl::set_error_info() overloads;
* unixstl::dl_call() now can work with arbitrary types (by specialising unixstl::is_valid_dl_call_arg;
* winstl::dl_call() now can work with arbitrary types (by specialising winstl::is_valid_dl_call_arg;
* winstl::basic_path::pop_ext();
* WinSTL Control Panel library:;
* winstl/control_panel/functions.h;
* winstl/control_panel/exceptions.hpp;
* winstl/control_panel/applet_module.hpp;
* winstl::applet_module;
* winstl::applet;
* WinSTL ToolHelp library (written by Pablo Aguilar):;
* winstl::heap_sequence (winstl/toolhelp/heap_sequence.hpp);
* winstl::module_sequence (winstl/toolhelp/module_sequence.hpp);
* winstl::process_sequence (winstl/toolhelp/process_sequence.hpp);
* winstl::thread_sequence (winstl/toolhelp/thread_sequence.hpp);
* winstl::module::get();
* winstl::basic_reg_key_sequence::get();
* winstl::basic_reg_value_sequence::get();
* more shims for stlsoft::basic_simple_string;
* more shims for stlsoft/time_string_access.hpp;
* stlsoft::string_concatenator_iterator now works with Borland;


## 1.9.1-beta5 - 28th March 2006

* a heap of memory-related components now reside in /memory/ sub-directory, e.g. comstl/task_allocator.hpp => comstl/memory/task_allocator.hpp;
* same goes for many exceptions, e.g. stlsoft/contract_violation.hpp => stlsoft/exceptions/contract_violation.hpp;
* same goes for some containers, e.g. stlsoft/frequency_map.hpp => stlsoft/containers/frequency_map.hpp;
* same goes for WinSTL Registry library, which now resides in winstl/registry, e.g. winstl/registry/reg_key_sequence.hpp;
* stlsoft::ref2ptr generator function for function object classes that translate a reference into a pointer;
* a lot more function object classes and utilities will be incorporated when writing of the second volume of Extended STL commences in earnest;
* stlsoft::contiguous_diluter_iterator (stlsoft/iterators/contiguous_diluter_iterator.hpp) - "de-refines" iterators;
* stlsoft::null_output_iterator (stlsoft/iterators/null_output_iterator.hpp) - exactly what it says on the tin. ;-);
* stlsoft::unsorted_map (stlsoft/containers/unsorted_map.hpp) - a map that preserves the order of insertion;
* atlstl/automation_collections.hpp - COM collection helper classes. Still a bit of a work in progress;
* atlstl/enumerators.hpp - one of the useful Synesis enumerator templates moved over. There'll be more to come on this one;
* atlstl/property_method_helpers.hpp - more helpers, for getting prop value from result of a method call on self, or member;
* atlstl/support_error_info.hpp - new SupportErrorInfoImpl4 class template;
* comstl/acyclic_connector.hpp - comstl::acyclic_connector class template for allowing communication between two COM objects while avoiding a ref-count cycle;
* comstl/interface_function.h - useful functions brought over from Synesis COM libs;
* winstl::netapi_allocator (winstl/memory/netapi_allocator.hpp) - an allocator that wraps the Windows Network Buffer API;
* stlsoft/ref_ptr.hpp - an important fix that facilitates more safe heterogeneous assignment;
* winstl::event - no throws if event cannot be created (unless not compiling with exception-handling on);
* WinSTL Registry library has had a major reworking;


## 1.9.1-beta4 - 31st January 2006

* stlsoft::charset_tokeniser (stlsoft/charset_tokeniser.hpp) - a "refinement" of stlsoft::string_tokeniser, making it easy to tokenise using charsets (a la strtok()) without the mess of using custom comparators with string_tokeniser (which can be something of a drag);
* comstl::cloneable_cloning_policy (comstl/enumeration_policies.hpp) - a policy that enables comstl::enumerator_sequence to be used with enumerators that may, or may not, be cloneable;
* winstl::listbox_const_iterator (winstl/listbox_const_iterator.hpp) - an iterator class that is used in the refactored versions of winstl::listbox_sequence and winstl::combobox_sequence;
* winstl::shell_delete() function suite;
* stlsoft/tokeniser_functions.hpp => stlsoft/tokenising/tokeniser_functions.hpp;
* stlsoft::string_tokeniser (stlsoft/string_tokeniser.hpp);
* now uses c_str_data() and c_str_len() shims, rather than c_str_ptr();
* new skip_blank_tokens, that supercedes string_tokeniser_ignore_blanks;
* string_tokeniser_ignore_blanks deprecated;
* lots of general tidying up;
* comstl::enumerator_sequence now properly handles enumerators that may or may not be cloneable, by deferring a Clone() until the second time the sequence needs to be enumerated;
* inetstl::basic_findfile_sequence - moved exception policy to third template parameter, rather than second;
* winstl/listbox_sequence.hpp => winstl/controls/listbox_sequence.hpp;
* winstl/combobox_sequence.hpp => winstl/controls/combobox_sequence.hpp;
* winstl/shell_browse.hpp => winstl/shell/browse_for_folder.hpp. winstl::shell_browse() => winstl::browse_for_folder();
* comstl::degenerate_cloning_policy;


## 1.9.1-beta3 - 20th January 2006

* stlsoft/collections.hpp: contains new collection concept tags;
* stlsoft::external_iterator_invalidation (stlsoft/exceptions/external_iterator_invalidation.hpp): new exception class for representing iterator interruption by external agents;
* stlsoft::iteration_interruption (stlsoft/exceptions/iteration_interruption.hpp): a new exception class that acts as the base for iterator interruption;
* stlsoft::adapted_iterator_traits (stlsoft/adapted_iterator_traits.hpp): an omniscient iterator adaptor class that can detect iterator category, mutability, and element reference category (a new concept that is introduced in "Extended STL");
* stlsoft::filter_iterator (stlsoft/filter_iterator.hpp): an iterator adaptor class that can be used to filter out elements based on a predicate;
* stlsoft/transform_filter_iterator.hpp and stlsoft/filter_transform_iterator.hpp: contains creator functions for mixing filter_iterator and transform_iterator iterator adaptors;
* several new components for detecting standard library features, and assisting stlsoft\util\std\dinkumware_iterator_traits.hpp stlsoft\util\std\iterator_category_limiters.hpp stlsoft\util\std\stdio_overload_detectors.hpp;
* inetstl::basic_ftpdir_sequence (inetstl/ftpdir_sequence.hpp): a new collection class that provides a vector-like interface over the contents of an FTP server directory; implemented in terms of inetstl::basic_findfile_sequence;
* mfcstl::CString_cadaptor and mfcstl::CString_iadaptor (mfcstl/cstring_adaptors.hpp): class and instance adaptors for CString, dragging it kicking and screaming into conformance with std::basic_string;
* rangelib::range_exception and rangelib::empty_range_exception (rangelib/exceptions.hpp): new exception classes used by RangeLib components;
* rangelib::filter_sequence (rangelib/filtered_sequence.hpp): a new creator function that returns an instance of range_lib::filtered_range specialised with a rangelib::sequence_range applied to the given STL sequence;
* rangelib::iterator_range (rangelib/iterator_range.hpp): a new class that adapts a pair of iterators to the Range concept;
* winstl::child_window_sequence (winstl/child_window_sequence.hpp): a new class that presents an STL collection over the set of child windows of a given window;
* stlsoft::auto_buffer has the 2nd and 3rd template parameters reversed. The internal array size parameter is now 2nd, and the allocator parameter is now 3rd. All STLSoft components are updated accordingly. Backwards compatibility is provided in the form of stlsoft::auto_buffer_old;
* stlsoft::proxy_ptr is renamed to stlsoft::ptr_proxy. The old form is available for backwards compatibility;
* winstl::window_peer_sequence is now implemented in terms of new zorder_sequence_base, as discussed in the chapter "Travelling Back and Forth on the Z-Plane" from "Extended STL";
* mfcstl::cstring_veneer (mfcstl_cstring_veneer.h) is now deprecated, in favour of the new mfcstl::CString_cadaptor;
* stlsoft/filter_iterator.hpp => stlsoft/iterators/filter_iterator.hpp;
* stlsoft/member_traits.hpp => stlsoft/meta/member_traits.hpp;
* stlsoft/type_traits.hpp => stlsoft/meta/base_type_traits.hpp;
* stlsoft_array_proxy.h => stlsoft/array_proxy.hpp;
* stlsoft_container_base.h => stlsoft/obsolete/container_base.hpp;
* stlsoft_proxy_ptr.h => stlsoft/ptr_proxy.hpp;


## 1.9.1-beta2 - 27th December 2005

* stlsoft::exception_string class. (Replaces simple_string in exception classes);
* stlsoft::string_concatenator_iterator;
* stlsoft::tref_reverse_iterator;


## 1.9.1-beta1 - 20th December 2005

* includes alpha version of new XMLSTL sub-project;
* (nearly) completes the change of directory structure, e.g. from winstl_shell_allocator.h => winstl/shell_allocator.hpp;
* several new components;
* STLSOFT_CDECL_VALUE (1), STLSOFT_FASTCALL_VALUE(2) and STLSOFT_STDCALL_VALUE (3) to stlsoft.h;
* More operating systems detected in unixstl.h;
* Operating system family detection in unixstl.h;
* stlsoft::active_end_iterator_exhaustion (stlsoft/exceptions/active_end_iterator_exhaustion.hpp);
* stlsoft::ostream_iterator (stlsoft/iterators/ostream_iterator.hpp) - an enhancement to std::ostream_iterator, which supports prefix and suffix;
* stlsoft::transform_iterator.hpp (stlsoft/iterators/transform_iterator.hpp);
* comstl/stream_functions.h;
* mfcstl::CArray_cadaptor / mfcstl::CArray_iadaptor - class and instance adaptors for the MFC CArray family of containers to STL interfaces;
* platformstl::environment_map (platformstl/environment_map.hpp);
* winstl::dl_call() - Extremely powerful Dynamic Library Function invocation;
* winstl/console_functions.h;
* unixstl::dl_call() - Extremely powerful Dynamic Library Function invocation;
* dotnetstl/string_access.hpp and dotnetstl/string_accessor.hpp have been updated to support VC++ 8 hat syntax;
* stlsoft::ref_ptr now supports equality comparison;
* stlsoft::shared_ptr::use_count();
* stlsoft::shared_ptr contract enforcements;
* winstl::pid_sequence now supports reverse iteration;
* winstl::process_module_sequence now supports reverse iteration;
* stlsoft::string_tokeniser::const_iterator declared as forward iterator;
* winstl/find_file_sequence.hpp - fix for bug when zero-length sub-path matched;

<!-- ########################### end of file ########################### -->
