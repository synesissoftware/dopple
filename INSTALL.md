# dopple - Installation and Use <!-- omit in toc -->


## Table of Contents <!-- omit in toc -->

- [Requisites](#requisites)
- [Building](#building)
  - [via CMake](#via-cmake)


## Requisites

At **0.0.6** building **dopple** / **git-dopple** requires the packages
listed in [REQUISITES.md](./REQUISITES.md), including **STLSoft**, **CLASP**,
**Diagnosticism**, **sistools-common-c**, **Pantheios**,
**Pantheios.Extras.Main**, **libgit2**, **tomlc17**, and the remaining Synesis
libraries located by **CMakeLists.txt**. **b64** is located explicitly until
**pantheios-config** exports `find_dependency(b64)`.

When building tests (the default), you also need:

* [**xTests**](https://github.com/synesissoftware/xTests);

If you do not wish to build tests, pass `-T` to **prepare_cmake.sh** and you
need not obtain **xTests**.

Obtain / install steps are in [REQUISITES.md](./REQUISITES.md).


## Building


### via CMake

The primary choice for installation is by use of **CMake**.

1. Obtain the latest distribution of **dopple**, from
   https://github.com/synesissoftware/dopple/, e.g.

    ```bash
    $ mkdir -p ~/open-source
    $ cd ~/open-source
    $ git clone https://github.com/synesissoftware/dopple/
    ```

2. Prepare the CMake configuration, via the **prepare_cmake.sh** script, as
   in:

    ```bash
    $ cd ~/open-source/dopple
    $ ./prepare_cmake.sh
    ```

   The default language standard is **C17**. To override, pass one of:

    ```bash
    $ ./prepare_cmake.sh --c-standard 99
    $ ./prepare_cmake.sh --c-standard 11
    $ ./prepare_cmake.sh --c-standard 23
    ```

   **NOTE**: if you do not wish to build tests, pass `-T`:

    ```bash
    $ cd ~/open-source/dopple
    $ ./prepare_cmake.sh -T
    ```

3. Run a build of the generated **CMake**-derived build files via the
   **build_cmake.sh** script, as in:

    ```bash
    $ cd ~/open-source/dopple
    $ ./build_cmake.sh
    ```

   (**NOTE**: if you provide the flag `--run-make` (=== `-m`) in step 2 then
   you do not need this step.)

4. As a check, run the built program, as in:

    ```bash
    $ cd ~/open-source/dopple
    $ ./_build/git-dopple --help
    $ ./_build/git-dopple --version
    $ ./_build/git-dopple github.com/synesissoftware/xqsr3
    ```

5. If, in Step 2, you did not skip preparation for building tests (via flag
   `-T`), you can run the tests as in:

    ```bash
    $ cd ~/open-source/dopple
    $ ./run_all_unit_tests.sh
    ```

6. Finally, if you wish to do so, you can install the library, **git-dopple**,
   and man page on the host, via `cmake`, as in:

    ```bash
    $ cd ~/open-source/dopple
    $ sudo cmake --install ./_build --config Release
    ```


<!-- ########################### end of file ########################### -->

