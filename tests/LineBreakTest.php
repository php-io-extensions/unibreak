<?php

declare(strict_types=1);

beforeEach(fn () => function_exists('posi_mem_alloc') || test()->markTestSkipped('needs ext-posi for the memory the breaks are written to'));

it('writes one LINEBREAK_* byte for each byte of UTF-8 text', function (): void {
    expect(breaks('set_linebreaks_utf8', 'ab cd', 5))->toBe([null, [
        LINEBREAK_NOBREAK, LINEBREAK_NOBREAK, LINEBREAK_ALLOWBREAK, LINEBREAK_NOBREAK, LINEBREAK_INDETERMINATE,
    ]]);
});

it('marks the bytes inside a UTF-8 sequence LINEBREAK_INSIDEACHAR', function (): void {
    expect(breaks('set_linebreaks_utf8', "a\u{E9} b", 5)[1])->toBe([
        LINEBREAK_NOBREAK, LINEBREAK_INSIDEACHAR, LINEBREAK_NOBREAK, LINEBREAK_ALLOWBREAK, LINEBREAK_INDETERMINATE,
    ]);
});

it('marks a line feed LINEBREAK_MUSTBREAK, at the end of the text as well', function (): void {
    expect(breaks('set_linebreaks_utf8', "a\nb\n", 4)[1])->toBe([
        LINEBREAK_NOBREAK, LINEBREAK_MUSTBREAK, LINEBREAK_NOBREAK, LINEBREAK_MUSTBREAK,
    ]);
});

it('reads only the first len bytes of the text', function (): void {
    expect(breaks('set_linebreaks_utf8', 'ab cd', 3)[1])->toBe([LINEBREAK_NOBREAK, LINEBREAK_NOBREAK, LINEBREAK_INDETERMINATE]);
});

it('writes one byte for each code unit of UTF-16 and UTF-32 text', function (string $function, string $encoding): void {
    expect(breaks($function, mb_convert_encoding('ab cd', $encoding, 'UTF-8'), 5)[1])->toBe([
        LINEBREAK_NOBREAK, LINEBREAK_NOBREAK, LINEBREAK_ALLOWBREAK, LINEBREAK_NOBREAK, LINEBREAK_INDETERMINATE,
    ]);
})->with([
    'utf16' => ['set_linebreaks_utf16', pack('S', 1) === "\x01\x00" ? 'UTF-16LE' : 'UTF-16BE'],
    'utf32' => ['set_linebreaks_utf32', pack('L', 1) === "\x01\x00\x00\x00" ? 'UTF-32LE' : 'UTF-32BE'],
]);

it('writes one byte for each code point and returns how many', function (): void {
    expect(breaks('set_linebreaks_utf8_per_code_point', "a\u{E9} b", 5))->toBe([4, [
        LINEBREAK_NOBREAK, LINEBREAK_NOBREAK, LINEBREAK_ALLOWBREAK, LINEBREAK_INDETERMINATE, 0,
    ]]);
    expect(breaks('set_linebreaks_utf16_per_code_point', mb_convert_encoding("a\u{1F600}", pack('S', 1) === "\x01\x00" ? 'UTF-16LE' : 'UTF-16BE', 'UTF-8'), 3))
        ->toBe([2, [LINEBREAK_ALLOWBREAK, LINEBREAK_INDETERMINATE, 0]]);
});

it('writes nothing for an empty text', function (): void {
    set_linebreaks_utf8('', 0, null, 0);

    expect(breaks('set_linebreaks_utf8', 'ab', 0))->toBe([null, []]);
});

it('answers whether a line may break between two characters, by language', function (): void {
    expect(is_line_breakable(0x61, 0x20, null))->toBe(LINEBREAK_NOBREAK)
        ->and(is_line_breakable(0x20, 0x61, null))->toBe(LINEBREAK_ALLOWBREAK)
        // U+2460 is ambiguous: alphabetic, unless the language is Chinese, Japanese or Korean.
        ->and(is_line_breakable(0x2460, 0x2460, null))->toBe(LINEBREAK_NOBREAK)
        ->and(is_line_breakable(0x2460, 0x2460, 'zh'))->toBe(LINEBREAK_ALLOWBREAK)
        // U+3041 is a conditional Japanese starter: a non-starter under strict breaking.
        ->and(is_line_breakable(0x3041, 0x3041, null))->toBe(LINEBREAK_ALLOWBREAK)
        ->and(is_line_breakable(0x3041, 0x3041, 'ja-strict'))->toBe(LINEBREAK_NOBREAK);
});

it('reads the language of set_linebreaks_utf8', function (): void {
    $text = "\u{2460}\u{2460}";

    expect(breaks('set_linebreaks_utf8', $text, 6)[1][2])->toBe(LINEBREAK_NOBREAK)
        ->and(breaks('set_linebreaks_utf8', $text, 6, 'zh')[1][2])->toBe(LINEBREAK_ALLOWBREAK);
});

it('refuses a len past the text, which libunibreak would read past', function (string $function, string $s, int $len, string $message): void {
    expect(fn () => $function($s, $len, null, 0))->toThrow(ValueError::class, $message);
})->with([
    'utf8' => ['set_linebreaks_utf8', 'ab', 3, 'set_linebreaks_utf8(): Argument #2 ($len) must be between 0 and the number of 1-byte code units in argument #1 ($s)'],
    'negative' => ['set_linebreaks_utf8', 'ab', -1, 'set_linebreaks_utf8(): Argument #2 ($len) must be between 0 and the number of 1-byte code units in argument #1 ($s)'],
    'utf16' => ['set_linebreaks_utf16', 'abc', 2, 'set_linebreaks_utf16(): Argument #2 ($len) must be between 0 and the number of 2-byte code units in argument #1 ($s)'],
    'utf32' => ['set_linebreaks_utf32', 'abcdefg', 2, 'set_linebreaks_utf32(): Argument #2 ($len) must be between 0 and the number of 4-byte code units in argument #1 ($s)'],
    'per code point' => ['set_linebreaks_utf8_per_code_point', 'ab', 3, 'set_linebreaks_utf8_per_code_point(): Argument #2 ($len) must be between 0 and the number of 1-byte code units in argument #1 ($s)'],
]);

it('keeps the constants of linebreak.h', function (): void {
    expect([LINEBREAK_MUSTBREAK, LINEBREAK_ALLOWBREAK, LINEBREAK_NOBREAK, LINEBREAK_INSIDEACHAR, LINEBREAK_INDETERMINATE])->toBe([0, 1, 2, 3, 4]);
    init_linebreak();
});
