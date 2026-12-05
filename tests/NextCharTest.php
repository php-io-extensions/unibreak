<?php

declare(strict_types=1);

it('reads UTF-8 one code point at a time, moving the index past it, and answers EOS at the end', function (): void {
    $s = "a\u{E9}\u{1F600}";
    $ip = 0;
    $read = [];
    while (($ch = ub_get_next_char_utf8($s, strlen($s), $ip)) !== EOS) {
        $read[] = [$ch, $ip];
    }

    expect($read)->toBe([[0x61, 1], [0xE9, 3], [0x1F600, 7]])
        ->and($ip)->toBe(7)
        ->and(EOS)->toBe(0xFFFFFFFF);
});

it('answers EOS for a UTF-8 sequence cut off by len, and leaves the index', function (): void {
    $ip = 1;

    expect(ub_get_next_char_utf8("a\u{1F600}", 3, $ip))->toBe(EOS)
        ->and($ip)->toBe(1);
});

it('joins a UTF-16 surrogate pair and counts the index in code units', function (): void {
    $s = pack('S*', 0x61, 0xD83D, 0xDE00);
    $ip = 0;

    expect(ub_get_next_char_utf16($s, 3, $ip))->toBe(0x61)
        ->and(ub_get_next_char_utf16($s, 3, $ip))->toBe(0x1F600)
        ->and($ip)->toBe(3)
        ->and(ub_get_next_char_utf16($s, 3, $ip))->toBe(EOS);
});

it('reads UTF-32 one code unit at a time', function (): void {
    $ip = 1;

    expect(ub_get_next_char_utf32(pack('L*', 0x61, 0x1F600), 2, $ip))->toBe(0x1F600)
        ->and($ip)->toBe(2);
});

it('refuses an index outside 0 to len, where libunibreak asserts or reads outside the text', function (int $ip): void {
    expect(fn () => ub_get_next_char_utf8('abc', 3, $ip))
        ->toThrow(ValueError::class, 'ub_get_next_char_utf8(): Argument #3 ($ip) must be between 0 and argument #2 ($len)');
})->with(['past len' => 4, 'negative' => -1]);

it('refuses a len past the text', function (): void {
    $ip = 0;

    expect(fn () => ub_get_next_char_utf16('abc', 2, $ip))
        ->toThrow(ValueError::class, 'ub_get_next_char_utf16(): Argument #2 ($len) must be between 0 and the number of 2-byte code units in argument #1 ($s)');
});

it('takes the index as an int', function (): void {
    $ip = 'x';

    expect(fn () => ub_get_next_char_utf8('abc', 3, $ip))
        ->toThrow(TypeError::class, 'ub_get_next_char_utf8(): Argument #3 ($ip) must be of type int, string given');
});

it('keeps the version of the headers it was built against', function (): void {
    expect(UNIBREAK_VERSION)->toBeGreaterThanOrEqual(0x0501);
});
