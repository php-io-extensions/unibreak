<?php

/** @generate-class-entries */

/**
 * @var int
 * @cvalue LINEBREAK_MUSTBREAK
 */
const LINEBREAK_MUSTBREAK = UNKNOWN;

/**
 * @var int
 * @cvalue LINEBREAK_ALLOWBREAK
 */
const LINEBREAK_ALLOWBREAK = UNKNOWN;

/**
 * @var int
 * @cvalue LINEBREAK_NOBREAK
 */
const LINEBREAK_NOBREAK = UNKNOWN;

/**
 * @var int
 * @cvalue LINEBREAK_INSIDEACHAR
 */
const LINEBREAK_INSIDEACHAR = UNKNOWN;

/**
 * @var int
 * @cvalue LINEBREAK_INDETERMINATE
 */
const LINEBREAK_INDETERMINATE = UNKNOWN;

function init_linebreak(): void {}

/**
 * Writes one LINEBREAK_* byte for each of the first $len bytes of $s to the address $brks, which must hold $len
 * bytes. $brks is trusted. $len past the string is refused.
 */
function set_linebreaks_utf8(string $s, int $len, ?string $lang, int $brks): void {}

/** As set_linebreaks_utf8(), over $len 16-bit code units of $s: one byte at $brks for each code unit. */
function set_linebreaks_utf16(string $s, int $len, ?string $lang, int $brks): void {}

/** As set_linebreaks_utf8(), over $len 32-bit code units of $s: one byte at $brks for each code unit. */
function set_linebreaks_utf32(string $s, int $len, ?string $lang, int $brks): void {}

/** As set_linebreaks_utf8(), one byte at $brks for each code point; returns how many it wrote. */
function set_linebreaks_utf8_per_code_point(string $s, int $len, ?string $lang, int $brks): int {}

/** As set_linebreaks_utf16(), one byte at $brks for each code point; returns how many it wrote. */
function set_linebreaks_utf16_per_code_point(string $s, int $len, ?string $lang, int $brks): int {}

function is_line_breakable(int $char1, int $char2, ?string $lang): int {}
