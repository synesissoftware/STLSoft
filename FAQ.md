# STLSoft - FAQ <!-- omit in toc -->

The FAQ list is under (constant) development. If you post a question on
[GitHub Issues](https://github.com/synesissoftware/STLSoft/issues)
it will be used to create one.


## Table of Contents <!-- omit in toc -->

- [Q1: "How do I build STLSoft?"](#q1-how-do-i-build-stlsoft)
- [Q2: "How do I install STLSoft?"](#q2-how-do-i-install-stlsoft)
- [Q3: "How do I use STLSoft?"](#q3-how-do-i-use-stlsoft)
- [Q4: "Does STLSoft have unit-tests?"](#q4-does-stlsoft-have-unit-tests)
- [Q5: "Is STLSoft still relevant given the widespread support for 'Modern C++'?"](#q5-is-stlsoft-still-relevant-given-the-widespread-support-for-modern-c)
- [Q6: "What is a Resizeable Buffer?"](#q6-what-is-a-resizeable-buffer)
- [Q7: "How should I swap STLSoft objects?"](#q7-how-should-i-swap-stlsoft-objects)


# FAQs: <!-- omit in toc -->


## Q1: "How do I build STLSoft?"

You don't — for ordinary use.

**STLSoft** is 100% header-only, so application code only needs to `#include` the requisite headers. We recommend defining an environment variable such as `STLSOFT` so that you can point projects at new versions without disruption.

Building the project's own examples and tests is optional and is done via **CMake** (see [INSTALL.md](./INSTALL.md)).


## Q2: "How do I install STLSoft?"

Basically, there are three ways:

1. As downloaded archive, using environment variables;
2. Cloning project, using environment variables;
3. Cloning project, installing via **CMake**;

Option 3 is recommended.

See [INSTALL.md](./INSTALL.md) for details of these options.


## Q3: "How do I use STLSoft?"

Assuming you've installed it using environment variables (as per instructions in [Q2](#q2-how-do-i-install-stlsoft)), then:

* in your IDE settings, add the include directory `$(STLSOFT)/include`; or
* in your makefiles, add the include directory `-I$STLSOFT/include` (**UNIX**) or `-I%STLSOFT%/include` (**Windows**);

If you installed via **CMake**, consumers may instead use `find_package(STLSoft REQUIRED)` and link to `STLSoft::STLSoft`.


## Q4: "Does STLSoft have unit-tests?"

Yes. The **1.11** tree includes a large suite of component- and unit-tests exercised via **CMake** / **CTest** and [**xTests**](https://github.com/synesissoftware/xTests). See [INSTALL.md](./INSTALL.md) for the first-time install ordering (**STLSoft** without tests → **xTests** → **STLSoft** with tests) that avoids a circular dependency.


## Q5: "Is STLSoft still relevant given the widespread support for 'Modern C++'?"

This is a good question. The Synesis open-source libraries — including
[**b64**](https://github.com/synesissoftware/b64),
[**FastFormat**](https://github.com/synesissoftware/FastFormat),
[**Pantheios**](https://github.com/synesissoftware/Pantheios),
[**recls**](https://github.com/synesissoftware/recls),
[**shwild**](https://github.com/synesissoftware/shwild),
and more — continue to be maintained in light of contemporary C++ practice, while still supporting a wide range of compilers and platforms. That work informs the future of **STLSoft**, which may mean further investment in the existing 1.x stream or, eventually, a 2.x stream less burdened by historical compiler-feature detection.


## Q6: "What is a Resizeable Buffer?"

A **Resizeable Buffer** is a contiguous, growable character sequence (for
example `stlsoft::auto_buffer` or `std::vector`) that UnixSTL / WinSTL
`system_traits` and `filesystem_traits` overloads accept as a generic
`rb` instead of a raw pointer and length. Those overloads follow a
**probe-then-fill** contract: query demand with a null buffer and zero
capacity, resize only when needed (via
`stlsoft::resizeable_buffer_resize`), set `ENOMEM` /
`ERROR_OUTOFMEMORY` on resize failure, and never take `&rb[0]` on an
empty buffer.

See [**CONCEPTS.md**](./CONCEPTS.md) for the summary,
[**strategy/concepts/resizable_buffer.md**](./strategy/concepts/resizable_buffer.md)
for the full note, the helper
[`stlsoft/util/resizeable_buffer_helpers.hpp`](./include/stlsoft/util/resizeable_buffer_helpers.hpp),
and the example
[`examples/by_concept/resizeable_buffer/`](./examples/by_concept/resizeable_buffer/main.cpp).


## Q7: "How should I swap STLSoft objects?"

Use the gold form `{ using std::swap; swap(x, y); }`. Unqualified
`swap()` then finds a free `swap()` in the type's namespace by
Argument-Dependent Lookup, or falls back to `std::swap`. Qualified
`std::swap(x, y)` skips ADL; write that form when the generic
copy-and-assign algorithm is intended.

From **1.12.0-alpha2**, the `std::swap` specialisations for
`frequency_map`, `unicode_point_map`, `shared_ptr`, `simple_string`,
`static_string`, and `string_view` compile only when
`STLSOFT_ALLOW_std_swap_SPECIALISATIONS` is defined. From
**1.12.0-alpha3**, the remaining specialisations compile only when that
same allow-macro is defined.

See [**CONCEPTS.md**](./CONCEPTS.md) for the summary, and
[**strategy/concepts/swap.md**](./strategy/concepts/swap.md) for the
full note.

<!-- ########################### end of file ########################### -->
