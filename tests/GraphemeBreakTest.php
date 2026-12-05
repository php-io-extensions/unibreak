<?php

declare(strict_types=1);

beforeEach(fn () => function_exists('posi_mem_alloc') || test()->markTestSkipped('needs ext-posi for the memory the breaks are written to'));

it('keeps a combining mark in the grapheme of its base', function (): void {
    expect(breaks('set_graphemebreaks_utf8', "e\u{301}x", 4))->toBe([null, [
        GRAPHEMEBREAK_NOBREAK, GRAPHEMEBREAK_INSIDEACHAR, GRAPHEMEBREAK_BREAK, GRAPHEMEBREAK_BREAK,
    ]]);
});

it('keeps a regional indicator pair in one grapheme', function (): void {
    expect(breaks('set_graphemebreaks_utf32', pack('L*', 0x1F1FA, 0x1F1F8, 0x61), 3)[1])->toBe([
        GRAPHEMEBREAK_NOBREAK, GRAPHEMEBREAK_BREAK, GRAPHEMEBREAK_BREAK,
    ]);
});

it('writes one byte for each code unit of UTF-16 text', function (): void {
    expect(breaks('set_graphemebreaks_utf16', pack('S*', 0x65, 0x301, 0x78), 3)[1])->toBe([
        GRAPHEMEBREAK_NOBREAK, GRAPHEMEBREAK_BREAK, GRAPHEMEBREAK_BREAK,
    ]);
});

it('refuses a len past the text, which libunibreak would read past', function (): void {
    expect(fn () => set_graphemebreaks_utf32('abcd', 2, null, 0))
        ->toThrow(ValueError::class, 'set_graphemebreaks_utf32(): Argument #2 ($len) must be between 0 and the number of 4-byte code units in argument #1 ($s)');
});

it('keeps the constants of graphemebreak.h', function (): void {
    expect([GRAPHEMEBREAK_BREAK, GRAPHEMEBREAK_NOBREAK, GRAPHEMEBREAK_INSIDEACHAR])->toBe([0, 1, 2]);
    init_graphemebreak();
});
