# dopple - Requisites <!-- omit in toc -->


## Table of Contents <!-- omit in toc -->

- [Introduction](#introduction)
- [Required at 0.0.0](#required-at-000)
  - [Installation by CMake](#installation-by-cmake)
    - [STLSoft](#stlsoft)
    - [xTests - required only for testing](#xtests---required-only-for-testing)
- [Required in later cuts](#required-in-later-cuts)
  - [Installation by CMake](#installation-by-cmake-1)
    - [2be](#2be)
    - [CLASP](#clasp)
    - [collect-c](#collect-c)
    - [cstring](#cstring)
    - [Diagnosticism](#diagnosticism)
    - [Pantheios](#pantheios)
    - [Pantheios.Extras.Main - optional](#pantheiosextrasmain---optional)
    - [recls](#recls)
    - [shwild](#shwild)
    - [sistools-common-c](#sistools-common-c)
    - [UNIXem](#unixem)
  - [Installation by other means](#installation-by-other-means)
    - [libgit2](#libgit2)
    - [tomlc17](#tomlc17)
- [Further help](#further-help)


## Introduction

**dopple** is a C library (and, in later cuts, the **git-dopple** program)
implemented under [**src/**](./src/) and [**include/dopple/**](./include/dopple/).

At **0.0.0** the library has no third-party link dependencies. Tests (when
`BUILD_TESTING` is ON, the default) require **STLSoft** and **xTests**.

Later cuts will additionally require the packages listed below. They are
documented now so obtain / build / install can proceed in parallel with
library work.

Minimum versions requested by this project's **CMakeLists.txt** (as of
writing, for packages that are actually located): **STLSoft** 1.11; **xTests**
0.26.4.


## Required at 0.0.0


### Installation by CMake


#### STLSoft

**STLSoft** is required at **0.0.0** only when building tests (headers used
by **xTests**). Later cuts will require it for the tools as well.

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
> obtain/install **xTests** or **STLSoft** (use `./prepare_cmake.sh -T`).


## Required in later cuts

The packages in this section are **not** located by **CMakeLists.txt** at
**0.0.0**. They will be required when URI/config/clone/CLI work lands.


### Installation by CMake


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


#### Pantheios.Extras.Main - optional

**Pantheios.Extras.Main** is obtained from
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
> **Diagnosticism**, and **STLSoft**; install those first.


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


### Installation by other means


#### libgit2

**libgit2** is obtained from **https://github.com/libgit2/libgit2**. Later
cuts will discover it via **pkg-config** (`libgit2`). On many hosts it is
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
**Makefile** (no CMake package). Later cuts will use it to read
**~/.sis_dopple**.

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

**libCLImate** is deferred: first CLI cuts will use **CLASP** directly.


## Further help

If you cannot or will not use **CMake** and wish to use other means, we do
not currently provide instructions for that — because we cannot know what or
how you wish to operate — but if you post a question (in
**https://github.com/synesissoftware/dopple/issues**) we will attempt to help
you.


<!-- ########################### end of file ########################### -->

