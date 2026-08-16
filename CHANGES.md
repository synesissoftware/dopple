# dopple - Changes <!-- omit in toc -->


## 0.0.6 - 16th August 2026

* Added **git-dopple** `--translate` / `-t` (`owner=remote`, repeatable); later occurrences replace earlier mappings for the same owner, and CLI mappings override **~/.sis_dopple**;
* Added `dopple_config_add_translation()` and `dopple_config_add_translation_spec()`;
* Clone is still not implemented;


## 0.0.5 - 16th August 2026

* Added owner-translations from **~/.sis_dopple** (`[owner-translations]` TOML table, via **tomlc17**); a missing file is ignored;
* Parse/validation failures populate `dopple_config_t::error` (source, line, offset, detail) and **git-dopple** prints them in `file:line[:offset]` form;
* Added `dopple_config_*()` and `dopple_translate_owner()`; **git-dopple** applies translations after inferring the remote name; CLI overrides are not applied yet;
* Added `dopple_rc_toString()`;
* Clone is still not implemented;


## 0.0.4 - 16th August 2026

* Added `dopple_infer_remote_name()`: primary remote is the repository owner (e.g. `synesissoftware` from `github.com/synesissoftware/xqsr3`); local/`file:` forms yield `origin`;
* **git-dopple** prints the inferred clone URI and remote name; clone is still not implemented;


## 0.0.3 - 16th August 2026

* Added `dopple_infer_clone_uri()`: prefix `https://` on succinct `host/path` forms (e.g. `github.com/synesissoftware/xqsr3`); leave schemes, scp-like SSH, and local paths unchanged;
* **git-dopple** requires a repository argument, prints the inferred clone URI, and still reports that clone is not implemented;


## 0.0.2 - 15th August 2026

* Located and linked remaining library dependencies (**2be**, **b64**, **collect-c**, **cstring**, **libgit2**, **Pantheios**, **Pantheios.Extras.Main**, **recls**, **shwild**, **tomlc17**, **UNIXem** when `USE_UNIXEM` on Windows);
* Initialise **Pantheios** from **main()** via **Pantheios.Extras.Main** (`pantheios_extras_main_invoke`);
* Locate **b64** before **Pantheios** until **pantheios-config** exports `find_dependency(b64)`;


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
