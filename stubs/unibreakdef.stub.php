<?php

/** @generate-class-entries */

/**
 * @var int
 * @cvalue EOS
 */
const EOS = UNKNOWN;

/**
 * The code point at byte $ip of the first $len bytes of $s, or EOS at the end; $ip moves past it. $len past the
 * string, or $ip outside 0 to $len, is refused.
 */
function ub_get_next_char_utf8(string $s, int $len, int &$ip): int {}

/** As ub_get_next_char_utf8(), over $len 16-bit code units of $s; $ip counts code units. */
function ub_get_next_char_utf16(string $s, int $len, int &$ip): int {}

/** As ub_get_next_char_utf8(), over $len 32-bit code units of $s; $ip counts code units. */
function ub_get_next_char_utf32(string $s, int $len, int &$ip): int {}
