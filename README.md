# dopple <!-- omit in toc -->

A more capable git clone, invoked as **git dopple**.


![C](https://img.shields.io/badge/C-00599C?style=flat&logo=c&logoColor=white)
[![License](https://img.shields.io/badge/License-BSD_3--Clause-blue.svg)](https://opensource.org/licenses/BSD-3-Clause)
[![GitHub release](https://img.shields.io/github/v/release/synesissoftware/dopple.svg)](https://github.com/synesissoftware/dopple/releases/latest)
[![Last Commit](https://img.shields.io/github/last-commit/synesissoftware/dopple)](https://github.com/synesissoftware/dopple/commits/master)
[![CI](https://github.com/synesissoftware/dopple/actions/workflows/ci.yml/badge.svg)](https://github.com/synesissoftware/dopple/actions/workflows/ci.yml)


## Table of Contents <!-- omit in toc -->

- [Introduction](#introduction)
- [Documentation](#documentation)
- [Installation](#installation)
- [Components](#components)
- [Project Information](#project-information)
  - [Where to get help](#where-to-get-help)
  - [Contribution guidelines](#contribution-guidelines)
  - [Dependencies](#dependencies)
    - [Optional Dependencies](#optional-dependencies)
    - [Tests-only Dependencies](#tests-only-dependencies)
  - [License](#license)


## Introduction

**dopple** will provide **git-dopple**, a Git extension that clones more
capably than stock `git clone`. Planned behaviours include:

* inferring a URI scheme so that a succinct argument such as
  `github.com/synesissoftware/xqsr3` is sufficient;
* inferring the remote name from the repository owner, with owner-translations
  from **~/.sis_dopple** and command-line overrides;
* searching for known clones and adding them as secondary remotes (optionally
  with `no_push`);
* coloured, highly discoverable output via **woad** (not ready yet; will be
  by the time that cut lands);

This **0.0.6** cut infers the clone URI scheme and the primary remote name
from the repository owner, then applies owner-translations from
**~/.sis_dopple** and from repeatable `--translate` / `-t` `owner=remote`
overrides (e.g. `github.com/synesissoftware/xqsr3` → URI
`https://github.com/synesissoftware/xqsr3`, remote `ss` when configured).
**git-dopple** prints both; clone behaviour lands in a later cut.


## Documentation

* Design notes: [docs/README.md](./docs/README.md)
* Requisites: [REQUISITES.md](./REQUISITES.md)
* Installation: [INSTALL.md](./INSTALL.md)
* Manual: [doc/git-dopple.1](./doc/git-dopple.1)


## Installation

Detailed instructions — via **CMake** — are provided in the accompanying
[INSTALL.md](./INSTALL.md) file.


## Components

The project currently creates one static library, **dopple**, the
**git-dopple** program, plus unit-test programs when testing is enabled.


## Project Information


### Where to get help

[GitHub Page](https://github.com/synesissoftware/dopple "GitHub Page")


### Contribution guidelines

Defect reports, feature requests, and pull requests are welcome on [the
**dopple** GitHub page](https://github.com/synesissoftware/dopple).


### Dependencies

At **0.0.6** **dopple** / **git-dopple** depend on:

* [**2be**](https://github.com/synesissoftware/2be);
* [**b64**](https://github.com/synesissoftware/b64) — temporary explicit locate
  until **pantheios-config** exports `find_dependency(b64)`;
* [**CLASP**](https://github.com/synesissoftware/CLASP);
* [**collect-c**](https://github.com/synesissoftware/collect-c);
* [**cstring**](https://github.com/synesissoftware/cstring);
* [**Diagnosticism**](https://github.com/synesissoftware/Diagnosticism);
* [**libgit2**](https://github.com/libgit2/libgit2);
* [**Pantheios**](https://github.com/synesissoftware/Pantheios);
* [**Pantheios.Extras.Main**](https://github.com/synesissoftware/Pantheios.Extras.Main);
* [**recls**](https://github.com/synesissoftware/recls);
* [**shwild**](https://github.com/synesissoftware/shwild);
* [**sistools-common-c**](https://github.com/sistools/sistools-common-c);
* [**STLSoft**](https://github.com/synesissoftware/STLSoft);
* [**tomlc17**](https://github.com/cktan/tomlc17);
* [**UNIXem**](https://github.com/synesissoftware/UNIXem) — Windows without a
  native Unix flavour (`USE_UNIXEM`);


#### Optional Dependencies

* [**libCLImate**](https://github.com/synesissoftware/libCLImate) — deferred;
  first CLI cuts will use **CLASP** directly;
* [**woad**](https://github.com/synesissoftware/woad) — deferred; will provide
  coloured, discoverable CLI output. It is not yet ready, but will be by the
  time that cut lands;


#### Tests-only Dependencies

For unit-testing, **dopple** depends additionally on:

* [**xTests**](https://github.com/synesissoftware/xTests);


### License

**dopple** is released under the 3-clause BSD license. See [LICENSE](./LICENSE)
for details.


<!-- ########################### end of file ########################### -->

