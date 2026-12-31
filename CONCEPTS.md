# STLSoft - Concepts <!-- omit in toc -->


## Table of Contents <!-- omit in toc -->

- [Introduction](#introduction)
- [The Resizeable Buffer concept](#the-resizeable-buffer-concept)
- [See also](#see-also)


## Introduction

This document records **concepts** used across **STLSoft** — structural
requirements that are not (necessarily) reified as language-level concepts
or base classes, but that several APIs assume. The first entry is the
**Resizeable Buffer** concept used by **UnixSTL** / **WinSTL**
`system_traits` and `filesystem_traits` overloads that accept a generic
buffer rather than a raw pointer and length.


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
`size()`, `operator[]`, and `resize()`. Path-oriented APIs also assume
a trailing `NUL` when `0 != size()`, contiguous storage, and that
`resize` preserves existing elements.

Requirements, models and non-models, the helper, the gold `rb`
contract, the instance inventory, underlying-function behaviour,
UnixSTL / WinSTL pairing inconsistencies, and drill-down graphs live in
**[strategy/concepts/resizable_buffer.md](./strategy/concepts/resizable_buffer.md)**.


## See also

* Detailed note:
  [strategy/concepts/resizable_buffer.md](./strategy/concepts/resizable_buffer.md);
* Example:
  [`examples/by_concept/resizeable_buffer/`](./examples/by_concept/resizeable_buffer/main.cpp);
* Helper:
  [`stlsoft/util/resizeable_buffer_helpers.hpp`](./include/stlsoft/util/resizeable_buffer_helpers.hpp);
* Pseudo-struct documentation in
  `unixstl::filesystem_traits` / `winstl::filesystem_traits`
  (`struct resizeable_buffer` under `\name concepts`);
* Unit tests:
  [`test/unit/stlsoft/util/resizeable_buffer_helpers/`](./test/unit/stlsoft/util/resizeable_buffer_helpers/);
* [FAQ.md](./FAQ.md) Q6, [INSTALL.md](./INSTALL.md), [EXAMPLES.md](./EXAMPLES.md);

<!-- ########################### end of file ########################### -->
