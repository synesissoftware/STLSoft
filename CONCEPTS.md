# STLSoft - Concepts <!-- omit in toc -->


## Table of Contents <!-- omit in toc -->

- [Introduction](#introduction)
- [The Resizeable Buffer concept](#the-resizeable-buffer-concept)
- [Swap](#swap)
- [See also](#see-also)


## Introduction

This document records **concepts** and usage contracts used across
**STLSoft** — structural requirements and call forms that are not
(necessarily) reified as language-level concepts or base classes, but
that several APIs assume. The first entry is the **Resizeable Buffer**
concept used by **UnixSTL** / **WinSTL** `system_traits` and
`filesystem_traits` overloads that accept a generic buffer rather than a
raw pointer and length. The second is the **swap** call form: how a
caller should exchange two **STLSoft** objects so that a type's own
`swap()` is found.


## The Resizeable Buffer concept

A **Resizeable Buffer** is a contiguous, growable character sequence
(preferred models: `stlsoft::auto_buffer` and `std::vector`) that
traits `rb` overloads accept instead of a raw pointer and length.
Those overloads follow a **probe-then-fill** contract: query demand
with a null buffer and zero capacity, resize only when needed via
`stlsoft::resizeable_buffer_resize`, set `ENOMEM` /
`ERROR_OUTOFMEMORY` on resize failure, and never take `&rb[0]` on an
empty buffer.

A type models the concept when it provides `value_type`, `size_type`,
`size()`, `empty()`, `operator[]`, and `resize()`. Path-oriented APIs
also assume a trailing `NUL` when `!empty()`, contiguous storage, and
that `resize` preserves existing elements.

Classic buffer-and-length behaviour, requirements, models and
non-models, the helper, and the gold `rb` contract live in
**[strategy/concepts/resizable_buffer.md](./strategy/concepts/resizable_buffer.md)**.


## Swap

A caller swaps two **STLSoft** objects with the gold form
`{ using std::swap; swap(x, y); }`. Unqualified `swap()` then finds a
free `swap()` in the type's namespace by Argument-Dependent Lookup, or
falls back to `std::swap`. A qualified `std::swap(x, y)` does **not**
use ADL.

From **1.12.0-alpha2**, the `std::swap` specialisations for
`frequency_map`, `unicode_point_map`, `shared_ptr`, `simple_string`,
`static_string`, and `string_view` compile only when
`STLSOFT_ALLOW_std_swap_SPECIALISATIONS` is defined. From
**1.12.0-alpha3**, the remaining specialisations compile only when that
same allow-macro is defined, and `winstl::basic_reg_key` gained a free
`winstl::swap()`. Qualified `std::swap()` on those types then reaches
the generic copy-and-assign algorithm. `exception_string` gained a
member `swap()` and a free `stlsoft::swap()`, because copy assignment
is proscribed.

The gold call form, qualified-call table, gated `std::swap`
specialisations, and the role of `stlsoft::std_swap()` live
in **[strategy/concepts/swap.md](./strategy/concepts/swap.md)**.


## See also

* Detailed notes:
  [strategy/concepts/resizable_buffer.md](./strategy/concepts/resizable_buffer.md),
  [strategy/concepts/swap.md](./strategy/concepts/swap.md);
* Example:
  [`examples/by_concept/resizeable_buffer/`](./examples/by_concept/resizeable_buffer/main.cpp);
* Helpers:
  [`stlsoft/util/resizeable_buffer_helpers.hpp`](./include/stlsoft/util/resizeable_buffer_helpers.hpp),
  [`stlsoft/util/std_swap.hpp`](./include/stlsoft/util/std_swap.hpp);
* Pseudo-struct documentation in
  `unixstl::filesystem_traits` / `winstl::filesystem_traits`
  (`struct resizeable_buffer` under `\name concepts`);
* Unit tests:
  [`test/unit/stlsoft/util/resizeable_buffer_helpers/`](./test/unit/stlsoft/util/resizeable_buffer_helpers/),
  [`test/unit/stlsoft/string/exception_string/`](./test/unit/stlsoft/string/exception_string/);
* [FAQ.md](./FAQ.md) Q6 and Q7, [INSTALL.md](./INSTALL.md), [EXAMPLES.md](./EXAMPLES.md);

<!-- ########################### end of file ########################### -->
