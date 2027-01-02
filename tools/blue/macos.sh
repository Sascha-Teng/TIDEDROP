#!/bin/bash
# Same isolated save directory as the locally tested Blue build.
set -euo pipefail
tools=$(cd "$(dirname "$0")" && pwd -P)
tmp=$(mktemp -d "${TMPDIR:-/tmp}/tidedrop-dmg.XXXXXXXX")
trap 'rm -rf "$tmp"' EXIT
stage="$tmp/image"
app="$stage/TIDEDROP-Blue.app"
mac="$app/Contents/MacOS"
mkdir -p "$mac" "$app/Contents/Resources" dist
cp build/tidedrop "$mac/tidedrop"
cp raylib/LICENSE "$app/Contents/Resources/raylib-LICENSE.txt"
cp "$tools/Info.plist" "$app/Contents/Info.plist"
cc -arch arm64 -mmacosx-version-min=13.0 -Os "$tools/launcher.c" -o "$mac/BlueLauncher"
plutil -lint "$app/Contents/Info.plist"
for file in "$mac/BlueLauncher" "$mac/tidedrop"; do
    lipo "$file" -verify_arch arm64
    otool -L "$file" | awk 'NR>1 && $1 !~ /^\/(System\/Library|usr\/lib)\// {print; bad=1} END {exit bad}'
done
codesign --force --sign - "$mac/tidedrop"
codesign --force --sign - "$app"
codesign --verify --deep --strict "$app"
ln -s /Applications "$stage/Applications"
image=TIDEDROP-Blue-macOS-arm64.dmg
hdiutil create -volname 'TIDEDROP Blue' -srcfolder "$stage" -fs HFS+ -format UDZO "dist/$image"
hdiutil verify "dist/$image"
(cd dist && shasum -a 256 "$image" > SHA256SUMS.txt)
