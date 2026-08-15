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
* [ ] URI scheme inference (succinct host/path arguments);
* [ ] Remote-name inference from repository owner;
* [ ] Owner-translations from **~/.sis_dopple** (TOML via **tomlc17**);
* [ ] Command-line options that override owner-translations;
* [ ] **git-dopple** CLI via **CLASP** (`--help` / `--version`);
* [ ] Clone via **libgit2**;
* [ ] Known-clone discovery and secondary remotes (optional `no_push`);
* [ ] Coloured, highly discoverable CLI output;
* [ ] Wire **Pantheios** / **Pantheios.Extras.Main**;
* [ ] Adopt **libCLImate** after the first **CLASP**-based CLI cut;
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

* [ ] Manually propagate local C/C++ block-header casing rule (**.cursor/rules/local-c-cpp-block-headers.mdc**) into the upstream freelibs/SISTrS rulesbase (prefer shared **c-cpp-standards.mdc**), then drop or thin the local elaboration after sync;
* [ ] Manually propagate local C/C++ type-bound declarator rule for `*` / `&` / `&&` (**.cursor/rules/local-c-cpp-local-declarators.mdc**) into the upstream freelibs/SISTrS rulesbase (prefer shared **c-cpp-standards.mdc**), then drop or thin the local elaboration after sync;
* [ ] Manually propagate local west-`const` pointer rule (**.cursor/rules/local-c-cpp-west-const.mdc**) into the upstream freelibs/SISTrS rulesbase (prefer shared **c-cpp-standards.mdc**), then drop or thin the local elaboration after sync;
* [ ] Manually propagate local unit-test function naming rule (**.cursor/rules/local-c-cpp-test-function-names.mdc**: `TEST_` prefix; SHOUTING parts except construct names / language identifiers) into the upstream freelibs/SISTrS rulesbase (prefer shared **test-standards.mdc**), then drop or thin the local elaboration after sync;


<!-- ########################### end of file ########################### -->

