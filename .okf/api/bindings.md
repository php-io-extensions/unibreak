---
type: API
title: Bindings
description: Every bound libunibreak function and constant, by the stub that declares it.
resource: stubs/
tags: [libunibreak, api]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-04T19:48:00-05:00 }
sources:
  - id: stubs
    resource: stubs/
    title: The stubs
---

# Overview

One stub per libunibreak header.[^stubs]

| Stub | C file | Functions | Constants |
|---|---|---|---|
| `unibreak.stub.php` | `src/unibreak.c` | — | `UNIBREAK_VERSION` |
| `unibreakdef.stub.php` | `src/unibreakdef.c` | `ub_get_next_char_utf8`, `ub_get_next_char_utf16`, `ub_get_next_char_utf32` | `EOS` |
| `linebreak.stub.php` | `src/linebreak.c` | `init_linebreak`, `set_linebreaks_utf8`, `set_linebreaks_utf16`, `set_linebreaks_utf32`, `set_linebreaks_utf8_per_code_point`, `set_linebreaks_utf16_per_code_point`, `is_line_breakable` | `LINEBREAK_MUSTBREAK`, `LINEBREAK_ALLOWBREAK`, `LINEBREAK_NOBREAK`, `LINEBREAK_INSIDEACHAR`, `LINEBREAK_INDETERMINATE` |
| `wordbreak.stub.php` | `src/wordbreak.c` | `init_wordbreak`, `set_wordbreaks_utf8`, `set_wordbreaks_utf16`, `set_wordbreaks_utf32` | `WORDBREAK_BREAK`, `WORDBREAK_NOBREAK`, `WORDBREAK_INSIDEACHAR` |
| `graphemebreak.stub.php` | `src/graphemebreak.c` | `init_graphemebreak`, `set_graphemebreaks_utf8`, `set_graphemebreaks_utf16`, `set_graphemebreaks_utf32` | `GRAPHEMEBREAK_BREAK`, `GRAPHEMEBREAK_NOBREAK`, `GRAPHEMEBREAK_INSIDEACHAR` |

`unibreak_version`, the library's version as a `const int`, is a variable, not a function; `php --ri unibreak` shows it beside `UNIBREAK_VERSION`. `linebreakdef.h` is not bound: 5.1 installs it and 8.0 does not.

[^stubs]: The stubs
