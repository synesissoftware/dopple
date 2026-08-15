# dopple - Installation and Use <!-- omit in toc -->


## Table of Contents <!-- omit in toc -->

- [Requisites](#requisites)
- [Building](#building)
  - [via CMake](#via-cmake)


## Requisites

At **0.0.0** the **dopple** static library has no third-party link
dependencies. When building tests (the default), you need:

* [**STLSoft**](https://github.com/synesissoftware/STLSoft);
* [**xTests**](https://github.com/synesissoftware/xTests);

If you do not wish to build tests, pass `-T` to **prepare_cmake.sh** and you
need not obtain those packages.

Obtain / install steps for current and forthcoming dependencies are in
[REQUISITES.md](./REQUISITES.md).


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

   **NOTE**: if you intend only to build the library then you can eschew
   building of tests (via flag `-T`) and use the command:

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

4. As a check, confirm the static library is present, as in:

    ```bash
    $ cd ~/open-source/dopple
    $ ls ./_build/libdopple.a
    ```

5. If, in Step 2, you did not skip preparation for building tests (via flag
   `-T`), you can run the tests as in:

    ```bash
    $ cd ~/open-source/dopple
    $ ./run_all_unit_tests.sh
    ```

6. Finally, if you wish to do so, you can install the library and headers on
   the host, via `cmake`, as in:

    ```bash
    $ cd ~/open-source/dopple
    $ sudo cmake --install ./_build --config Release
    ```


<!-- ########################### end of file ########################### -->

