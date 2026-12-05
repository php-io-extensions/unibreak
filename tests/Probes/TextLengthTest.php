<?php

declare(strict_types=1);

// Site unibreak-text-length (outcome 1): libunibreak reads the len code units the caller gives, with no bound
// of its own. A len past the string makes it read past the end of PHP's memory.

beforeEach(fn () => requireProbeBuild());

it('refuses a len past the text, which libunibreak reads past (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $ip = 1 << 39;

        return ub_get_next_char_utf8('a', 1 << 40, $ip);
    PHP;

    $kept = ubChild($code);
    $off = ubChild($code, 'unibreak-text-length');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: ub_get_next_char_utf8(): Argument #2 ($len) must be between 0 and the number of 1-byte code units in argument #1 ($s)')
        ->and($off['signal'])->toBeIn([PROBE_SIGSEGV, PROBE_SIGBUS]);
});

it('passes a len of 0, which reads nothing', function (): void {
    expect(ubChild("\$ip = 0;\nreturn ub_get_next_char_utf8('', 0, \$ip);")['result'])->toBe(0xFFFFFFFF);
});
