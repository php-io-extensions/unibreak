---
type: Runbook
title: Build, install, test
description: Release and probe builds on macOS and Linux, and the test runs that gate a commit.
resource: install-macos.sh
tags: [libunibreak, build]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-04T19:48:00-05:00 }
sources:
  - id: mac
    resource: install-macos.sh
    title: macOS installer
---

# Overview

macOS: `bash install-macos.sh` builds in a temp copy for Homebrew `php@8.4` and `php@8.4-zts`, installs, ad-hoc signs and enables `30-unibreak.ini`. It fails on any warning from `src/`.[^mac]

Linux (Debian trixie with libunibreak 6.1, Ubuntu 24.04 with 5.1, the floor): `bash install-debian-trixie.sh` in the checkout. It needs sudo to install the `.so` and the ini files.

Probe build: `UNIBREAK_CONFIGURE=--enable-unibreak-probes bash install-macos.sh /opt/homebrew/opt/php@8.4/bin/php`. Run `tests/Probes`, then reinstall the release build. Never ship a probe build.

Tests: `php84 $(which composer) install`, then `XDEBUG_MODE=off php84 -d memory_limit=128M vendor/bin/pest` and the same with `zhp`. The break tests need ext-posi loaded for their memory, and skip without it. Gate a commit on the exit code.

[^mac]: macOS installer
