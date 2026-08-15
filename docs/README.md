# dopple - Design notes <!-- omit in toc -->


## Table of Contents <!-- omit in toc -->

- [Status](#status)
- [Intended product](#intended-product)
- [Plan](#plan)


## Status

**0.0.1** adds **git-dopple** with **CLASP** `--help` / `--version`. The
version line is formatted by **Diagnosticism** (via **sistools-common-c**).
**CMakeLists.txt** locates **STLSoft** before other Synesis packages. Clone
behaviour is not implemented yet.


## Intended product

**git-dopple** is intended for use as `git dopple` when the **git-dopple**
program is on **PATH**. The reusable behaviour lives in the **dopple** C
library.


## Plan

User-facing material (**man page**, **--help**, FAQ / usage notes) is
expanded as flags and behaviours land; **doc/git-dopple.1** is a skeleton
from **0.0.1**. **.cursor/** and **scripts/** stay out of the published tree
until after v0.1.

Cut order from **0.0.1**:

* wire remaining library dependencies (**2be**, **collect-c**, **cstring**,
  **libgit2**, **Pantheios**, **recls**, **shwild**, **tomlc17**, **UNIXem**
  as needed);
* URI scheme inference;
* remote-name inference;
* **~/.sis_dopple** owner-translations;
* command-line overrides of those translations;
* clone via **libgit2**;
* known clones / secondary remotes (`no_push`);
* coloured, discoverable output;
* packaging (vcpkg, Homebrew, APT) after a stable CMake install story;


<!-- ########################### end of file ########################### -->
