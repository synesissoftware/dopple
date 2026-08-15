# dopple - Design notes <!-- omit in toc -->


## Table of Contents <!-- omit in toc -->

- [Status](#status)
- [Intended product](#intended-product)
- [Plan](#plan)


## Status

**0.0.3** infers a clone URI scheme so `github.com/owner/repo` becomes
`https://github.com/owner/repo`. Existing schemes, scp-like SSH forms, and
local paths are left unchanged. **git-dopple** prints the inferred URI;
clone is not implemented yet. **Pantheios** is initialised via
**Pantheios.Extras.Main**.


## Intended product

**git-dopple** is intended for use as `git dopple` when the **git-dopple**
program is on **PATH**. The reusable behaviour lives in the **dopple** C
library.


## Plan

User-facing material (**man page**, **--help**, FAQ / usage notes) is
expanded as flags and behaviours land; **doc/git-dopple.1** is a skeleton
from **0.0.1**. **.cursor/** and **scripts/** stay out of the published tree
until after v0.1.

Cut order from **0.0.3**:

* remote-name inference;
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
