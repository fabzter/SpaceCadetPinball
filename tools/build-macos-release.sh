#!/usr/bin/env bash
# Build the distributable macOS release DMG from committed source.
#
# Usage: tools/build-macos-release.sh [--out-dir DIR]
# Output: DIR/SpaceCadetPinball-<version>-macos-universal.dmg (default: dist/)
#
# Requires macOS, Xcode Command Line Tools, and CMake 3.24+. Game data must
# not be present: the published disk image contains only the app and licenses.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

if [[ "$(uname -s)" != "Darwin" ]]; then
	echo "error: tools/build-macos-release.sh requires macOS" >&2
	exit 2
fi

OUT_DIR="dist"
while [[ $# -gt 0 ]]; do
	case "$1" in
		--out-dir)
			[[ $# -ge 2 && -n "$2" ]] || { echo "error: --out-dir needs a directory" >&2; exit 2; }
			OUT_DIR="$2"
			shift 2
			;;
		-h|--help)
			sed -n '2,9p' "$0" | sed 's/^# \{0,1\}//'
			exit 0
			;;
		*)
			echo "error: unknown argument: $1 (see --help)" >&2
			exit 2
			;;
	esac
done

if [[ -n "$(git status --porcelain --untracked-files=no)" ]]; then
	echo "error: commit changes before building a release artifact" >&2
	exit 1
fi
if [[ -e GameData || -n "${GAME_DATA_DIR:-}" ]]; then
	echo "error: release artifacts must not include game data; unset GAME_DATA_DIR and remove GameData/" >&2
	exit 1
fi

VERSION="$(sed -n "s/^sw_version='\([^']*\)'$/\1/p" build-mac-app.sh)"
if [[ -z "$VERSION" ]]; then
	echo "error: could not read sw_version from build-mac-app.sh" >&2
	exit 1
fi

mkdir -p "$OUT_DIR"
OUT_DIR="$(cd "$OUT_DIR" && pwd)"
OUT="$OUT_DIR/SpaceCadetPinball-$VERSION-macos-universal.dmg"
if [[ -e "$OUT" ]]; then
	echo "error: output already exists: $OUT" >&2
	exit 1
fi

WORK="$(mktemp -d "${TMPDIR:-/tmp}/scp-macos-release.XXXXXX")"
MOUNT="$WORK/mounted-build"
STAGE="$WORK/stage"
VERIFY_MOUNT="$WORK/verify-mount"
SOURCE_DMG="$ROOT/SpaceCadetPinball-$VERSION-mac.dmg"
PREVIOUS_SOURCE_DMG="$WORK/previous-mac.dmg"
had_previous_source_dmg=0
if [[ -e "$SOURCE_DMG" ]]; then
	mv "$SOURCE_DMG" "$PREVIOUS_SOURCE_DMG"
	had_previous_source_dmg=1
fi
mkdir -p "$MOUNT" "$STAGE/Licenses" "$VERIFY_MOUNT"
cleanup() {
	for m in "$MOUNT" "$VERIFY_MOUNT"; do
		hdiutil detach "$m" >/dev/null 2>&1 || true
	done
	if [[ "$had_previous_source_dmg" -eq 1 && ! -e "$SOURCE_DMG" ]]; then
		mv "$PREVIOUS_SOURCE_DMG" "$SOURCE_DMG" 2>/dev/null || true
	fi
	rm -rf "$WORK"
}
trap cleanup EXIT

# build-mac-app.sh creates an intermediate DMG; its app is the same universal
# build, but the release image is assembled below with licenses and signing.
env -u GAME_DATA_DIR bash build-mac-app.sh
if [[ ! -f "$SOURCE_DMG" ]]; then
	echo "error: build-mac-app.sh did not create $SOURCE_DMG" >&2
	exit 1
fi

hdiutil attach -readonly -nobrowse -mountpoint "$MOUNT" "$SOURCE_DMG" >/dev/null
ditto "$MOUNT/SpaceCadetPinball.app" "$STAGE/SpaceCadetPinball.app"
hdiutil detach "$MOUNT" >/dev/null

# Third-party notices shipped next to the app in the release image.
cp LICENSE "$STAGE/Licenses/SpaceCadetPinball-MIT.txt"
cp third_party/ImGui/LICENSE.txt "$STAGE/Licenses/ImGui-MIT.txt"
cp third_party/MMPX/LICENSE "$STAGE/Licenses/MMPX.txt"
cp third_party/TinySoundFont/LICENSE "$STAGE/Licenses/TinySoundFont.txt"
cp third_party/SDL_native_midi/LICENSE.txt "$STAGE/Licenses/SDL-native-midi.txt"
cp third_party/stb/stb_vorbis.c "$STAGE/Licenses/stb_vorbis-source-and-license.c"
cp third_party/fonts/OFL-*.txt "$STAGE/Licenses/"
cp build/macos/_deps/sdl3-src/LICENSE.txt "$STAGE/Licenses/SDL3.txt"
cp build/macos/_deps/sdl3-src/src/hidapi/LICENSE-bsd.txt "$STAGE/Licenses/SDL3-hidapi-BSD.txt"
cp build/macos/_deps/sdl3_mixer-src/LICENSE.txt "$STAGE/Licenses/SDL3-mixer.txt"
cp build/macos/_deps/sdl3_mixer-src/src/timidity/COPYING "$STAGE/Licenses/SDL3-mixer-TiMidity.txt"
cp build/macos/_deps/sdl3_mixer-src/src/dr_libs/LICENSE "$STAGE/Licenses/SDL3-mixer-dr-libs.txt"

codesign --force --deep --sign - "$STAGE/SpaceCadetPinball.app"
codesign --verify --deep --strict "$STAGE/SpaceCadetPinball.app"
bash tools/check-no-game-data.sh "$STAGE"

hdiutil create -fs HFS+ -srcfolder "$STAGE" -volname "Space Cadet Pinball $VERSION" "$OUT" >/dev/null
trap cleanup EXIT
hdiutil verify "$OUT" >/dev/null

hdiutil attach -readonly -nobrowse -mountpoint "$VERIFY_MOUNT" "$OUT" >/dev/null
bash tools/check-no-game-data.sh "$VERIFY_MOUNT"
codesign --verify --deep --strict "$VERIFY_MOUNT/SpaceCadetPinball.app"
for arch in arm64 x86_64; do
	lipo -verify_arch "$arch" "$VERIFY_MOUNT/SpaceCadetPinball.app/Contents/MacOS/SpaceCadetPinball"
done
hdiutil detach "$VERIFY_MOUNT" >/dev/null

echo "Created $OUT"
shasum -a 256 "$OUT"
