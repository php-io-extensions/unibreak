<?php

/** @generate-class-entries */

/**
 * @var int
 * @cvalue WORDBREAK_BREAK
 */
const WORDBREAK_BREAK = UNKNOWN;

/**
 * @var int
 * @cvalue WORDBREAK_NOBREAK
 */
const WORDBREAK_NOBREAK = UNKNOWN;

/**
 * @var int
 * @cvalue WORDBREAK_INSIDEACHAR
 */
const WORDBREAK_INSIDEACHAR = UNKNOWN;

function init_wordbreak(): void {}

/**
 * Writes one WORDBREAK_* byte for each of the first $len bytes of $s to the address $brks, which must hold $len
 * bytes. $brks is trusted. $len past the string is refused.
 */
function set_wordbreaks_utf8(string $s, int $len, ?string $lang, int $brks): void {}

/** As set_wordbreaks_utf8(), over $len 16-bit code units of $s: one byte at $brks for each code unit. */
function set_wordbreaks_utf16(string $s, int $len, ?string $lang, int $brks): void {}

/** As set_wordbreaks_utf8(), over $len 32-bit code units of $s: one byte at $brks for each code unit. */
function set_wordbreaks_utf32(string $s, int $len, ?string $lang, int $brks): void {}
