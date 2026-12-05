<?php

declare(strict_types=1);

beforeEach(fn () => function_exists('posi_mem_alloc') || test()->markTestSkipped('needs ext-posi for the memory the breaks are written to'));

it('writes one WORDBREAK_* byte for each byte of UTF-8 text', function (): void {
    expect(breaks('set_wordbreaks_utf8', 'ab cd', 5))->toBe([null, [
        WORDBREAK_NOBREAK, WORDBREAK_BREAK, WORDBREAK_BREAK, WORDBREAK_NOBREAK, WORDBREAK_BREAK,
    ]]);
});

it('marks the bytes inside a UTF-8 sequence WORDBREAK_INSIDEACHAR', function (): void {
    expect(breaks('set_wordbreaks_utf8', "\u{E9}t\u{E9}", 5)[1])->toBe([
        WORDBREAK_INSIDEACHAR, WORDBREAK_NOBREAK, WORDBREAK_NOBREAK, WORDBREAK_INSIDEACHAR, WORDBREAK_BREAK,
    ]);
});

it('writes one byte for each code unit of UTF-16 and UTF-32 text', function (string $function, string $encoding): void {
    expect(breaks($function, mb_convert_encoding('ab cd', $encoding, 'UTF-8'), 5)[1])->toBe([
        WORDBREAK_NOBREAK, WORDBREAK_BREAK, WORDBREAK_BREAK, WORDBREAK_NOBREAK, WORDBREAK_BREAK,
    ]);
})->with([
    'utf16' => ['set_wordbreaks_utf16', pack('S', 1) === "\x01\x00" ? 'UTF-16LE' : 'UTF-16BE'],
    'utf32' => ['set_wordbreaks_utf32', pack('L', 1) === "\x01\x00\x00\x00" ? 'UTF-32LE' : 'UTF-32BE'],
]);

it('refuses a len past the text, which libunibreak would read past', function (): void {
    expect(fn () => set_wordbreaks_utf8('ab', 3, null, 0))
        ->toThrow(ValueError::class, 'set_wordbreaks_utf8(): Argument #2 ($len) must be between 0 and the number of 1-byte code units in argument #1 ($s)');
});

it('keeps the constants of wordbreak.h', function (): void {
    expect([WORDBREAK_BREAK, WORDBREAK_NOBREAK, WORDBREAK_INSIDEACHAR])->toBe([0, 1, 2]);
    init_wordbreak();
});
