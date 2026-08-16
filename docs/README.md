# dopple - Design notes <!-- omit in toc -->


## Table of Contents <!-- omit in toc -->

- [Status](#status)
- [Intended product](#intended-product)
- [Plan](#plan)


## Status

**0.0.6** applies owner-translations from **~/.sis_dopple** after inferring
the remote name from the repository owner (e.g. `synesissoftware` → `ss`
when configured), then applies repeatable `--translate` / `-t` `owner=remote`
overrides so the command line wins. A missing config file is ignored; parse
and validation failures report file, line, and column offset. Clone is not
implemented; **git-dopple** prints the inferred URI and remote name. The
implementation was reviewed before clone; comments for non-trivial
functions are next.


## Intended product

**git-dopple** is intended for use as `git dopple` when the **git-dopple**
program is on **PATH**. The reusable behaviour lives in the **dopple** C
library.


## Plan

User-facing material (**man page**, **--help**, FAQ / usage notes) is
expanded as flags and behaviours land; **doc/git-dopple.1** is a skeleton
from **0.0.1**. **.cursor/** and **scripts/** stay out of the published tree
until after v0.1.

The user configuration file is **~/.sis_dopple** (TOML). This cut reads
`[owner-translations]` as a table of strings (`owner = "remote-name"`);
other top-level keys are ignored. A missing file is equivalent to an empty
translation table. Matching is exact and case-sensitive. Parse and
validation failures report file, line, and column offset.

Cut order from **0.0.6**:

* ~~~thorough review of the implementation code (library API, **git-dopple**,
  error paths, ownership, tests, and style) before clone~~~;
* comments for all non-trivial implementation functions;
* clone via **libgit2**;
* known clones / secondary remotes (`no_push`);
* coloured, discoverable output via **woad** (not ready yet; will be by the
  time this cut lands);
* drop explicit **b64** locate once **pantheios-config** exports
  `find_dependency(b64)`;
* packaging (vcpkg, Homebrew, APT) after a stable CMake install story;


<!-- ########################### end of file ########################### -->
