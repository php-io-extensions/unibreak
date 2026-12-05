<?php

/** @generate-class-entries */

/**
 * @var int
 * @cvalue GRAPHEMEBREAK_BREAK
 */
const GRAPHEMEBREAK_BREAK = UNKNOWN;

/**
 * @var int
 * @cvalue GRAPHEMEBREAK_NOBREAK
 */
const GRAPHEMEBREAK_NOBREAK = UNKNOWN;

/**
 * @var int
 * @cvalue GRAPHEMEBREAK_INSIDEACHAR
 */
const GRAPHEMEBREAK_INSIDEACHAR = UNKNOWN;

function init_graphemebreak(): void {}

/**
 * Writes one GRAPHEMEBREAK_* byte for each of the first $len bytes of $s to the address $brks, which must hold $len
 * bytes. $brks is trusted. $len past the string is refused.
 */
function set_graphemebreaks_utf8(string $s, int $len, ?string $lang, int $brks): void {}

/** As set_graphemebreaks_utf8(), over $len 16-bit code units of $s: one byte at $brks for each code unit. */
function set_graphemebreaks_utf16(string $s, int $len, ?string $lang, int $brks): void {}

/** As set_graphemebreaks_utf8(), over $len 32-bit code units of $s: one byte at $brks for each code unit. */
function set_graphemebreaks_utf32(string $s, int $len, ?string $lang, int $brks): void {}
