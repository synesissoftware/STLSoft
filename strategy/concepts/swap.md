# STLSoft - Swap <!-- omit in toc -->

Detailed note for **swap** usage in **STLSoft**. **[CONCEPTS.md](../../CONCEPTS.md)** keeps a short summary.


## Table of Contents <!-- omit in toc -->

- [Why the call form matters](#why-the-call-form-matters)
- [Gold call form](#gold-call-form)
- [What a swappable type provides](#what-a-swappable-type-provides)
- [Qualified calls](#qualified-calls)
- [std::swap specialisations](#stdswap-specialisations)
  - [Gated from 1.12.0-alpha2](#gated-from-1120-alpha2)
  - [Still present without the allow-macro](#still-present-without-the-allow-macro)
- [`exception_string`](#exception_string)
- [`stlsoft::std_swap()`](#stlsoftstd_swap)
- [See also](#see-also)


## Why the call form matters

The generic `std::swap` algorithm copy-constructs a temporary and then
copy-assigns both arguments. That is correct for types whose value is
carried by copying, and it is the fallback when no better swap is found.

Many **STLSoft** types instead provide a member `swap()` that exchanges
state without copying. Argument-Dependent Lookup (ADL) finds a matching
free `swap()` in the type's own namespace. A **qualified** call
`std::swap(x, y)` does **not** use ADL, so it never sees that free
function. It sees only `std::swap` and any specialisation declared in
namespace `std`.

Historically several headers specialised `std::swap` so that a qualified
`std::swap()` still reached the member. From **1.12.0-alpha2**, six of
those specialisations compile only when
`STLSOFT_ALLOW_std_swap_SPECIALISATIONS` is defined. Callers who keep
writing qualified `std::swap()` on those types now reach the generic
algorithm: a copyable type still compiles, but copies; a type whose copy
assignment is proscribed fails to compile.


## Gold call form

The normative call is:

```cpp
{
    using std::swap;

    swap(x, y);
}
```

Unqualified `swap(x, y)` then finds, in order:

* a free `swap()` associated with the types of `x` and `y` (ADL); or
* `std::swap`, which the `using` declaration has made visible.

That form works for standard-library types and for **STLSoft** types
alike. Unit tests lock it in as `TEST_SWAP_USING_std_swap`.

When a free `swap()` exists in the type's namespace, an unqualified
`swap(x, y)` with no `using` declaration also finds it by ADL, as in
`TEST_SWAP_BY_ADL`. Prefer the `using std::swap` form in generic code,
so a type that has no free `swap()` still falls back to `std::swap`.

A free call `stlsoft::swap(x, y)` is also valid when that overload
exists (`TEST_SWAP_stlsoft_swap`). Use it when the caller is already
naming the **STLSoft** namespace. Templates that must also swap
standard-library types keep the gold form.


## What a swappable type provides

A type `T` that wants efficient swapping provides:

| Member or function | Meaning |
| --- | --- |
| `T::swap(T&)` | Exchange state with `rhs`. Prefer `noexcept` when the exchange cannot fail; |
| free `swap(T&, T&)` in `T`'s namespace | Forwards to the member, so ADL and the gold call form find it; |

`stlsoft::string_slice` is an example of a type that already followed
this shape without a `std::swap` specialisation: member `swap()` plus
free `stlsoft::swap()`.

`winstl::basic_reg_key` currently provides the member and a
`std::swap` specialisation, and does **not** provide a free
`winstl::swap()`. Until a free function is added, the gold call form
on `reg_key` falls through to generic `std::swap` unless the
`std::swap` specialisation is visible. Gating that specialisation is
follow-up work (**TODO.md**).


## Qualified calls

| Call | What it finds |
| --- | --- |
| `x.swap(y)` | The member, when the caller already holds a mutable `T`; |
| `swap(x, y)` after `using std::swap` | ADL free `swap()`, else `std::swap`; |
| `stlsoft::swap(x, y)` | The **STLSoft** free overload, when it exists; |
| `std::swap(x, y)` | `std::swap` and specialisations in namespace `std` only; |

Write `std::swap(x, y)` only when the generic copy-and-assign algorithm
is intended, or when a visible `std::swap` specialisation is a
deliberate compatibility choice. The **memory_mapped_file** component
tests still use the qualified form; **TODO.md** tracks moving them to
the gold idiom.


## std::swap specialisations

Specialising `std::swap` for a user-defined type is permitted by C++.
It is a compatibility path. The usage contract is the gold call form;
new **STLSoft** code depends on member and free `swap()`, and on ADL.


### Gated from 1.12.0-alpha2

These `std::swap` specialisations compile only when
`STLSOFT_ALLOW_std_swap_SPECIALISATIONS` is defined. The default build
leaves them out. Each type also has a member `swap()` and a free
`swap()` in its own namespace (the free `frequency_map` overload is
omitted for Watcom):

| Type | Header |
| --- | --- |
| `stlsoft::frequency_map` | **include/stlsoft/containers/frequency_map.hpp**; |
| `stlsoft::unicode_point_map` | **include/stlsoft/containers/unicode_point_map.hpp**; |
| `stlsoft::shared_ptr` | **include/stlsoft/smartptr/shared_ptr.hpp**; |
| `stlsoft::basic_simple_string` | **include/stlsoft/string/simple_string.hpp**; |
| `stlsoft::basic_static_string` | **include/stlsoft/string/static_string.hpp**; |
| `stlsoft::basic_string_view` | **include/stlsoft/string/string_view.hpp**; |

Define the allow-macro only to restore the historical qualified
`std::swap()` path for those six types.


### Still present without the allow-macro

The remaining `std::swap` specialisations are follow-up work. Current
shape:

| Type | `std::swap` today | Free `swap()` in the type's namespace |
| --- | --- | --- |
| `stlsoft::auto_buffer` | Intel behaving as VC++ 7.0 or earlier | ✅ |
| `stlsoft::exception_string` | Intel behaving as VC++ 7.0 or earlier | ✅ |
| `stlsoft::pod_vector` | Intel behaving as VC++ 7.0 or earlier | ✅ |
| `stlsoft::ref_ptr` | Intel behaving as VC++ 7.0 or earlier | ✅ |
| `stlsoft::scoped_handle` | Intel behaving as VC++ 7.0 or earlier | ✅ |
| `comstl::interface_ptr` | Intel behaving as VC++ 7.0 or earlier | ✅ |
| `unixstl::basic_path` / `winstl::basic_path` | Intel behaving as VC++ 7.0 or earlier | ✅ |
| `unixstl::basic_file_path_buffer` / `winstl::basic_file_path_buffer` | Intel behaving as VC++ 7.0 or earlier | ✅ |
| `unixstl::memory_mapped_file` / `winstl::memory_mapped_file` | Always, when `std` exists | ✅ |
| `winstl::basic_reg_key` | Always, except Borland | ❌ member only; |

The Intel VC++ 7.0 cases exist because that compiler's ADL did not
reliably find a free `swap()`; the headers describe the insertion as
illegal. On current compilers those specialisations are already absent,
so the gold call form is the portable path for those types today.

**TODO.md** tracks extending `STLSOFT_ALLOW_std_swap_SPECIALISATIONS`
to the remaining specialisations, adding the missing `reg_key` free
`swap()` if that specialisation is gated, and moving the
**memory_mapped_file** tests off qualified `std::swap()`.


## `exception_string`

`stlsoft::exception_string` proscribes copy assignment, so generic
`std::swap` cannot exchange two instances. **1.12.0-alpha2** added a
`noexcept` member `swap()` and a free `stlsoft::swap()`, so ADL and the
gold call form work. A legacy `std::swap` forwarder remains for Intel
behaving as VC++ 7.0 or earlier.


## `stlsoft::std_swap()`

[`stlsoft/util/std_swap.hpp`](../../include/stlsoft/util/std_swap.hpp)
provides `stlsoft::std_swap()`, a historical helper that makes
`std::swap` visible and then calls unqualified `swap()`. Member
implementations such as `string_view::swap()` and `reg_key::swap()`
still use it to exchange scalar or standard-library fields. Call sites
that swap **STLSoft** objects should use the gold form above rather
than introducing new `std_swap()` calls.


## See also

* Summary: [CONCEPTS.md](../../CONCEPTS.md);
* Helper: [`stlsoft/util/std_swap.hpp`](../../include/stlsoft/util/std_swap.hpp);
* `exception_string`: [`stlsoft/util/exception_string.hpp`](../../include/stlsoft/util/exception_string.hpp);
* Unit tests (ADL, `stlsoft::swap()`, and `using std::swap`):
  [`test/unit/stlsoft/string/exception_string/`](../../test/unit/stlsoft/string/exception_string/),
  [`test/unit/stlsoft/containers/frequency_map/`](../../test/unit/stlsoft/containers/frequency_map/),
  [`test/unit/stlsoft/string/simple_string/`](../../test/unit/stlsoft/string/simple_string/);
* [FAQ.md](../../FAQ.md) Q7, [INSTALL.md](../../INSTALL.md), [EXAMPLES.md](../../EXAMPLES.md);

<!-- ########################### end of file ########################### -->
