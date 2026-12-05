---
type: Runbook
title: Adding a binding
description: Declare it in the stub of its header, regenerate arginfo, implement it beside that stub, test it, and refresh coverage.
resource: stubs/
tags: [libunibreak, contributing]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-04T19:48:00-05:00 }
sources:
  - id: build
    resource: runbooks/build.md
    title: Build runbook
---

# Overview

1. Check the function or constant exists in libunibreak 5.1 (the floor), in a header it installs. Add it to the stub of that header: `stubs/linebreak.stub.php`, `wordbreak.stub.php`, `graphemebreak.stub.php`, `unibreakdef.stub.php`, or `unibreak.stub.php` for `unibreakbase.h`. A new header is a new stub and a new `src/<header>.c`, added to `config.m4` and registered from `PHP_MINIT_FUNCTION` in `src/unibreak.c`. ext-guard checks the stub against the libunibreak headers.
2. `php84 /opt/homebrew/opt/php@8.4/lib/php/build/gen_stub.php stubs`. Commit the stub and the arginfo.
3. Implement it in the C file that includes that arginfo, one written-out `ZEND_FUNCTION` per stub function. A text goes through `phpub_text` before the call, an index through `phpub_index`. Read what libunibreak dereferences before choosing between pass-through and a new refusal site.
4. Write the test first, watch it fail, build per [build](/runbooks/build.md), watch it pass.
5. `php84 scripts/support.php` refreshes SUPPORT.md and the README badge.

[^build]: Build runbook
