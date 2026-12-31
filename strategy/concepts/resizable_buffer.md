# STLSoft - Resizeable Buffer <!-- omit in toc -->

Detailed note for the **Resizeable Buffer** concept. **[CONCEPTS.md](../../CONCEPTS.md)** keeps a short summary. The filename uses **resizable**; the concept, template parameter, helper, and identifiers still use the historical spelling **resizeable**. Rename work is tracked on **[TODO.md](../../TODO.md)** (**1.11.14**).


## Table of Contents <!-- omit in toc -->

- [Introduction](#introduction)
- [Classic buffer-and-length OS APIs](#classic-buffer-and-length-os-apis)
  - [What goes wrong](#what-goes-wrong)
  - [Gold standard: probe, then fill](#gold-standard-probe-then-fill)
- [The Resizeable Buffer concept](#the-resizeable-buffer-concept)
  - [Motivation](#motivation)
  - [Requirements](#requirements)
  - [Models and non-models](#models-and-non-models)
  - [Helper: `resizeable_buffer_resize`](#helper-resizeable_buffer_resize)
  - [Contract for traits overloads that take an `rb`](#contract-for-traits-overloads-that-take-an-rb)
- [Instances in code](#instances-in-code)
- [Underlying functions](#underlying-functions)
- [UnixSTL / WinSTL pairing inconsistencies](#unixstl--winstl-pairing-inconsistencies)
  - [Leaf buffer contracts](#leaf-buffer-contracts)
  - [Home and environment sources](#home-and-environment-sources)
  - [`rb` protocol](#rb-protocol)
  - [Presence and wchar completeness](#presence-and-wchar-completeness)
  - [Name-alike semantics](#name-alike-semantics)
  - [Last-error on resize failure](#last-error-on-resize-failure)
- [Drill-down graphs](#drill-down-graphs)
  - [Helper](#helper)
  - [WinSTL `system_traits`](#winstl-system_traits)
  - [WinSTL `filesystem_traits`](#winstl-filesystem_traits)
  - [UnixSTL `system_traits`](#unixstl-system_traits)
  - [UnixSTL `filesystem_traits`](#unixstl-filesystem_traits)
  - [Internal scratch uses](#internal-scratch-uses)
- [See also](#see-also)


## Introduction

**Resizeable Buffer** is a structural concept used by **UnixSTL** /
**WinSTL** `system_traits` and `filesystem_traits` overloads that take a
generic `rb` rather than a raw pointer and length. **platformstl**
`system_traits` / `filesystem_traits` are aliases of the matching
UnixSTL or WinSTL traits, so the same `rb` overloads appear there.

`char` and `wchar_t` specialisations share an `rb` shape unless a row in
the tables below says otherwise.


## Classic buffer-and-length OS APIs

A large class of operating-system and C library functions take a
**destination buffer** and a **capacity** (in characters or bytes), and
return either a written length or a failure code. Familiar examples
include `getcwd` / `_getcwd`, `GetCurrentDirectory`,
`GetEnvironmentVariable`, `ExpandEnvironmentStrings`, and
`GetModuleFileName`.

Callers typically need either:

* to **fill** a buffer they already own; or
* to **discover** how large a buffer is required before allocating;


### What goes wrong

Historical APIs do not share one contract. Common failure modes include:

* **Fixed ceilings** — e.g. relying solely on `_MAX_PATH` / `PATH_MAX`,
  which is wrong for long paths and for systems without a compile-time
  maximum;
* **Truncation without a true demand** — e.g. raw Windows'
  [`GetModuleFileName`](https://learn.microsoft.com/en-us/windows/win32/api/libloaderapi/nf-libloaderapi-getmodulefilenamew)
  may truncate into the supplied buffer and return a value equal to the
  capacity, without reporting the size that would have been sufficient
  (callers then grow-and-retry, or wrap the API);
* **Ambiguous “empty destination”** — passing a **non-null** buffer with
  **capacity 0** is *not* a reliable size probe on many APIs: it often
  means “write nothing into this empty buffer” and returns `0` or fails,
  rather than returning the required length;
* **Inconsistent NUL character accounting** — some returns count the
  terminating `NUL`, some do not, and some change meaning between the
  “too small” and “success” cases;


### Gold standard: probe, then fill

The normative, unambiguous pattern preferred in **STLSoft** facades is a
**two-phase** protocol:

1. **Probe** — call with a **null** buffer and a **zero** capacity
   (`buff == nullptr` and `cch == 0`). The function returns a **demand**:
   a character count of *at least* the full result length **plus one** for
   the terminating `NUL` (it may return more than that minimum);
2. **Allocate** — obtain storage of at least that demand (stack, heap,
   `auto_buffer`, `vector`, …);
3. **Fill** — call again with a non-null buffer and that capacity. On
   success the return is the **length of the string excluding the
   `NUL`**;

Preconditions on the raw overloads take the form:

```text
0 == cch  ||  nullptr != buff
```

so that a zero capacity is allowed **only** when the buffer pointer is
null (the probe), and a non-null buffer always has a positive capacity
for a fill.

**Do not** probe by passing a non-null buffer with length zero. That
conflates “empty destination” with “size query” and is not portable
across OS APIs. Prefer **null buffer + zero length** for the probe;
wrappers that must paper over defective native APIs (such as
`GetModuleFileName`) should still *present* this gold contract to their
callers.

This probe-vs-fill convention is the gold standard summarised in the
discussion of required-length probing
([Ask Brave — probe with 0 length vs null buffer](https://search.brave.com/ask?q=What+about+when+wanting+to+probe+the+actual+required+length.+Should+the+caller+pass+0+length%2C+or+NUL...&source=quick-answer-followup&conversation=09aef0cd1c6f4bfdcbbb5fc05969c1dbd832)).


## The Resizeable Buffer concept


### Motivation

Repeating probe / allocate / fill at every call site is verbose and
easy to get wrong (especially NUL accounting and failure paths).
**STLSoft** therefore offers overloads that take a **resizeable
buffer** — any contiguous, resizable character sequence that can grow
to the demanded size — and perform the two-phase protocol internally.


### Requirements

A type `T` models **Resizeable Buffer** for an element type `CharT` when
it provides at least:

| Member | Meaning |
| --- | --- |
| `value_type` | Element type (typically `char` or `wchar_t`); |
| `size_type` | Unsigned size type; |
| `size() const` | Number of elements currently managed (**including** the trailing `NUL` when the buffer is used as a C-string). Emptiness is `0 == size()`; |
| `operator[](size_type)` | Mutable access; contiguous storage so that `&rb[0]` addresses the first element when `size() > 0`; invalid to call when `0 == size()`; |
| `operator[](size_type) const` | Const access (needed by read-only helpers such as `has_dir_end`); invalid to call when `0 == size()`; |
| `resize(size_type)` | Change the number of managed elements. May return `bool` (`true` on success) or `void` (failure via exception or as documented for that type); |

A model may still provide `empty()`, but generic Resizeable Buffer code
does not require it.

A model may still provide `data()`, but generic Resizeable Buffer code
addresses the contiguous base as `&rb[0]` when `0 != size()` and does
not require `data()`.

**Invariants** assumed by path-oriented APIs:

* when `0 != size()`, `rb[size() - 1] == CharT(0)` (trailing `NUL`);
* `resize` **preserves** existing elements up to the new size when
  shrinking or growing (so helpers such as `ensure_dir_end` may append
  in place);
* storage is **contiguous**;


### Models and non-models

| Type | Models? | Notes |
| --- | --- | --- |
| `stlsoft::auto_buffer<CharT>` | ✅ | Preferred; `resize` returns `bool`; use `resizeable_buffer_resize` for maximum flexibility; |
| `std::vector<CharT>` | ✅ | `resize` returns `void`; use `resizeable_buffer_resize` for maximum flexibility; |
| `stlsoft::basic_path_buffer<…>` | ❌ | `size()` **excludes** the `NUL`; off-by-one if passed as an `rb`; NOTE: this component to be deprecated soon; |
| `winstl::basic_file_path_buffer<…>` | ❌ | `resize` is a no-op in some specialisations; NOTE: this component to be deprecated soon; |


### Helper: `resizeable_buffer_resize`

Declared in
[`stlsoft/util/resizeable_buffer_helpers.hpp`](../../include/stlsoft/util/resizeable_buffer_helpers.hpp)
(Doxygen on the file and on the function documents parameters, return
values, failure policy, and the expectation that callers set
`ENOMEM` / `ERROR_OUTOFMEMORY` themselves).

`stlsoft::resizeable_buffer_resize(rb, newSize)` invokes `rb.resize(newSize)`
whether that member returns `bool` or `void`, and whether `resize` is a
one-argument member or a two-argument member with a defaulted fill (as on
pre-C++11 `std::vector`), and always returns `bool` (`true` on success).
Prefer it over calling `rb.resize` directly in generic code.


### Contract for traits overloads that take an `rb`

Overloads of the form `get_*(…, T_resizeableBuffer& rb)` (and similar)
should follow this gold sequence:

1. **Probe** via the raw overload with a null buffer and zero capacity;
2. If the probe returns `0` (failure) — **leave `rb` unchanged**, do
   **not** take `&rb[0]`, return `0`;
3. If `rb.size() < cchRequired` — call `resizeable_buffer_resize(rb,
   cchRequired)`; on failure set an appropriate out-of-memory status
   (`ENOMEM` / `ERROR_OUTOFMEMORY`) and return `0` without taking
   `&rb[0]` on an empty buffer;
4. **Fill** via the raw overload into `&rb[0]` with capacity `rb.size()`;
5. Optional out-parameters that point into the result (e.g. a basename
   pointer) are computed **only after** the final fill — never
   across a resize;

On success, the return value matches the raw fill overload (typically
the string length **excluding** the `NUL`). The buffer’s `size()` remains
the allocated demand (typically at least length + 1).

Some older WinSTL `system_traits` `rb` overloads still make a first call
with the **current** `rb` contents when `0 != rb.size()`, then grow if
that call reports a larger demand (**TODO.md** **G4** / **P1**).


## Instances in code

Each row is one `rb` consumer. Wide twins are listed with the narrow
row unless the implementation differs. **Declare-only** means the
overload is present in the header without a definition.

| Instance | Site | Char | `wchar_t` | `rb` protocol | Underlying function(s) |
| --- | --- | --- | --- | --- | --- |
| `stlsoft::resizeable_buffer_resize(rb, n)` | [`stlsoft/util/resizeable_buffer_helpers.hpp`](../../include/stlsoft/util/resizeable_buffer_helpers.hpp) | n/a | n/a | invokes `rb.resize(n)` | `T::resize`; |
| `get_current_process_path(rb, ppFile)` | `winstl::system_traits` | ✅ | ✅ | gold probe `NULL`/`0` | `GetModuleFileNameA` / `W` via `WINSTL_API_INTERNAL_DynamicLinkLibrary_GetModuleFileNameA` / `W`; `winstl_C_find_last_path_name_separator_len_m` / `_w`; |
| `get_module_filename(hModule, rb)` | `winstl::system_traits` | ✅ | ✅ | opportunistic first call on current `rb` | same `GetModuleFileName` wrapper; |
| `get_module_directory(hModule, rb)` | `winstl::system_traits` | ✅ | ✅ | gold | `get_module_filename` then `str_rchr` on `'\\'`; |
| `get_system_directory(rb)` | `winstl::system_traits` | ✅ | ✅ | opportunistic | `GetSystemDirectoryA` / `W` via `WINSTL_API_INTERNAL_SystemInformation_GetSystemDirectoryA` / `W`; |
| `get_windows_directory(rb)` | `winstl::system_traits` | ✅ | ✅ | opportunistic | `GetWindowsDirectoryA` / `W` via `WINSTL_API_INTERNAL_SystemInformation_GetWindowsDirectoryA` / `W`; |
| `get_home_directory(rb)` | `winstl::system_traits` | ✅ | ✅ | opportunistic | `winstl_C_get_home_directory_a` / `_w` → `WINSTL_API_INTERNAL_System_get_home_directory_a_` / `_w_` → `GetEnvironmentVariableA` / `W` for `USERPROFILE`, then `HOMEDRIVE` + `HOMEPATH`; |
| `get_environment_variable(name, rb)` | `winstl::system_traits` | ✅ | ✅ | opportunistic | `GetEnvironmentVariableA` / `W` via `WINSTL_API_INTERNAL_SystemInformation_GetEnvironmentVariableA` / `W`; |
| `expand_environment_strings(src, rb)` | `winstl::system_traits` | ✅ | ✅ | opportunistic | `ExpandEnvironmentStringsA` / `W`; |
| `ensure_dir_end(rb)` | `winstl::filesystem_traits` | ✅ | ✅ | grow `+1` in place | `has_dir_end(rb)`; `path_name_separator()`; |
| `has_dir_end(rb)` | `winstl::filesystem_traits` | ✅ | ✅ | inspect only | `is_path_name_separator(rb[size-2])`; |
| `remove_dir_end(rb)` | `winstl::filesystem_traits` | ✅ | ✅ | shrink in place | `remove_dir_end(&rb[0], n-1, …)`; |
| `get_full_path_name(fileName, rb)` | `winstl::filesystem_traits` | ✅ | ✅ | gold | `GetFullPathNameA` / `W`; quoted-path handling on some compilers; |
| `get_short_path_name(fileName, rb)` | `winstl::filesystem_traits` | ✅ | ✅ | gold | `GetShortPathNameA` / `W`; |
| `get_current_directory(rb)` | `winstl::filesystem_traits` | ✅ | ✅ | gold | `GetCurrentDirectoryA` / `W`; |
| `get_current_process_path(rb, ppFile)` | `unixstl::system_traits` | ✅ | — | gold | `unixstl_C_get_current_process_path_m`; `unixstl_C_find_last_path_name_separator_len_m`; |
| `get_home_directory(rb)` | `unixstl::system_traits` | ✅ gold | ⚠️ `rb.resize` | char: gold; wchar: probe then unconditional `rb.resize` | `unixstl_C_get_home_directory_a` / `_w` → `getenv("HOME")` (Windows / UNIXem may synthesise from `HOMEDRIVE` + `HOMEPATH`); |
| `get_environment_variable(name, rb)` | `unixstl::system_traits` | ✅ gold + `+1` | ⚠️ `rb.resize`, no `+1` | char: gold; wchar: probe then `rb.resize` | `getenv`; wchar also `stlsoft_C_wcstombs` / `stlsoft_C_mbstowcs`; |
| `expand_environment_strings(src, rb)` | `unixstl::system_traits` | ⬜ | ⬜ | declare-only | none in this tree (**TODO.md** **G1**); |
| `ensure_dir_end(rb)` | `unixstl::filesystem_traits` | ✅ | ✅ | grow `+1` in place | `has_dir_end(rb)`; `path_name_separator()`; |
| `has_dir_end(rb)` | `unixstl::filesystem_traits` | ✅ | ✅ | inspect only | `is_path_name_separator(rb[size-2])`; |
| `remove_dir_end(rb)` | `unixstl::filesystem_traits` | ✅ | ✅ | shrink in place | `remove_dir_end(&rb[0], n-1, …)` (strip **all** trailing separators); |
| `get_full_path_name(fileName, rb)` | `unixstl::filesystem_traits` | ✅ | ⬜ | gold on `char` | `get_full_path_name_impl` / `_impl2`; `getcwd` / `_getcwd`; |
| `get_short_path_name(fileName, rb)` | `unixstl::filesystem_traits` | ✅ | ⬜ | forwards to full path | same as `get_full_path_name(fileName, rb)`; |
| `get_current_directory(rb)` | `unixstl::filesystem_traits` | ✅ | — | gold | `getcwd` / `_getcwd` via `call_getcwd_`; |
| `get_current_directory(cwd)` scratch | `unixstl::filesystem_traits<char>::get_full_path_name_impl2` | ✅ | — | uses the `rb` cwd overload on `auto_buffer` | `get_current_directory(rb)` → `getcwd`; |
| `resizeable_buffer_resize(cwd, …)` scratch | same `_impl2` (Windows drive-relative join) | ✅ | — | grows the `auto_buffer` model | `auto_buffer::resize`; |

`get_host_name` and `get_user_name` have buffer-and-length overloads only.


## Underlying functions

Insufficient-buffer behaviour is the **raw** / leaf contract that an
`rb` overload relies on. **Probe** is `NULL` buffer and capacity `0`.
**Fill success** returns the string length **excluding** the `NUL`
unless noted.

| Function | Probe (`NULL`, `0`) | Insufficient non-null buffer | Fill success | Notes |
| --- | --- | --- | --- | --- |
| `WINSTL_API_INTERNAL_DynamicLinkLibrary_GetModuleFileNameA` / `W` | retries on stack (`2 * MAX_PATH`) then heap (`NT_MAX_PATH`); returns **`2 + length`** | same retry; returns **`2 + length`**; sets `ERROR_INSUFFICIENT_BUFFER` when capacity was non-zero | length excluding `NUL` | wraps raw `GetModuleFileName`, which truncates and returns the capacity; |
| `GetModuleFileNameA` / `W` (raw) | not a size query | truncates, writes `NUL` if capacity `> 0`, returns capacity | length excluding `NUL` | WinSTL never exposes this contract to callers; |
| `WINSTL_API_INTERNAL_SystemInformation_GetSystemDirectoryA` / `W` | required size **including** `NUL`; clears `ERROR_INSUFFICIENT_BUFFER` | returns required size including `NUL`; sets `ERROR_INSUFFICIENT_BUFFER`; writes `buffer[0] = 0` | length excluding `NUL` | |
| `GetSystemDirectoryA` / `W` | required size including `NUL` | required size including `NUL` | length excluding `NUL` | leaf of the internal wrapper; |
| `WINSTL_API_INTERNAL_SystemInformation_GetWindowsDirectoryA` / `W` | required size including `NUL`; clears `ERROR_INSUFFICIENT_BUFFER` | required size including `NUL`; sets `ERROR_INSUFFICIENT_BUFFER`; writes `buffer[0] = 0` | length excluding `NUL` | |
| `GetWindowsDirectoryA` / `W` | required size including `NUL` | required size including `NUL` | length excluding `NUL` | |
| `WINSTL_API_INTERNAL_System_get_home_directory_a_` / `_w_` | `GetEnvironmentVariable` on `USERPROFILE` (demand including `NUL`); else `HOMEDRIVE` + `HOMEPATH` into local `MAX_PATH` scratch, demand `cchDrive + cchDirectory + 1` | `USERPROFILE` path: if `cchBuffer < dw_up` and capacity non-zero, sets `ERROR_INSUFFICIENT_BUFFER` and `buffer[0] = 0`, returns `dw_up`. Fallback path: returns `cchDrive + cchDirectory + 1` | length excluding `NUL` | |
| `GetEnvironmentVariableA` / `W` | required size including `NUL` | required size including `NUL` | length excluding `NUL` | missing name → `0` and `ERROR_ENVVAR_NOT_FOUND`; |
| `WINSTL_API_INTERNAL_SystemInformation_GetEnvironmentVariableA` / `W` | required size including `NUL`; clears `ERROR_INSUFFICIENT_BUFFER` | required size including `NUL`; sets `ERROR_INSUFFICIENT_BUFFER`; writes `buffer[0] = 0` | length excluding `NUL` | |
| `ExpandEnvironmentStringsA` | required size including `NUL` | required size including `NUL` | length including `NUL` (Win32) | WinSTL `char` raw overload returns the API result unchanged; |
| `ExpandEnvironmentStringsW` | required size including `NUL` | required size including `NUL`; WinSTL `wchar` raw overload writes `buffer[0] = 0` when `cchBuffer < r` | length including `NUL` | |
| `GetFullPathNameA` / `W` | required size including `NUL` | required size including `NUL` | length excluding `NUL` | WinSTL wrapper may set `ERROR_FILENAME_EXCED_RANGE` on failure for long names; |
| `GetShortPathNameA` / `W` | required size including `NUL` | required size including `NUL` | length excluding `NUL` | |
| `GetCurrentDirectoryA` / `W` | required size including `NUL` | required size including `NUL` | length excluding `NUL` | |
| `unixstl_C_get_current_process_path_m` | returns `len + 1` | writes at most `cch - 1` characters plus `NUL`; returns `len + 1` | length excluding `NUL` | process image via `proc_pidpath` / `_NSGetExecutablePath` + `realpath` (macOS), `readlink("/proc/self/exe")` (Linux), `sysctl(KERN_PROC_PATHNAME)` (BSD), `getexecname` + `realpath` (Solaris), or `GetModuleFileNameA` (Windows / UNIXem); `ENOSYS` otherwise; |
| `unixstl_C_get_home_directory_a` | `strlen(HOME) + 1` | `stlsoft_C_string_copy_with_nul_a`: if capacity `>= 2` writes `capacity - 1` characters plus last-slot `NUL` and returns `capacity - 1`; capacity `1` writes nothing and returns `0` | length excluding `NUL` | missing `HOME` → `0`; |
| `unixstl_C_get_home_directory_w` | converted length `+ 1` | writes converted characters that fit, last-slot `NUL`, returns `cchBuffer - 1` | converted length excluding `NUL` | conversion failure → `0`; |
| `unixstl::system_traits<char>::get_environment_variable` | `strlen(value)` **excluding** `NUL` | copies `min(len, cch)` characters; writes `NUL` only when `writtenLen < cch`; returns `min(len, cch)` | length excluding `NUL` | `rb` overload adds `+1` after the probe; |
| `unixstl::system_traits<wchar_t>::get_environment_variable` | converted length **excluding** `NUL` | same truncation shape as the `char` overload, after `mbstowcs` | converted length excluding `NUL` | wchar `rb` overload currently resizes to the excluding-`NUL` probe; |
| `getcwd` / `_getcwd` via `unixstl::filesystem_traits<char>::get_current_directory` | internal scratch `getcwd` then `1 + strlen` | copies `min(len, cch)` characters; writes `NUL` only when `n < cch`; returns `n` | length excluding `NUL` | `getcwd` failure → `0`; |
| `unixstl::filesystem_traits<char>::get_full_path_name` | `get_full_path_name_impl2` with `NULL` buffer returns required `+ 1` | truncated copy; returns `cchBuffer` | length excluding `NUL` | wildcards `<>|*?` → `0` / `ENOENT`; empty name treated as `"."`; |
| `stlsoft_C_string_copy_with_nul_a` | capacity `0` writes nothing and returns `0` | writes `cchDest - 1` characters plus `NUL`, returns `cchDest - 1` | `cchSrc` | used by `unixstl_C_get_home_directory_a` fill; |
| `stlsoft::resizeable_buffer_resize` | n/a | n/a | `true` | `false` only when `resize` returns `bool` / `ss_bool_t` and that call failed; does **not** set last-error; |


## UnixSTL / WinSTL pairing inconsistencies

The instance and underlying-function tables list each form on its own
row. This section pairs the **UnixSTL** and **WinSTL** names that look
like the same operation, and records where the contracts still differ.
Those leaf splits are what **PlatformSTL** inherits: `platformstl`
`system_traits` / `filesystem_traits` are aliases of the matching
UnixSTL or WinSTL traits, and
`platformstl_C_get_home_directory_a` / `_w` forward to the matching
`unixstl_C_*` or `winstl_C_*` C API. A portable caller therefore sees
whichever OS contract the alias selected.

**Intersecting Conformance** (see **README.md**) is the higher-level
consequence: similar UnixSTL / WinSTL surfaces are structurally
conformant only to the degree of identical functionality. The gold
`rb` probe-then-fill overload can hide some leaf splits (it always
sizes from a `NULL` / `0` query). A raw fill-once caller, or a caller
that inspects last-error, truncation, or the short-buffer return, still
sees the pairing.


### Leaf buffer contracts

**Probe** is `NULL` buffer and capacity `0`. **Fill success** returns
the string length **excluding** the `NUL` unless noted. Char forms are
shown; wide twins follow the same split unless a cell says otherwise.

| Pair | UnixSTL | WinSTL | Probe | Insufficient non-null buffer | Why the pairing still matters |
| --- | --- | --- | --- | --- | --- |
| `get_home_directory` | `unixstl_C_get_home_directory_a` / `_w` | `winstl_C_get_home_directory_a` / `_w` → `WINSTL_API_INTERNAL_System_get_home_directory_a_` / `_w_` | both return demand **including** `NUL` (Unix `strlen(HOME) + 1` or converted length `+ 1`; Win `GetEnvironmentVariable` demand, or `cchDrive + cchDirectory + 1` on the fallback path) | **Unix:** truncated write via `stlsoft_C_string_copy_with_nul_a` (multibyte: capacity `>= 2` writes `capacity - 1` characters plus last-slot `NUL` and returns `capacity - 1`; capacity `1` writes nothing and returns `0`); wide always writes last-slot `NUL` and returns `cchBuffer - 1`. Required size is **not** returned. **Win:** `GetEnvironmentVariable` / fallback path returns demand **including** `NUL`; when capacity is non-zero, sets `ERROR_INSUFFICIENT_BUFFER` and writes `buffer[0] = 0`; | exemplar split. `platformstl_C_get_home_directory_*` is one C name with two OS contracts. A caller that sizes from a short-buffer return works on Windows and fails on UNIX; |
| `get_environment_variable` | `unixstl::system_traits` over `getenv` (wchar converts via `wcstombs` / `mbstowcs`) | `GetEnvironmentVariableA` / `W` via the internal wrappers | **Unix:** returns length **excluding** `NUL`. **Win:** returns required size **including** `NUL`; wrapper clears `ERROR_INSUFFICIENT_BUFFER`; | **Unix:** copies `min(len, cch)` characters; writes `NUL` only when `writtenLen < cch`; returns `min(len, cch)` (so `cch == len` can leave the buffer without a `NUL`). **Win:** returns demand including `NUL`; wrapper sets `ERROR_INSUFFICIENT_BUFFER` and writes `buffer[0] = 0`; | Unix `char` `rb` overload must add `+1` after the probe. Win `rb` overload can resize to the probe result. Probe accounting is not interchangeable; |
| `get_current_directory` | `getcwd` / `_getcwd` via `call_getcwd_` | `GetCurrentDirectoryA` / `W` | both include `NUL` on a `0` capacity query (Unix `1 + strlen`) | **Unix:** copies `min(len, cch)`; writes `NUL` only when `n < cch`; returns `n`. **Win:** returns required size including `NUL`; | gold `rb` overloads both probe with capacity `0`, so the `rb` path is aligned. A raw fill-once caller that treats return `== cch` as “need a larger buffer” is guessing on UNIX; |
| `get_full_path_name` | `get_full_path_name_impl` / `_impl2` | `GetFullPathNameA` / `W` | both include `NUL` (Unix required `+ 1`) | **Unix:** truncated copy; returns `cchBuffer`. **Win:** returns required size including `NUL`; | same raw-fill split as cwd. Unix also rejects wildcards `<>|*?` with `ENOENT`; empty name is treated as `"."`; |
| `get_current_process_path` | `unixstl_C_get_current_process_path_m` | `WINSTL_API_INTERNAL_DynamicLinkLibrary_GetModuleFileNameA` / `W` wrapping raw `GetModuleFileName` | both accept `NULL` / `0` as a size query | **Unix:** writes as much as fits; returns **at least** `length + 1`. **Win:** wrapper retries on stack then heap; insufficient returns **`2 + length`**; sets `ERROR_INSUFFICIENT_BUFFER` when capacity was non-zero. Raw `GetModuleFileName` itself truncates and returns the capacity — WinSTL does not expose that contract; | both `rb` overloads are gold. Demand on insufficient may exceed true `length + 1` on both sides, so callers must treat the query as “at least”, not as equality; |
| `expand_environment_strings` | declare-only (ANSI + wide; C-string and `rb`) | `ExpandEnvironmentStringsA` / `W` | Win returns required size including `NUL` | Win: required size including `NUL`; fill success is length **including** `NUL` (Win32). Wide WinSTL raw overload writes `buffer[0] = 0` when `cchBuffer < r`; | **TODO.md** **G1**. Callers such as **include/platformstl/filesystem/cwd_stack.hpp** will fail to link on UNIX if they invoke the UnixSTL stubs; |


### Home and environment sources

Even when both forms succeed, the path they report is not the same
lookup:

| Pair | UnixSTL source | WinSTL source | UNIXem / Windows-hosted UnixSTL |
| --- | --- | --- | --- |
| `get_home_directory` | `HOME` via `getenv` | `USERPROFILE` via `GetEnvironmentVariable`, then `HOMEDRIVE` + `HOMEPATH` | UnixSTL synthesises `HOME` from `HOMEDRIVE` + `HOMEPATH` when `HOME` is absent. It does **not** read `USERPROFILE`. WinSTL does **not** read `HOME`; |
| `get_environment_variable` | `getenv` (case-sensitive on UNIX; case-insensitive under UNIXem) | `GetEnvironmentVariable` (case-insensitive) | same OS rule as the host; |
| `expand_environment_strings` | unimplemented | `ExpandEnvironmentStrings` (`%NAME%`) | UNIX `$NAME` / `${NAME}` expansion is not implemented in this tree; |


### `rb` protocol

Gold probe-then-fill is the documented contract. Several paired `rb`
overloads still differ in how they probe, resize, or fail.

| Pair | UnixSTL `rb` | WinSTL `rb` | Split |
| --- | --- | --- | --- |
| `get_home_directory(rb)` | `char`: gold (always `NULL` / `0` probe). `wchar_t`: probe then unconditional `rb.resize(cchRequired)` with no gold failure path and no empty-buffer guard; | opportunistic: first call uses the current `rb` when `0 != rb.size()`, then grows if that call reports a larger demand; always fills a second time (**TODO.md** **G4** / **P1**); | three protocols for one name; |
| `get_environment_variable(name, rb)` | `char`: gold, and adds `+1` because the raw probe excludes `NUL`. `wchar_t`: probe then `rb.resize` to the excluding-`NUL` length, with no `+1` and no gold failure path; | opportunistic; Win32 probe already includes `NUL`, so resize uses that demand; | Unix wide `rb` can resize one short of the fill demand; |
| `expand_environment_strings(src, rb)` | declare-only | opportunistic | Unix has no implementation to align; |
| `get_current_process_path(rb, ppFile)` | gold (`char` only) | gold | protocol matches; wchar Unix form is absent; |
| `get_current_directory(rb)` / `get_full_path_name(..., rb)` / `get_short_path_name(..., rb)` | gold on `char`; `wchar_t` declare-only | gold on `char` and `wchar_t` | Unix wide filesystem `rb` overloads are not defined; |
| `ensure_dir_end(rb)` / `remove_dir_end(rb)` | grow `+1` or shrink in place; resize failure → `ENOMEM` | same shape; resize failure → `ERROR_OUTOFMEMORY` | last-error code differs; |


### Presence and wchar completeness

| Operation | UnixSTL `char` | UnixSTL `wchar_t` | WinSTL `char` / `wchar_t` |
| --- | --- | --- | --- |
| `get_current_process_path` (raw and `rb`) | defined | not declared | defined; |
| `get_home_directory` / `get_environment_variable` (`rb`) | defined | defined (wchar `rb` is the `rb.resize` form) | defined; |
| `expand_environment_strings` | declare-only | declare-only | defined; |
| filesystem `get_full_path_name` / `get_short_path_name` / `get_current_directory` (`rb`) | defined | declare-only | defined; |
| `get_module_filename` / `get_module_directory` | not in UnixSTL `system_traits` | — | defined (`get_module_filename(rb)` opportunistic; `get_module_directory(rb)` gold); |
| `get_system_directory` / `get_windows_directory` | not in UnixSTL | — | defined (opportunistic `rb`); |
| `get_host_name` / `get_user_name` | not in UnixSTL `system_traits` | — | buffer-and-length only; |


### Name-alike semantics

| Pair | UnixSTL | WinSTL | Note |
| --- | --- | --- | --- |
| `get_short_path_name` | forwards to `get_full_path_name` (no 8.3 form on UNIX) | `GetShortPathNameA` / `W` | shared name; different meaning. PlatformSTL callers that ask for a “short” path receive a full path on UNIX; |
| `remove_dir_end` (C-string and `rb`) | documented as removing **all** trailing separators; implementation loops while the last character is a separator | Doxygen still says “the” separator “if present”; implementation uses the same all-trailing loop | behaviour now matches; the WinSTL Doxygen text still describes a one-separator strip; |
| `ensure_dir_end(rb)` | leaves `""` unchanged (`n > 1` required to grow) | same `n > 1` guard | aligned; |


### Last-error on resize failure

Gold UnixSTL `rb` overloads set `ENOMEM`. Gold WinSTL `rb` overloads
set `ERROR_OUTOFMEMORY`. Opportunistic WinSTL `system_traits` `rb`
overloads also clear a just-set `ERROR_INSUFFICIENT_BUFFER` to
`ERROR_SUCCESS` after a successful grow. Portable code that inspects
last-error after an `rb` call therefore still needs an OS split, even
when both sides followed probe-then-fill.


## Drill-down graphs

Char forms are shown. Wide WinSTL forms substitute the `W` Win32 /
`winstl_C_*_w` leaf. UnixSTL `system_traits<wchar_t>` home and
environment graphs use `unixstl_C_get_home_directory_w` /
`mbstowcs` as noted in the tables.


### Helper

```mermaid
flowchart TD
  A["stlsoft::resizeable_buffer_resize(rb, newSize)"] --> B["rb.resize(newSize)"]
  B --> C["bool / ss_bool_t result, or void treated as true"]
```


### WinSTL `system_traits`


#### `get_current_process_path(rb)`

```mermaid
flowchart TD
  A["winstl::system_traits::get_current_process_path(rb)"] --> B["probe: get_current_process_path(0, NULL, NULL)"]
  B --> C["GetModuleFileNameA/W(NULL, buff, cch)"]
  C --> D["WINSTL_API_INTERNAL_DynamicLinkLibrary_GetModuleFileNameA/W"]
  D --> E["GetModuleFileNameA/W"]
  A --> F["resizeable_buffer_resize"]
  A --> G["fill: get_current_process_path(rb.size(), &rb[0], ppFile)"]
  G --> C
  G --> H["winstl_C_find_last_path_name_separator_len_m/w"]
```


#### `get_module_filename(rb)`

```mermaid
flowchart TD
  A["get_module_filename(hModule, rb)"] --> B["first call on current rb or NULL/0"]
  B --> C["GetModuleFileNameA/W via internal wrapper"]
  A --> D["resizeable_buffer_resize if rb.size() &lt; demand"]
  A --> E["fill: get_module_filename(hModule, &rb[0], rb.size())"]
```


#### `get_module_directory(rb)`

```mermaid
flowchart TD
  A["get_module_directory(hModule, rb)"] --> B["probe: get_module_directory(hModule, NULL, 0)"]
  B --> C["get_module_filename → GetModuleFileName wrapper"]
  C --> D["str_rchr on backslash; truncate directory"]
  A --> E["resizeable_buffer_resize"]
  A --> F["fill: get_module_directory(hModule, &rb[0], rb.size())"]
```


#### `get_system_directory(rb)` / `get_windows_directory(rb)`

```mermaid
flowchart TD
  A["get_system_directory(rb)"] --> B["first call on current rb or NULL/0"]
  B --> C["WINSTL_API_INTERNAL_SystemInformation_GetSystemDirectoryA/W"]
  C --> D["GetSystemDirectoryA/W"]
  E["get_windows_directory(rb)"] --> F["first call on current rb or NULL/0"]
  F --> G["WINSTL_API_INTERNAL_SystemInformation_GetWindowsDirectoryA/W"]
  G --> H["GetWindowsDirectoryA/W"]
```


#### `get_home_directory(rb)`

```mermaid
flowchart TD
  A["winstl::system_traits&lt;char&gt;::get_home_directory(rb)"] --> B["first call on current rb or NULL/0"]
  B --> C["winstl_C_get_home_directory_a"]
  C --> D["WINSTL_API_INTERNAL_System_get_home_directory_a_"]
  D --> E["GetEnvironmentVariableA USERPROFILE"]
  D --> F["fallback: HOMEDRIVE + HOMEPATH"]
  A --> G["resizeable_buffer_resize"]
  A --> H["fill: get_home_directory(&amp;rb[0], rb.size())"]
```


#### `get_environment_variable(rb)` / `expand_environment_strings(rb)`

```mermaid
flowchart TD
  A["get_environment_variable(name, rb)"] --> B["first call on current rb or NULL/0"]
  B --> C["WINSTL_API_INTERNAL_SystemInformation_GetEnvironmentVariableA/W"]
  C --> D["GetEnvironmentVariableA/W"]
  E["expand_environment_strings(src, rb)"] --> F["first call on current rb or NULL/0"]
  F --> G["ExpandEnvironmentStringsA/W"]
```


### WinSTL `filesystem_traits`

```mermaid
flowchart TD
  A["ensure_dir_end(rb)"] --> B["has_dir_end(rb)"]
  B --> C["resizeable_buffer_resize n+1 if needed"]
  C --> D["write separator + NUL"]
  E["has_dir_end(rb)"] --> F["is_path_name_separator rb size-2"]
  G["remove_dir_end(rb)"] --> H["remove_dir_end &rb[0], n-1"]
  H --> I["resizeable_buffer_resize down if shrunk"]
```

```mermaid
flowchart TD
  A["get_full_path_name(fileName, rb)"] --> B["probe: get_full_path_name(fileName, NULL, 0)"]
  B --> C["GetFullPathNameA/W"]
  A --> D["resizeable_buffer_resize"]
  A --> E["fill into &rb[0]"]
  F["get_short_path_name(fileName, rb)"] --> G["probe NULL/0"]
  G --> H["GetShortPathNameA/W"]
  I["get_current_directory(rb)"] --> J["probe NULL/0"]
  J --> K["GetCurrentDirectoryA/W"]
```


### UnixSTL `system_traits`


#### `get_current_process_path(rb)` (`char` only)

```mermaid
flowchart TD
  A["unixstl::system_traits&lt;char&gt;::get_current_process_path(rb)"] --> B["probe: get_current_process_path(0, NULL, NULL)"]
  B --> C["unixstl_C_get_current_process_path_m"]
  C --> D["macOS: proc_pidpath; fallback _NSGetExecutablePath + realpath"]
  C --> E["Linux: readlink /proc/self/exe"]
  C --> F["BSD: sysctl KERN_PROC_PATHNAME"]
  C --> G["Solaris: getexecname + realpath"]
  C --> H["Windows/UNIXem: GetModuleFileNameA loop"]
  A --> I["resizeable_buffer_resize"]
  A --> J["fill; unixstl_C_find_last_path_name_separator_len_m"]
```


#### `get_home_directory(rb)`

```mermaid
flowchart TD
  A["unixstl::system_traits&lt;char&gt;::get_home_directory(rb)"] --> B["probe: get_home_directory(NULL, 0)"]
  B --> C["unixstl_C_get_home_directory_a"]
  C --> D["getenv HOME"]
  D --> E["Windows/UNIXem: synthesise from HOMEDRIVE+HOMEPATH if HOME missing"]
  A --> F["resizeable_buffer_resize"]
  A --> G["fill: get_home_directory(&amp;rb[0], rb.size())"]
  H["unixstl::system_traits&lt;wchar_t&gt;::get_home_directory(rb)"] --> I["probe NULL/0"]
  I --> J["unixstl_C_get_home_directory_w → getenv HOME → mbstowcs"]
  H --> K["rb.resize(cchRequired)"]
  H --> L["fill"]
```


#### `get_environment_variable(rb)`

```mermaid
flowchart TD
  A["unixstl::system_traits&lt;char&gt;::get_environment_variable(name, rb)"] --> B["probe NULL/0"]
  B --> C["getenv(name); return strlen excluding NUL"]
  A --> D["cchRequired = cchValue + 1"]
  D --> E["resizeable_buffer_resize"]
  A --> F["fill via getenv"]
  G["wchar get_environment_variable(name, rb)"] --> H["probe NULL/0"]
  H --> I["wcstombs name → getenv → mbstowcs"]
  G --> J["rb.resize(cchRequired) without +1"]
  G --> K["fill"]
```


### UnixSTL `filesystem_traits`

```mermaid
flowchart TD
  A["ensure_dir_end / has_dir_end / remove_dir_end rb"] --> B["same in-place contract as WinSTL; separator '/'"]
```

```mermaid
flowchart TD
  A["unixstl::filesystem_traits&lt;char&gt;::get_full_path_name(fileName, rb)"] --> B["probe NULL/0"]
  B --> C["get_full_path_name_impl"]
  C --> D["reject wildcards"]
  C --> E["get_full_path_name_impl2"]
  E --> F["rooted: copy; NULL buffer returns len+1"]
  E --> G["relative: getcwd scratch, then join"]
  E --> H["Windows drive-relative: get_current_directory cwd rb"]
  A --> I["resizeable_buffer_resize"]
  A --> J["fill"]
  K["get_short_path_name(fileName, rb)"] --> A
  L["get_current_directory(rb)"] --> M["probe NULL/0"]
  M --> N["getcwd / _getcwd via call_getcwd_"]
```

`unixstl::filesystem_traits<wchar_t>` implements the dir-end `rb`
helpers. `get_full_path_name(rb)` and `get_short_path_name(rb)` are
declare-only. `get_current_directory(rb)` is not declared on the wide
specialisation.


### Internal scratch uses

```mermaid
flowchart TD
  A["get_full_path_name_impl2 relative / drive-relative"] --> B["auto_buffer cwd as Resizeable Buffer"]
  B --> C["get_current_directory(cwd)"]
  C --> D["getcwd"]
  B --> E["resizeable_buffer_resize on Windows drive-relative join"]
```


## See also

* Summary: [CONCEPTS.md](../../CONCEPTS.md);
* Example:
  [`examples/by_concept/resizeable_buffer/`](../../examples/by_concept/resizeable_buffer/main.cpp);
* Pseudo-struct documentation in
  `unixstl::filesystem_traits` / `winstl::filesystem_traits`
  (`struct resizeable_buffer` under `\name concepts`);
* Unit tests:
  [`test/unit/stlsoft/util/resizeable_buffer_helpers/`](../../test/unit/stlsoft/util/resizeable_buffer_helpers/);
* [FAQ.md](../../FAQ.md) Q6, [INSTALL.md](../../INSTALL.md), [EXAMPLES.md](../../EXAMPLES.md);
* [README.md](../../README.md) — **Intersecting Conformance**;

<!-- ########################### end of file ########################### -->
