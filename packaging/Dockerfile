# Build environment for the .deb and the AppImage, used locally and by GitHub Actions.
# The AppImage runs on systems with at least the glibc of this base image.
FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
		ca-certificates curl git g++ make cmake ninja-build extra-cmake-modules \
		qtbase5-dev qtbase5-private-dev libqt5svg5-dev libqt5x11extras5-dev qttools5-dev qttools5-dev-tools \
		libx11-dev libxext-dev libxcb-xfixes0-dev libgmock-dev libgtest-dev \
		dpkg-dev fakeroot file \
	&& rm -rf /var/lib/apt/lists/*

RUN set -e; \
	build() { \
		git clone --depth 1 --branch "$2" "https://github.com/ksnip/$1" "/opt/src/$1"; \
		test "$(git -C "/opt/src/$1" rev-parse HEAD)" = "$3"; \
		cmake -S "/opt/src/$1" -B /tmp/build -GNinja -DCMAKE_BUILD_TYPE=Release -DBUILD_EXAMPLE=OFF -DCMAKE_INSTALL_PREFIX=/usr; \
		ninja -C /tmp/build install; \
		rm -r /tmp/build; \
	}; \
	build kColorPicker v0.3.1 522e38b61e0786b97b2114c273a4551c869335be; \
	build kImageAnnotator v0.7.1 75a1f38700842aee3047728424df623a14644acb

# AppImages cannot be mounted while building an image, so the tools are extracted.
RUN set -e; mkdir -p /opt/tools; cd /opt/tools; \
	fetch() { curl -fsSL -o "$1" "https://github.com/$2"; echo "$3  $1" | sha256sum -c -; }; \
	extract() { chmod +x "$1"; "./$1" --appimage-extract >/dev/null; mv squashfs-root "$2"; rm "$1"; ln -s "/opt/tools/$2/AppRun" "/usr/local/bin/$2"; }; \
	fetch linuxdeploy.AppImage linuxdeploy/linuxdeploy/releases/download/1-alpha-20251107-1/linuxdeploy-x86_64.AppImage \
		c20cd71e3a4e3b80c3483cef793cda3f4e990aca14014d23c544ca3ce1270b4d; \
	fetch linuxdeploy-plugin-qt.AppImage linuxdeploy/linuxdeploy-plugin-qt/releases/download/1-alpha-20250213-1/linuxdeploy-plugin-qt-x86_64.AppImage \
		15106be885c1c48a021198e7e1e9a48ce9d02a86dd0a1848f00bdbf3c1c92724; \
	fetch appimagetool.AppImage AppImage/appimagetool/releases/download/1.9.1/appimagetool-x86_64.AppImage \
		ed4ce84f0d9caff66f50bcca6ff6f35aae54ce8135408b3fa33abfc3cb384eb0; \
	fetch runtime-x86_64 AppImage/type2-runtime/releases/download/20251108/runtime-x86_64 \
		2fca8b443c92510f1483a883f60061ad09b46b978b2631c807cd873a47ec260d; \
	extract linuxdeploy.AppImage linuxdeploy; \
	extract linuxdeploy-plugin-qt.AppImage linuxdeploy-plugin-qt; \
	extract appimagetool.AppImage appimagetool; \
	chmod -R a+rX /opt/tools
