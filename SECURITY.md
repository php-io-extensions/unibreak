# Security Policy

## Supported versions

ext-unibreak is pre-1.0. No 0.x release receives security fixes or advisories; fixes land in the
next release line. Security support starts with 1.0.

| Version | Security fixes |
|---------|----------------|
| < 1.0   | No             |

## Reporting a vulnerability

Please don't open a public issue for a security problem.

Report it privately through GitHub: the **Report a vulnerability** button on the
[php-io-extensions/unibreak](https://github.com/php-io-extensions/unibreak) repository's **Security** tab.
If that isn't available, email **info@projectsaturnstudios.com**.

Include what you found, the affected version, your platform, PHP build (NTS or ZTS) and the
libunibreak version (`php --ri unibreak`), the text that triggers it, and the smallest PHP script that
shows it. Reports are read and weighed for the release line in development; before 1.0 there is no
response-time commitment.

A defect in libunibreak itself belongs with the libunibreak project. Report it here as well when
ext-unibreak should guard against it.

## Security model

ext-unibreak binds libunibreak one to one: it passes what PHP gives it to libunibreak, so it is exactly
as robust as the libunibreak it is linked against. Keep it patched; the installers link whatever
pkg-config finds. libunibreak reads the text it is given and writes the breaks to the address it is
given; it opens nothing.

- **Refusals.** The extension refuses a call only where libunibreak would read outside the text: a
  `len` that is negative or runs past the string, and an `$ip` outside 0 to `len` in
  `ub_get_next_char_*()`. Each refusal is a `ValueError`, and each has a probe test that shows the
  crash without it.
- **Pass-through.** A `null` language is NULL, which libunibreak checks for.
- **Addresses.** `$brks` is trusted: the `set_*breaks_*` calls write `len` bytes to it. Never pass it
  an integer from untrusted input, and give it memory that holds `len` bytes and outlives the call.

A report is in scope when ext-unibreak itself reads or writes memory it should not, leaks, or crashes on
a call that its README does not document as a pass-through.
