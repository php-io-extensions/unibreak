<?php

declare(strict_types=1);

require_once __DIR__.'/../scripts/support.php';

it('counts the functions each header declares at the start of a line, sorted, once each, not typedefs, macros or comments', function (): void {
    $header = "void init_linebreak(void);\n"
        ."void set_linebreaks_utf8(\n        const utf8_t *s, size_t len, const char *lang, char *brks);\n"
        ."size_t set_linebreaks_utf8_per_code_point(\n        const utf8_t *s, size_t len, const char *lang, char *brks);\n"
        ."typedef utf32_t (*get_next_char_t)(const void *, size_t, size_t *);\n"
        ."/* void commented_out(void); */\n"
        ."#define ARRAY_LEN(x) (sizeof(x) / sizeof(x[0]))\n"
        ."extern const int unibreak_version;\n";

    expect(support_counted(['linebreak.h' => $header]))
        ->toBe(['linebreak.h' => ['init_linebreak', 'set_linebreaks_utf8', 'set_linebreaks_utf8_per_code_point']]);
});

it('reads the top-level functions of a stub', function (): void {
    $stub = "<?php\nfunction init_linebreak(): void {}\n/** @var int */\nconst EOS = UNKNOWN;\nfunction is_line_breakable(int \$char1, int \$char2, ?string \$lang): int {}\n";

    expect(support_functions($stub))->toBe(['init_linebreak', 'is_line_breakable']);
});

it('renders one line per function and lists the bindings that match none', function (): void {
    $md = support_render(['linebreak.h' => ['init_linebreak', 'is_line_breakable']], ['init_linebreak' => true, 'ub_helper' => true], 'libunibreak 5.1', '2026-12-04');

    expect($md)->toContain('- [x] `init_linebreak`')
        ->toContain('- [ ] `is_line_breakable`')
        ->toContain('## linebreak.h (1 / 2)')
        ->toContain('libunibreak 5.1 — 1 / 2 members bound (50.0%) — 2026-12-04')
        ->toContain('- `ub_helper`');
});

it('computes the badge from the counts', function (): void {
    expect(support_badge('libunibreak API', 18, 18))
        ->toBe('[![libunibreak API](https://img.shields.io/badge/libunibreak_API-100.0%25_%2818%2F18%29-blue?style=flat-square)](SUPPORT.md)');
});

it('compares a support list without its date', function (): void {
    expect(support_same("libunibreak 5.1 — 2 / 4 members bound (50.0%) — 2026-12-04\n", "libunibreak 5.1 — 2 / 4 members bound (50.0%) — 2026-12-09\n"))->toBeTrue();
});
