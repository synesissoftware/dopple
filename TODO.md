# dopple - TODO <!-- omit in toc -->


## Table of Contents <!-- omit in toc -->

- [dopple 0.0.x TODOs](#dopple-00x-todos)
- [Functional improvements](#functional-improvements)
- [Nonfunctional improvements](#nonfunctional-improvements)
- [Performance improvements](#performance-improvements)
- [Packaging improvements](#packaging-improvements)
- [Operator / rulesbase](#operator--rulesbase)


## dopple 0.0.x TODOs

* [x] ~~~Boilerplate and **dopple** library 0.0.0 (`dopple_version()`)~~~ - ✅;
* [x] ~~~**git-dopple** CLI: **CLASP** `--help` / `--version` with **Diagnosticism** version string (via **sistools-common-c**)~~~ - ✅;
* [x] ~~~Skeleton man page **doc/git-dopple.1**~~~ - ✅;
* [x] ~~~Locate **STLSoft** in **CMakeLists.txt** before other Synesis packages~~~ - ✅;
* [x] ~~~Wire remaining library dependencies (**2be**, **collect-c**, **cstring**, **libgit2**, **Pantheios**, **Pantheios.Extras.Main**, **recls**, **shwild**, **tomlc17**, **UNIXem** as needed)~~~ - ✅;
* [x] ~~~Initialise **Pantheios** from **main()** via **Pantheios.Extras.Main** (`pantheios_extras_main_invoke`)~~~ - ✅;
* [x] ~~~URI scheme inference (succinct host/path arguments)~~~ - ✅;
* [x] ~~~Remote-name inference from repository owner~~~ - ✅;
* [ ] Drop explicit **b64** `find_package` / locate once **pantheios** exports `find_dependency(b64)` (organisational package-interop initiative);
* [x] ~~~Owner-translations from **~/.sis_dopple** (TOML via **tomlc17**)~~~ - ✅;
* [x] ~~~Command-line options that override owner-translations (`--translate` / `-t`)~~~ - ✅;
* [x] ~~~Comments for all non-trivial implementation functions~~~ - ✅;
* [ ] Clone via **libgit2**;
* [ ] Known-clone discovery and secondary remotes (optional `no_push`);
* [ ] Coloured, highly discoverable CLI output via **woad** (not ready yet; will be by the time this cut lands);
* [ ] Flesh out **man page**, **--help** body, and similar user material (FAQ / usage notes) as flags land;
* [ ] Use **Pantheios** for diagnostic logging beyond process identity / init;
* [ ] Add and apply **Pantheios.Extras.AtExit** when it becomes available;
* [ ] Adopt **libCLImate** after the first **CLASP**-based CLI cut;
* [ ] Thorough review of the implementation code (library API, **git-dopple**, error paths, ownership, tests, and style) once v1.x is functionally complete;
* [ ] Add **CI** workflows (`ci.yml` / `ci-cell.yml`) once the dependency install story is settled;
* [ ] Verify install on Linux, macOS, and Windows;
* [ ] **Meson** build (post-v1; **CMake** only for now);
* [ ] **Bazel** build (post-v1; **CMake** only for now);


## Functional improvements

* [ ] T.B.C.;


## Nonfunctional improvements

* [ ] T.B.C.;


## Performance improvements

* [ ] T.B.C.;


## Packaging improvements

* [ ] **vcpkg**;
* [ ] **Homebrew**;
* [ ] **APT**;


## Operator / rulesbase

* [ ] Discuss committing **.cursor/** and **scripts/** (deferred until after v0.1);
* [ ] Manually propagate local C/C++ block-header casing rule (**.cursor/rules/local-c-cpp-block-headers.mdc**) into the upstream freelibs/SISTrS rulesbase (prefer shared **c-cpp-standards.mdc**), then drop or thin the local elaboration after sync;
* [ ] Manually propagate local C/C++ type-bound declarator rule for `*` / `&` / `&&` (**.cursor/rules/local-c-cpp-local-declarators.mdc**) into the upstream freelibs/SISTrS rulesbase (prefer shared **c-cpp-standards.mdc**), then drop or thin the local elaboration after sync;
* [ ] Manually propagate local west-`const` / west-`volatile` / west-`mutable` rule (**.cursor/rules/local-c-cpp-west-const.mdc**: west on pointers; `const` first on genuine constants; east-`const` on ordinary const locals) into the upstream freelibs/SISTrS rulesbase (prefer shared **c-cpp-standards.mdc**), then drop or thin the local elaboration after sync;
* [ ] Manually propagate local unit-test function naming rule (**.cursor/rules/local-c-cpp-test-function-names.mdc**: `TEST_` prefix; SHOUTING parts except construct names / language identifiers) into the upstream freelibs/SISTrS rulesbase (prefer shared **test-standards.mdc**), then drop or thin the local elaboration after sync;


<!-- ########################### end of file ########################### -->
