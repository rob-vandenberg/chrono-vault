# Chrono Vault

A password manager for Windows, Linux, macOS, Android and iOS, in C++ with Qt 6.

It keeps your logins, passwords, one-time codes and other secrets in an encrypted vault, and you choose where that
vault lives: on your own disk or a network share, on a WebDAV server, in pCloud or in Google Drive. Chrono Vault has
no server of its own. When you create a vault, you choose where it is stored, and Chrono Vault keeps it in sync there,
always encrypted. When two of your devices changed the vault, the changes are merged.

It also generates passwords, shows one-time codes, warns about weak, reused and leaked passwords, and imports the
exports of other password managers.

## State

**Version 2.0 for Linux and Windows.** Vaults on this computer, on a WebDAV server and in Google Drive, with items,
categories, tags, templates, attachments, one-time codes, an audit of the passwords, and import and export. Light, dark
and high-contrast themes, or one of your own. In US and British English, Danish, Dutch, Finnish, French, German, Italian,
Japanese, Norwegian, Portuguese, Spanish and Swedish.

## Building

Qt 6.10 or newer, OpenSSL 3 and CMake. CMake fetches the Chrono Quick Library by itself; a folder `chrono-quick-library`
beside this one is used instead when it is there.

## Licence

AGPL-3.0-only. See [LICENSE](LICENSE).

The fonts, Noto Sans, Noto Sans Mono and Noto Sans JP, are Google's and Adobe's, under the SIL Open Font License 1.1: see
[fonts/OFL.txt](fonts/OFL.txt) and [fonts/NotoSansCJK-OFL.txt](fonts/NotoSansCJK-OFL.txt).

Copyright (C) 2026 Rob Vandenberg <RobVandenberg64@gmail.com>
