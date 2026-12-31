# STLSoft - Known Issues <!-- omit in toc -->


## STLSoft 1.11 Known Issues

* [ ] Exhaustive per-member API documentation (every public declaration carrying `\param` / `\return` / `\pre`) remains **1.12** work. **1.11.13** landed the generator repairs, front-page group navigation, file-level markup on the current public headers that lacked it, **RangeLib** file briefs, and the listed `\retval` / mixed-introducer defects. `WARN_IF_UNDOCUMENTED` stays `NO`. Internal/`api/` trees and `*_X_.h` implementation includes are excluded from the generated surface; deprecated shims and the empty **include/stlsoft/memory/counting_allocator_adaptor.hpp** remain undocumented. See [**TODO.md**](./TODO.md) **1.12**;
* [ ] Several `unixstl::system_traits` methods are declared but not defined, with the intention to flesh them out from Linux system calls (and provide emulations/workarounds for other architectures); see [**TODO.md**](./TODO.md) **1.12** Resizeable Buffer (**G1**); pull requests are welcome;


## STLSoft 1.11 Suspected Issues

* \<none>

<!-- ########################### end of file ########################### -->
