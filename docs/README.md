# dopple - Design notes <!-- omit in toc -->


## Table of Contents <!-- omit in toc -->

- [Status](#status)
- [Intended product](#intended-product)
- [Plan](#plan)


## Status

**0.0.4** infers the primary remote name from the repository owner (e.g.
`synesissoftware` from `github.com/synesissoftware/xqsr3`). Local paths and
`file:` URIs keep Git’s default `origin`. Owner-translations from
**~/.sis_dopple** and CLI overrides are not applied yet. Clone is not
implemented; **git-dopple** prints the inferred URI and remote name.


## Intended product

**git-dopple** is intended for use as `git dopple` when the **git-dopple**
program is on **PATH**. The reusable behaviour lives in the **dopple** C
library.


## Plan

User-facing material (**man page**, **--help**, FAQ / usage notes) is
expanded as flags and behaviours land; **doc/git-dopple.1** is a skeleton
from **0.0.1**. **.cursor/** and **scripts/** stay out of the published tree
until after v0.1.

Cut order from **0.0.4**:

* **~/.sis_dopple** owner-translations;
* command-line overrides of those translations;
* clone via **libgit2**;
* known clones / secondary remotes (`no_push`);
* coloured, discoverable output via **woad** (not ready yet; will be by the
  time this cut lands);
* drop explicit **b64** locate once **pantheios-config** exports
  `find_dependency(b64)`;
* packaging (vcpkg, Homebrew, APT) after a stable CMake install story;


<!-- ########################### end of file ########################### -->
