#!/usr/bin/env bash
# Rebuilds docs/screenshots from the app's real QML pages.
#
#   QT_PREFIX=/path/to/Qt/6.10.x/gcc_64 tools/screenshots/build.sh
#
# Needs: Qt 6.10 (Core, Gui, Qml, Quick, QuickControls2, Core5Compat, Svg) with its tools,
# cmake, g++, python3 and Pillow (pip install pillow). Linux. No display needed.
#
# It renders each page offscreen with fake controllers (see render.py), so what you see is the real
# interface code and the real fonts, but with example data. It does not need the app to be built.
set -euo pipefail

REPO="$(cd "$(dirname "$0")/../.." && pwd)"
export REPO
export QT_PREFIX="${QT_PREFIX:?Set QT_PREFIX to your Qt installation, for example ~/Qt/6.10.2/gcc_64}"
export SHOT_WORK="${SHOT_WORK:-$REPO/build/screenshots}"
export PATH="$QT_PREFIX/bin:$PATH"
tools="$REPO/tools/screenshots"
client="$REPO/client"

moc="$QT_PREFIX/lib/qt6/moc"; [ -x "$moc" ] || moc="$QT_PREFIX/libexec/moc"
rcc="$QT_PREFIX/lib/qt6/rcc"; [ -x "$rcc" ] || rcc="$QT_PREFIX/libexec/rcc"
inc=(-I"$client" -I"$tools" -I"$QT_PREFIX/include" -I"$QT_PREFIX/include/qt6")
for m in QtCore QtGui QtQml QtQuick; do inc+=(-I"$QT_PREFIX/include/$m" -I"$QT_PREFIX/include/qt6/$m"); done

mkdir -p "$SHOT_WORK"

echo "1/6 icons and font"
"$rcc" -binary "$client/images/images.qrc" -o "$SHOT_WORK/images.rcc"

echo "2/6 SortFilterProxyModel (the app's own copy)"
mkdir -p "$SHOT_WORK/sfpm"
cat > "$SHOT_WORK/sfpm/CMakeLists.txt" <<CMAKE
cmake_minimum_required(VERSION 3.16)
project(sfpm CXX)
set(CMAKE_CXX_STANDARD 17)
find_package(Qt6 REQUIRED COMPONENTS Core Qml)
add_subdirectory("$client/3rd/SortFilterProxyModel" src)
add_library(sfpm STATIC \$<TARGET_OBJECTS:SortFilterProxyModel>)
target_link_libraries(sfpm PUBLIC Qt6::Core Qt6::Qml)
CMAKE
cmake -S "$SHOT_WORK/sfpm" -B "$SHOT_WORK/sfpm/build" -DCMAKE_PREFIX_PATH="$QT_PREFIX" -DCMAKE_BUILD_TYPE=Release >/dev/null
cmake --build "$SHOT_WORK/sfpm/build" >/dev/null

echo "3/6 renderer"
"$moc" "${inc[@]}" "$client/ui/utils/pageEnum.h" -o "$SHOT_WORK/moc_pageEnum.cpp"
"$moc" "${inc[@]}" "$tools/updatestate_stub.h" -o "$SHOT_WORK/moc_updatestate.cpp"
g++ -std=c++17 -fPIC "$tools/shot.cpp" "$SHOT_WORK/moc_pageEnum.cpp" "$SHOT_WORK/moc_updatestate.cpp" "${inc[@]}" \
    -L"$QT_PREFIX/lib" -Wl,-rpath,"$QT_PREFIX/lib" \
    -Wl,--whole-archive "$SHOT_WORK/sfpm/build/libsfpm.a" -Wl,--no-whole-archive \
    -lQt6Quick -lQt6Qml -lQt6Gui -lQt6Core -o "$SHOT_WORK/shot"

echo "4/6 QML copy (platform = windows) and helper modules"
rm -rf "$SHOT_WORK/qmlwin" && cp -r "$client/ui/qml" "$SHOT_WORK/qmlwin"
grep -rl 'Qt.platform.os' "$SHOT_WORK/qmlwin" | xargs sed -i 's/Qt\.platform\.os/"windows"/g'
python3 - <<'PY'
import os, pathlib
work = pathlib.Path(os.environ["SHOT_WORK"])
home = (work / "qmlwin/Pages2/PageHome.qml").read_text()
cut = home.rstrip().rfind("}")
for name, call in (("PageHomeDrawer", "drawer.open()"), ("PageHomeProtocols", "containersSheet.open()")):
    (work / f"qmlwin/Pages2/{name}.qml").write_text(
        home[:cut] + f"\n    Timer {{ interval: 150; running: true; repeat: false; onTriggered: {call} }}\n}}\n")
# modules that the real app provides from C++ and that the pages import but do not need here
for module in ("ContainerProps", "ContainersModelFilters"):
    folder = work / "stubmods" / module
    folder.mkdir(parents=True, exist_ok=True)
    (folder / "qmldir").write_text(f"module {module}\nDummy{module} 1.0 Dummy.qml\n")
    (folder / "Dummy.qml").write_text("import QtQuick\nItem {}\n")
PY

echo "5/6 rendering the pages"
rm -rf "$REPO/docs/screenshots/raw"
python3 "$tools/render.py" "$REPO/docs/screenshots/raw"

echo "6/6 numbered arrows"
python3 "$REPO/tools/annotate_screenshots.py"
echo "Done. Images are in docs/screenshots"
