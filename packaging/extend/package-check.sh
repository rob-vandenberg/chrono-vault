#!/usr/bin/env bash
#
# SPDX-License-Identifier: AGPL-3.0-only
#
# Chrono Vault, a password manager.
# Copyright (C) 2026 Rob Vandenberg
#
# --- Version ------------------------------------------------------------
# package-check.sh 2.0.154
#
# --- Version history ----------------------------------------------------
# v2.0.154: Initial release: the Japanese font and the desktop entry's languages (D-091)
#
# Runs in every test container after the standard checks: what Chrono Vault brings along beside the program.
set -euo pipefail

[ -s /opt/chrono-vault/licences/noto-fonts/OFL.txt ] || { echo "THE FONTS LICENCE IS MISSING"; exit 1; }
[ -s /opt/chrono-vault/licences/noto-fonts/NotoSansCJK-OFL.txt ] || { echo "THE JAPANESE FONT'S LICENCE IS MISSING"; exit 1; }
for file in NotoSansJP-Regular.otf NotoSansJP-Bold.otf; do
    [ -s "/opt/chrono-vault/fonts/$file" ] || { echo "THE JAPANESE FONT fonts/$file IS MISSING"; exit 1; }
done
ENTRY=/usr/share/applications/chrono-vault.desktop
for language in da de en_GB es fi fr it ja nb nl pt_PT sv; do
    grep -q "^GenericName\[$language\]=." "$ENTRY" && grep -q "^Comment\[$language\]=." "$ENTRY" \
        || { echo "THE DESKTOP ENTRY HAS NO TEXTS IN $language"; exit 1; }
done
echo "The project's own checks passed."
