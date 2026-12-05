<?php

declare(strict_types=1);

// Site unibreak-next-index (outcome 1): ub_get_next_char_utf8, _utf16 and _utf32 assert *ip <= len, which aborts,
// and where the assert is compiled out read the text at *ip, outside the string.

beforeEach(fn () => requireProbeBuild());

it('refuses an index past len, which libunibreak asserts (SIGABRT) or reads past (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $ip = 1 << 40;

        return ub_get_next_char_utf8('abc', 3, $ip);
    PHP;

    $kept = ubChild($code);
    $off = ubChild($code, 'unibreak-next-index');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: ub_get_next_char_utf8(): Argument #3 ($ip) must be between 0 and argument #2 ($len)')
        ->and($off['signal'])->toBeIn([PROBE_SIGABRT, PROBE_SIGSEGV, PROBE_SIGBUS]);
});

it('passes an index equal to len, which answers EOS', function (): void {
    expect(ubChild("\$ip = 3;\nreturn ub_get_next_char_utf8('abc', 3, \$ip);")['result'])->toBe(0xFFFFFFFF);
});
