#!/bin/bash
# CHANGELOG.md → журнал в формате Debian (usr/share/doc/chromaz/changelog.gz в .deb): по нему
# apt-listchanges показывает, что нового, при обновлении из локального файла (иначе он ищет журнал
# через «apt-get changelog» в репозитории, которого нет, и пишет ошибку).
#   tools/debian_changelog.sh CHANGELOG.md > changelog
# Берутся разделы «## [X.Y.Z] — ГГГГ-ММ-ДД», пункты «- …» без разметки Markdown.
set -euo pipefail
maint="Pawel Zayakin <pz@magisters.net>"
awk -v maint="$maint" '
  function flush() {
    if (ver == "") return
    if (item != "") { items[++n] = item; item = "" }
    printf "chromaz (%s) unstable; urgency=medium\n\n", ver
    for (i = 1; i <= n; i++) {
      t = items[i]
      gsub(/\*\*|`/, "", t)
      while (match(t, /\[[^]]*\]\([^)]*\)/)) {          # [текст](адрес) → текст
        link = substr(t, RSTART, RLENGTH); sub(/\]\(.*/, "", link); sub(/^\[/, "", link)
        t = substr(t, 1, RSTART - 1) link substr(t, RSTART + RLENGTH)
      }
      gsub(/\*/, "", t)
      # перенос по словам на 78 символов: «  * » и далее «    »
      prefix = "  * "; line = ""
      m = split(t, w, " ")
      for (j = 1; j <= m; j++) {
        if (line != "" && length(prefix line " " w[j]) > 78) { print prefix line; prefix = "    "; line = "" }
        line = (line == "" ? w[j] : line " " w[j])
      }
      if (line != "") print prefix line
    }
    cmd = "date -u -R -d " date
    cmd | getline rfc; close(cmd)
    printf "\n -- %s  %s\n\n", maint, rfc
    ver = ""; n = 0
  }
  /^## \[[0-9]+\.[0-9]+\.[0-9]+\]/ {
    flush()
    ver = $0; sub(/^## \[/, "", ver); sub(/\].*/, "", ver)
    date = $0; sub(/.* /, "", date)
    next
  }
  /^## / { flush(); next }
  ver == "" { next }
  /^- / { if (item != "") items[++n] = item; item = substr($0, 3); next }
  /^  +[^ ]/ && item != "" { t = $0; sub(/^ +/, "", t); item = item " " t; next }
  /^\[/ { next }                                       # ссылки сравнения версий в конце файла
  /^[^-#[:space:]]/ { if (item != "") items[++n] = item; item = $0; next }   # абзац без «- » (1.0.0)
  /^[[:space:]]*$/ || /^###/ { if (item != "") { items[++n] = item; item = "" }; next }
  END { flush() }
' "$1"
