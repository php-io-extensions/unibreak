---
type: Module
title: Text and addresses
description: How the text, its length, the index and the break address reach libunibreak, and the two refusals.
resource: src/runtime.c
tags: [libunibreak, zend, memory]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-04T19:48:00-05:00 }
sources:
  - id: runtime
    resource: src/runtime.c
    title: phpub_text and phpub_index
---

# Overview

libunibreak has no objects, so the extension has no handles. Each call takes the text, its length and, for the `set_*breaks_*` calls, the address the breaks are written to.[^runtime]

The text is a PHP `string`, passed where PHP keeps it, as `const utf8_t *`, `const utf16_t *` or `const utf32_t *`. `len` counts code units of that width. libunibreak reads `len` units with no bound of its own, so `phpub_text` (a `helpers.marshal` function) refuses a `len` below 0 or past the string's length divided by the unit (site `unibreak-text-length`).[^runtime]

`char *brks` is an `int` (typemap `"char*": ["int"]). The extension casts it to the pointer and never allocates, copies or frees it; the caller gives memory that holds `len` bytes, or one byte a code point for the `_per_code_point` calls. With a `len` of 0, libunibreak writes nothing and the address is not read.

`size_t *ip` in `ub_get_next_char_*` is a by-reference `int`. `phpub_index` reads it as ZPP reads an int, then refuses one below 0 or past `len` (site `unibreak-next-index`): libunibreak asserts `*ip <= len`, which aborts, and where the assert is compiled out reads `s[*ip]`. The index libunibreak moves to is written back after the call.[^runtime]

`const char *lang` is a `?string`; `null` is NULL, which libunibreak checks before it reads a language. Word and grapheme breaking do not read it.

[^runtime]: phpub_text and phpub_index
