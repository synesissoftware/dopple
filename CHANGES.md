# dopple - Changes <!-- omit in toc -->


## 0.0.1 - 15th August 2026

* Added **git-dopple** CLI with **CLASP** `--help` / `--version`; version line via **Diagnosticism** through **sistools-common-c** `stcc_show_help()` / `stcc_show_version()`;
* Require **CLASP**, **Diagnosticism**, **sistools-common-c**, and **STLSoft** to build the tool;
* Locate **STLSoft** before other Synesis **find_package** calls so **STLSOFT** / **$ENV{STLSOFT}** wins over those packages' `find_dependency(STLSoft)`;
* Added skeleton man page **doc/git-dopple.1**;


## 0.0.0 - 15th August 2026

* Project skeleton (boilerplate, **CMake**, helper scripts, source stubs);
* Static library **dopple** exposing `dopple_version()` (version **0.0.0**);
* Skeleton unit test **dopple_test** via **xTests** when **BUILD_TESTING** is ON;


<!-- ########################### end of file ########################### -->
