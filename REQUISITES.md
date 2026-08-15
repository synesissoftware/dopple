# dopple - Requisites <!-- omit in toc -->


## Table of Contents <!-- omit in toc -->

- [Introduction](#introduction)
- [Required at 0.0.4](#required-at-004)
  - [Installation by CMake](#installation-by-cmake)
    - [STLSoft](#stlsoft)
    - [2be](#2be)
    - [b64](#b64)
    - [CLASP](#clasp)
    - [collect-c](#collect-c)
    - [cstring](#cstring)
    - [Diagnosticism](#diagnosticism)
    - [Pantheios](#pantheios)
    - [Pantheios.Extras.Main](#pantheiosextrasmain)
    - [recls](#recls)
    - [shwild](#shwild)
    - [sistools-common-c](#sistools-common-c)
    - [UNIXem](#unixem)
    - [xTests - required only for testing](#xtests---required-only-for-testing)
  - [Installation by other means](#installation-by-other-means)
    - [libgit2](#libgit2)
    - [tomlc17](#tomlc17)
- [Deferred](#deferred)
  - [libCLImate](#libclimate)
  - [woad](#woad)
- [Further help](#further-help)


## Introduction

**dopple** is a C library and the **git-dopple** program, implemented under
[**src/**](./src/) and [**include/dopple/**](./include/dopple/).

At **0.0.4** **CMakeLists.txt** locates the packages below. **STLSoft** is
located first so **STLSOFT** / **$ENV{STLSOFT}** wins over
`find_dependency(STLSoft)` from other packages. **b64** is located
immediately before **Pantheios** because the installed **pantheios** config
does not yet `find_dependency(b64)` — that explicit locate will be dropped
when the organisational package-interop fix lands. Tests (when
`BUILD_TESTING` is ON, the default) additionally require **xTests**.

Minimum versions requested by this project's **CMakeLists.txt** (as of
writing): **STLSoft** 1.11; **2be** 0.1; **b64** 1.5; **CLASP** 0.15;
**collect-c** 0.1; **cstring** 4.0; **Diagnosticism** 0.3; **Pantheios**
1.0; **recls** 1.9; **shwild** 0.12; **sistools-common-c** 0.1; **UNIXem**
1.12.7 (Windows + `USE_UNIXEM`); **xTests** 0.26.4. **Pantheios.Extras.Main**
is required (header-only CMake package). **libgit2** is discovered via
pkg-config. **tomlc17** is discovered as header + library.


## Required at 0.0.4


### Installation by CMake


#### STLSoft

**STLSoft** is required for **git-dopple** (and for **xTests** headers when
building tests). **CMakeLists.txt** locates it before other Synesis packages.

**STLSoft** is obtained from **https://github.com/synesissoftware/STLSoft**,
and it provides the means to install via **CMake**, as in the following:

```bash
$ mkdir -p ~/open-source
$ cd ~/open-source
$ git clone https://github.com/synesissoftware/STLSoft
$ cd ~/open-source/STLSoft
$ ./prepare_cmake.sh -m
$ sudo cmake --install ${SIS_CMAKE_BUILD_DIR:-./_build} --config Release
```

Alternatively, pass the tree to **prepare_cmake.sh** with `--stlsoft-root-dir`
or set the **STLSOFT** environment variable.


#### 2be

**2be** is obtained from **https://github.com/synesissoftware/2be**, and it
provides the means to install via **CMake**, as in the following:

```bash
$ mkdir -p ~/open-source
$ cd ~/open-source
$ git clone https://github.com/synesissoftware/2be
$ cd ~/open-source/2be
$ ./prepare_cmake.sh -m
$ sudo cmake --install ${SIS_CMAKE_BUILD_DIR:-./_build} --config Release
```


#### b64

**b64** is obtained from **https://github.com/synesissoftware/b64**, and it
provides the means to install via **CMake**, as in the following:

```bash
$ mkdir -p ~/open-source
$ cd ~/open-source
$ git clone https://github.com/synesissoftware/b64
$ cd ~/open-source/b64
$ ./prepare_cmake.sh -m
$ sudo cmake --install ${SIS_CMAKE_BUILD_DIR:-./_build} --config Release
```

> **NOTE**: **b64** is a link dependency of **Pantheios**. **dopple** must
> discover the **b64** CMake package (target `b64::core`) before
> `find_package(pantheios)`, because the installed **pantheios** config does
> not `find_dependency(b64)`. This explicit locate will be removed when that
> interdependency is fixed (organisational package-interop initiative).


#### CLASP

**CLASP** is obtained from **https://github.com/synesissoftware/CLASP**, and
it provides the means to install via **CMake**, as in the following:

```bash
$ mkdir -p ~/open-source
$ cd ~/open-source
$ git clone https://github.com/synesissoftware/CLASP
$ cd ~/open-source/CLASP
$ ./prepare_cmake.sh -m
$ sudo cmake --install ${SIS_CMAKE_BUILD_DIR:-./_build} --config Release
```


#### collect-c

**collect-c** is obtained from **https://github.com/synesissoftware/collect-c**,
and it provides the means to install via **CMake**, as in the following:

```bash
$ mkdir -p ~/open-source
$ cd ~/open-source
$ git clone https://github.com/synesissoftware/collect-c
$ cd ~/open-source/collect-c
$ ./prepare_cmake.sh -m
$ sudo cmake --install ${SIS_CMAKE_BUILD_DIR:-./_build} --config Release
```


#### cstring

**cstring** is obtained from **https://github.com/synesissoftware/cstring**,
and it provides the means to install via **CMake**, as in the following:

```bash
$ mkdir -p ~/open-source
$ cd ~/open-source
$ git clone https://github.com/synesissoftware/cstring
$ cd ~/open-source/cstring
$ ./prepare_cmake.sh -m
$ sudo cmake --install ${SIS_CMAKE_BUILD_DIR:-./_build} --config Release
```


#### Diagnosticism

**Diagnosticism** is obtained from
**https://github.com/synesissoftware/Diagnosticism**, and it provides the
means to install via **CMake**, as in the following:

```bash
$ mkdir -p ~/open-source
$ cd ~/open-source
$ git clone https://github.com/synesissoftware/Diagnosticism
$ cd ~/open-source/Diagnosticism
$ ./prepare_cmake.sh -m
$ sudo cmake --install ${SIS_CMAKE_BUILD_DIR:-./_build} --config Release
```


#### Pantheios

**Pantheios** is obtained from **https://github.com/synesissoftware/Pantheios**,
and it provides the means to install via **CMake**, as in the following:

```bash
$ mkdir -p ~/open-source
$ cd ~/open-source
$ git clone https://github.com/synesissoftware/Pantheios
$ cd ~/open-source/Pantheios
$ ./prepare_cmake.sh -m
$ sudo cmake --install ${SIS_CMAKE_BUILD_DIR:-./_build} --config Release
```

Install **b64** (and **STLSoft**) first.


#### Pantheios.Extras.Main

**Pantheios.Extras.Main** is required at **0.0.2**: **git-dopple** initialises
**Pantheios** via `pantheios_extras_main_invoke()`. It is obtained from
**https://github.com/synesissoftware/Pantheios.Extras.Main**, and it provides
the means to install via **CMake**, as in the following:

```bash
$ mkdir -p ~/open-source
$ cd ~/open-source
$ git clone https://github.com/synesissoftware/Pantheios.Extras.Main
$ cd ~/open-source/Pantheios.Extras.Main
$ ./prepare_cmake.sh -m
$ sudo cmake --install ${SIS_CMAKE_BUILD_DIR:-./_build} --config Release
```


#### recls

**recls** is obtained from **https://github.com/synesissoftware/recls**, and
it provides the means to install via **CMake**, as in the following:

```bash
$ mkdir -p ~/open-source
$ cd ~/open-source
$ git clone https://github.com/synesissoftware/recls
$ cd ~/open-source/recls
$ ./prepare_cmake.sh -m
$ sudo cmake --install ${SIS_CMAKE_BUILD_DIR:-./_build} --config Release
```


#### shwild

**shwild** is obtained from **https://github.com/synesissoftware/shwild**, and
it provides the means to install via **CMake**, as in the following:

```bash
$ mkdir -p ~/open-source
$ cd ~/open-source
$ git clone https://github.com/synesissoftware/shwild
$ cd ~/open-source/shwild
$ ./prepare_cmake.sh -m
$ sudo cmake --install ${SIS_CMAKE_BUILD_DIR:-./_build} --config Release
```


#### sistools-common-c

**sistools-common-c** is obtained from
**https://github.com/sistools/sistools-common-c**, and it provides the means
to install via **CMake**, as in the following:

```bash
$ mkdir -p ~/open-source
$ cd ~/open-source
$ git clone https://github.com/sistools/sistools-common-c
$ cd ~/open-source/sistools-common-c
$ ./prepare_cmake.sh -E -T -m
$ sudo cmake --install ${SIS_CMAKE_BUILD_DIR:-./_build} --config Release
```

> **NOTE**: **sistools-common-c** itself depends on **CLASP**,
> **Diagnosticism**, and **STLSoft**; install those first. The **git-dopple**
> version line is formatted by **Diagnosticism** through
> `stcc_show_version()` / `stcc_show_help()`.


#### UNIXem

**UNIXem** is obtained from **https://github.com/synesissoftware/UNIXem**. It
is for Windows hosts that synthesise a Unix flavour (`USE_UNIXEM`). It
provides the means to install via **CMake**, as in the following:

```bash
$ mkdir -p ~/open-source
$ cd ~/open-source
$ git clone https://github.com/synesissoftware/UNIXem
$ cd ~/open-source/UNIXem
$ ./prepare_cmake.sh -m
$ sudo cmake --install ${SIS_CMAKE_BUILD_DIR:-./_build} --config Release
```


#### xTests - required only for testing

**xTests** is obtained from **https://github.com/synesissoftware/xTests**, and
it provides the means to install via **CMake**, as in the following:

```bash
$ mkdir -p ~/open-source
$ cd ~/open-source
$ git clone https://github.com/synesissoftware/xTests
$ cd ~/open-source/xTests
$ ./prepare_cmake.sh -m
$ sudo cmake --install ${SIS_CMAKE_BUILD_DIR:-./_build} --config Release
```

> **NOTE**: if you do not wish to build tests, then you need not
> obtain/install **xTests** (use `./prepare_cmake.sh -T`). **STLSoft** is still
> required for **git-dopple**.


### Installation by other means


#### libgit2

**libgit2** is obtained from **https://github.com/libgit2/libgit2**.
**dopple** discovers it via **pkg-config** (`libgit2`). On many hosts it is
available from the system package manager, e.g.:

```bash
# macOS (Homebrew)
$ brew install libgit2

# Debian/Ubuntu
$ sudo apt-get install libgit2-dev
```

Alternatively, build and install from source so that `pkg-config --exists
libgit2` succeeds.


#### tomlc17

**tomlc17** is a TOML parser in C17, obtained from
**https://github.com/cktan/tomlc17**. Upstream provides a Unix-oriented
**Makefile** (no CMake package). It will be used to read **~/.sis_dopple**.

Obtain, test, build, and install as follows (operator layout under
**`~/dev/3pty`**):

```bash
$ cd ~/dev/3pty
$ git clone https://github.com/cktan/tomlc17.git ./cktan/tomlc17
$ cd cktan/tomlc17
$ unset DEBUG
$ make test
$ make
$ sudo make install prefix=/usr/local
```


## Deferred


### libCLImate

**libCLImate** is deferred: first CLI cuts will use **CLASP** directly.


### woad

**woad** will provide coloured, highly discoverable CLI output. It is a
forthcoming Synesis library and is **not yet ready**; it will be by the time
the colour cut lands. Do not obtain or locate it until then.


## Further help

If you cannot or will not use **CMake** and wish to use other means, we do
not currently provide instructions for that — because we cannot know what or
how you wish to operate — but if you post a question (in
**https://github.com/synesissoftware/dopple/issues**) we will attempt to help
you.


<!-- ########################### end of file ########################### -->
