#!/bin/bash
# Runs inside the container created by build.sh.
set -euo pipefail

suffix="$1"
build=/tmp/build
appDir=/tmp/AppDir

cmake -S /src -B "$build" -GNinja \
	-DCMAKE_BUILD_TYPE=Release \
	-DCMAKE_INSTALL_PREFIX=/usr \
	-DVERSION_SUFIX="$suffix" \
	-DBUILD_TESTS=ON \
	-DKIMAGEANNOTATOR_BUNDLED_TRANSLATIONS=/usr/share/kImageAnnotator/translations \
	-DCREATE_DEB_PACKAGE=ON
ninja -C "$build"
QT_QPA_PLATFORM=offscreen ctest --test-dir "$build/tests" -j"$(nproc)" --output-on-failure

rm -f /out/*
(cd "$build" && cpack -G DEB)
cp "$build"/*.deb /out/

DESTDIR="$appDir" cmake --install "$build" --strip
export QMAKE=/usr/bin/qmake
linuxdeploy --appdir "$appDir" --plugin qt \
	--desktop-file "$appDir/usr/share/applications/org.ksnip.ksnip.desktop" \
	--icon-file "$appDir/usr/share/icons/hicolor/scalable/apps/ksnip.svg"
version="$(sed -n 's/^#define KSNIP_VERSION "\(.*\)"/\1/p' "$build/src/BuildConfig.h")"
ARCH=x86_64 appimagetool --no-appstream --runtime-file /opt/tools/runtime-x86_64 \
	"$appDir" "/out/ksnip-$version-x86_64.AppImage"

cd /out && sha256sum ./*.deb ./*.AppImage | sed 's# \./# #' > SHA256SUMS
