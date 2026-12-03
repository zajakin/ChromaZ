#!/bin/bash
# Portable-пакет ChromaZ для Linux — папка, которую можно положить куда угодно и запустить без установки:
#   ChromaZ            программа (собрана с -DCHROMAZ_PORTABLE_LINUX=ON: библиотеки Qt ищет в lib/)
#   lib/               библиотеки Qt и ICU из установки Qt и вспомогательные библиотеки X11 (xcb-util-*,
#                      libxkbcommon-x11): без libxcb-cursor Qt 6.5+ не запускается, а их часто нет в системе
#   plugins/           плагины Qt: X11, Wayland, offscreen, темы, методы ввода, форматы изображений,
#                      озвучивание, печать (без мультимедиа: FFmpeg программе не нужен)
#   qt.conf            пути к lib/ и plugins/
#   ChromaZ.portable   маркер: настройки и данные — в Data/ рядом с программой
#   licenses/          лицензии; licenses/linux/ — файлы copyright библиотек X11 из системы сборки
# Остальное (glibc, libstdc++, X11, OpenGL, fontconfig, GLib, speech-dispatcher) берётся из системы.
# Лицензию ICU кладёт в licenses/linux/ сборка в CI (нужна версия ICU установки Qt).
#
#   tools/make_linux_portable.sh <ChromaZ> <каталог lib Qt> <каталог plugins Qt> <папка-результат>
set -euo pipefail

exe=$1
qtlib=$(realpath "$2")
qtplugins=$(realpath "$3")
out=$4
repo=$(cd "$(dirname "$0")/.." && pwd)

rm -rf "$out"
mkdir -p "$out/lib" "$out/plugins" "$out/licenses/linux"
cp "$exe" "$out/ChromaZ"
chmod 755 "$out/ChromaZ"

# Плагины Qt. Платформы — для рабочего стола и offscreen (без eglfs, linuxfb, vnc).
for d in platforms xcbglintegrations platformthemes platforminputcontexts imageformats iconengines \
         texttospeech printsupport wayland-decoration-client wayland-graphics-integration-client \
         wayland-shell-integration; do
  if [ -d "$qtplugins/$d" ]; then cp -a "$qtplugins/$d" "$out/plugins/"; fi
done
rm -f "$out/plugins/platforms/libqeglfs.so" "$out/plugins/platforms/libqlinuxfb.so" \
      "$out/plugins/platforms/libqvnc.so" "$out/plugins/platforms/libqvkkhrdisplay.so" \
      "$out/plugins/platforms/libqminimalegl.so"
test -f "$out/plugins/platforms/libqxcb.so" || { echo "The xcb platform plugin is missing in $qtplugins" >&2; exit 1; }

# Библиотеки Qt и ICU, нужные программе и плагинам, с их зависимостями (до тех пор, пока появляются новые).
elf_files() { find "$out/ChromaZ" "$out/lib" "$out/plugins" -type f \( -name ChromaZ -o -name '*.so*' \) -print0; }
while :; do
  added=0
  while read -r name path; do
    case "$name" in libQt6*|libicu*) ;; *) continue ;; esac
    case "$path" in "$qtlib"/*) ;; *) continue ;; esac
    if [ ! -e "$out/lib/$name" ]; then
      cp -L "$path" "$out/lib/$name"
      added=$((added + 1))
    fi
  done < <(elf_files | xargs -0 -n1 env LD_LIBRARY_PATH="$qtlib" ldd 2>/dev/null |
           awk '$2 == "=>" && $3 ~ /^\// {print $1, $3}' | sort -u)
  [ "$added" -gt 0 ] || break
done

# Вспомогательные библиотеки X11 (лицензии MIT) — из системы сборки, вместе с файлами copyright пакетов.
for name in libxcb-cursor.so.0 libxcb-icccm.so.4 libxcb-image.so.0 libxcb-keysyms.so.1 \
            libxcb-render-util.so.0 libxcb-util.so.1 libxkbcommon-x11.so.0; do
  path=$(/sbin/ldconfig -p | awk -v n="$name" '$1 == n && /x86-64/ {print $NF; exit}')
  if [ -z "$path" ]; then echo "$name is not installed on the build system" >&2; exit 1; fi
  cp -L "$path" "$out/lib/$name"
  pkg=$(dpkg -S "$(realpath "$path")" | head -1 | cut -d: -f1)
  if [ ! -f "/usr/share/doc/$pkg/copyright" ]; then echo "No copyright file of $pkg" >&2; exit 1; fi
  cp "/usr/share/doc/$pkg/copyright" "$out/licenses/linux/$pkg.copyright"
done
chmod 644 "$out"/lib/*

printf '[Paths]\nPrefix = .\nLibraries = lib\nPlugins = plugins\n' > "$out/qt.conf"
: > "$out/ChromaZ.portable"
cp -r "$repo/licenses/." "$out/licenses/"
cp "$repo/LICENSE" "$out/licenses/LICENSE.txt"

# Проверка без LD_LIBRARY_PATH: всё находится, библиотеки Qt — только из lib/ пакета. Переменную надо
# убрать явно: install-qt-action в CI вписывает в неё каталог lib установки Qt, а LD_LIBRARY_PATH важнее
# RUNPATH — ldd нашёл бы Qt там, а не в пакете.
unset LD_LIBRARY_PATH
missing=$( (ldd "$out/ChromaZ"; ldd "$out/plugins/platforms/libqxcb.so"; ldd "$out/plugins/platforms/libqoffscreen.so";
            for f in "$out"/lib/*; do ldd "$f"; done) 2>/dev/null | awk '/not found/ {print $1}' | sort -u)
if [ -n "$missing" ]; then echo "Unresolved libraries: $missing" >&2; exit 1; fi
for name in $(readelf -d "$out/ChromaZ" | awk '/NEEDED/ && /libQt6/ {gsub(/[][]/, "", $5); print $5}'); do
  path=$(ldd "$out/ChromaZ" | awk -v n="$name" '$1 == n {print $3}')
  case "$path" in "$(realpath "$out")"/lib/*) ;; *) echo "$name is not taken from the package: $path" >&2; exit 1 ;; esac
done
echo "Portable folder: $out ($(du -sh "$out" | cut -f1)); Qt libraries: $(ls "$out"/lib | grep -c '^libQt6')"
